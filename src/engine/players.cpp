#include "dom_engine.h"
#include "../utils/logger.h"
#include "../utils/memory.h"

#include <cstring>
#include <atomic>
#include <chrono>
#include <pthread.h>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

namespace DomEngine {

namespace {

std::atomic<std::uint64_t> discoverySyncAttempts{0};
std::atomic<int> discoveryGameStateValid{0};
std::atomic<int> discoveryPlayerArrayCount{0};
std::atomic<int> discoveryReadablePlayerStates{0};
std::atomic<int> discoveryDominionPlayerStates{0};
std::atomic<int> discoveryCharacterGuids{0};
std::atomic<int> discoveryCharacterNames{0};
std::atomic<int> discoveryDisplayNameCompatibility{0};
std::atomic<int> discoveryDisplayNameFailureStage{0};
std::atomic<int> discoveryDisplayNameRecords{0};
std::atomic<int> discoverySpawnedPawns{0};
std::atomic<int> discoveryWorldLocations{0};
std::atomic<int> discoveryMapLocations{0};
std::atomic<std::uint64_t> discoveryMapProjectionFailures{0};
std::atomic<std::uint64_t> discoveryMapEntranceRejected{0};
std::atomic<int> discoveryRegionLookupAttempts{0};
std::atomic<int> discoveryPlayersProduced{0};
std::atomic<int> discoveryPingCompatibility{0};
std::atomic<int> discoveryHealthCompatibility{0},discoverySkillCompatibility{0};
std::atomic<std::uint64_t> discoveryReadablePingSamples{0},discoveryUnavailablePingSamples{0};
std::atomic<std::uint64_t> discoveryHealthSamples{0},discoverySkillSamples{0};

struct PawnComponents {
    uintptr_t sustenance = 0;
    uintptr_t hydration = 0;
};

struct CachedPawnComponents {
    std::uint64_t pawnIdentity = 0;
    PawnComponents components;
    std::chrono::steady_clock::time_point refreshedAt{};
};

pthread_mutex_t pawnComponentCacheMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t characterNameLayoutMutex = PTHREAD_MUTEX_INITIALIZER;
std::unordered_map<uintptr_t, CachedPawnComponents> pawnComponentCache;
struct PawnCacheLock {
    explicit PawnCacheLock(pthread_mutex_t& mutex) : mutex_(&mutex) { pthread_mutex_lock(mutex_); }
    ~PawnCacheLock() { pthread_mutex_unlock(mutex_); }
    pthread_mutex_t* mutex_;
};

bool UsesExpandedPlayerCharacterLayout() {
    static const std::string executableSha = FileSha256("/proc/self/exe");
    static const bool expanded = executableSha ==
        "c99c61b1d85938e928863f5f3bfc4946d92b8474f20e9eda45afc0f20c6f5679" || executableSha ==
        "30fd75dbf849802d629a90dbba6340c19665ebfc0a845784fafa7f83e84f4ddf" || executableSha ==
        "cb738bf78b3cc184c255882868f978c58e849d0a47b89e29634948315870b064";
    return expanded;
}

struct CharacterNameLayout {
    int32_t gameStateComponent = -1;
    int32_t originalNames = -1;
    int32_t characterGuid = -1;
    int32_t characterName = -1;
    int32_t recordSize = 0;
};

bool ResolveCharacterNameLayout(const Engine* engine, uintptr_t gameState,
                                CharacterNameLayout& layout, int& failureStage) {
    failureStage = 0;
    static CharacterNameLayout cached;
    static bool cachedValid = false;
    {
        PawnCacheLock lock(characterNameLayoutMutex);
        if (cachedValid) { layout = cached; return true; }
    }
    if (!engine || !gameState) { failureStage = 1; return false; }
    CharacterNameLayout candidate;
    candidate.gameStateComponent = engine->FindPropertyOffset(gameState, "DisplayNameComponent");
    auto componentAt = [&](int32_t offset) {
        if (offset < 0 || offset > 0x2000) return uintptr_t{};
        const uintptr_t value = Mem::ReadPtr(gameState + uintptr_t(offset));
        return value && engine->IsObjectLive(value) && engine->IsA(value, "DisplayNameComponent")
            ? value : uintptr_t{};
    };
    uintptr_t component = componentAt(candidate.gameStateComponent);
    if (!component) {
        // Shipping builds may strip this FProperty even though the UObject is
        // still present. Search only the bounded native GameState field range
        // and accept a pointer after live-object and exact-class validation.
        for (int32_t offset = 0x300; offset <= 0x800; offset += int32_t(sizeof(uintptr_t))) {
            component = componentAt(offset);
            if (!component) continue;
            candidate.gameStateComponent = offset;
            break;
        }
    }
    if (!component) { failureStage = 2; return false; }
    if (!component || !engine->IsObjectLive(component) || !engine->IsA(component, "DisplayNameComponent")) { failureStage = 3; return false; }
    candidate.originalNames = engine->FindPropertyOffset(component, "OriginalCharacterNames");
    if (candidate.originalNames < 0 || candidate.originalNames > 0x1000) {
        // This field is also stripped in some shipping builds. Its stable SDK
        // offset is usable only after the owning component was class-checked;
        // CollectCharacterNames separately validates the complete array.
        candidate.originalNames = int32_t(Offsets::DisplayName_OriginalCharacterNames);
    }

    uintptr_t structure = 0;
    for (int32_t i = 0; i < engine->GetObjectCount(); ++i) {
        const uintptr_t object = engine->GetObjectByIndex(i);
        if (object && engine->GetObjectClassName(object) == "ScriptStruct" &&
            engine->GetObjectName(object) == "DomCharacterDisplayName") {
            structure = object;
            break;
        }
    }
    if (structure) {
        for (const auto& field : engine->GetStructPropertyOffsets(structure)) {
            if (field.first == "CharacterGuid") candidate.characterGuid = field.second;
            else if (field.first == "CharacterName") candidate.characterName = field.second;
        }
        Mem::Read(structure + Offsets::UStruct_PropertiesSize, candidate.recordSize);
    }
    if (candidate.recordSize <= 0 || candidate.recordSize > 0x400 ||
        candidate.characterGuid < 0 || candidate.characterName < 0 ||
        candidate.characterGuid + 16 > candidate.recordSize ||
        candidate.characterName + int32_t(sizeof(FString)) > candidate.recordSize) {
        // Native shipping metadata may omit the struct as well. Preserve the
        // reviewed SDK layout as a fail-bounded fallback; every record read is
        // still constrained by the validated array allocation and FString/
        // GUID readers reject invalid contents.
        candidate.characterGuid = int32_t(Offsets::CharDisplayName_CharacterGuid);
        candidate.characterName = int32_t(Offsets::CharDisplayName_CharacterName);
        candidate.recordSize = int32_t(Offsets::CharDisplayName_Size);
    }
    {
        PawnCacheLock lock(characterNameLayoutMutex);
        cached = candidate;
        cachedValid = true;
    }
    layout = candidate;
    return true;
}

bool CollectCharacterNames(const Engine* engine, uintptr_t gameState,
                           std::unordered_map<std::string, std::string>& names,
                           int& records, int& failureStage) {
    CharacterNameLayout layout;
    if (!ResolveCharacterNameLayout(engine, gameState, layout, failureStage)) return false;
    const uintptr_t component = Mem::ReadPtr(gameState + uintptr_t(layout.gameStateComponent));
    if (!component || !engine->IsObjectLive(component) || !engine->IsA(component, "DisplayNameComponent")) { failureStage = 7; return false; }
    FUEArray list = {};
    const uintptr_t listAddress = component + uintptr_t(layout.originalNames);
    if (!Mem::Read(listAddress, list) || list.Num < 0 || list.Num > 4096 ||
        list.Max < list.Num || list.Max > 16384 ||
        (list.Num && (!list.Data || !Mem::Readable(list.Data, size_t(layout.recordSize) * size_t(list.Num))))) { failureStage = 8; return false; }
    records = list.Num;
    for (int32_t i = 0; i < list.Num; ++i) {
        const uintptr_t entry = uintptr_t(list.Data) + uintptr_t(i) * uintptr_t(layout.recordSize);
        const std::string guid = engine->ReadGuid(entry + uintptr_t(layout.characterGuid));
        const std::string name = engine->ReadFString(entry + uintptr_t(layout.characterName));
        if (!guid.empty() && !name.empty()) names[guid] = name;
    }
    return true;
}

void ReadDoubleTriple(uintptr_t address, double& a, double& b, double& c) {
    if (!Mem::Readable((void*)address, sizeof(double) * 3)) return;
    double values[3] = {};
    memcpy(values, (void*)address, sizeof(values));
    a = values[0];
    b = values[1];
    c = values[2];
}

bool ReadArray(uintptr_t address, FUEArray& out, int32_t maxCount) {
    if (!Mem::Readable((void*)address, sizeof(FUEArray))) return false;
    memcpy(&out, (void*)address, sizeof(out));
    return out.Data && out.Num > 0 && out.Num <= maxCount;
}

uintptr_t FindPossessedPawnForState(const Engine* engine, uintptr_t playerState) {
    if (!engine || !playerState) return 0;
    int32_t count = engine->GetObjectCount();
    // PlayerState::PawnPrivate can be transiently null during login and world
    // streaming.  The authoritative controller relationship is already live
    // in that window, so resolve Controller -> Pawn before the broad scan.
    for (int32_t i = 0; i < count; ++i) {
        uintptr_t controller = engine->GetObjectByIndex(i);
        if (!controller || !engine->IsA(controller, "DominionPlayerControllerBase") ||
            !Mem::Readable((void*)(controller + Offsets::Controller_Pawn), sizeof(uintptr_t))) continue;
        if (Mem::ReadPtr(controller + Offsets::Controller_PlayerState) != playerState) continue;
        uintptr_t pawn = Mem::ReadPtr(controller + Offsets::Controller_Pawn);
        if (pawn && engine->IsA(pawn, "DominionPlayerCharacter")) return pawn;
    }
    for (int32_t i = 0; i < count; ++i) {
        uintptr_t candidate = engine->GetObjectByIndex(i);
        if (!candidate || !engine->IsA(candidate, "DominionPlayerCharacter") ||
            !Mem::Readable((void*)(candidate + Offsets::Pawn_PlayerState), sizeof(uintptr_t))) continue;
        if (Mem::ReadPtr(candidate + Offsets::Pawn_PlayerState) == playerState) return candidate;
    }
    return 0;
}

}

PlayerDiscoveryDiagnostics GetPlayerDiscoveryDiagnostics() {
    return {discoverySyncAttempts.load(), discoveryGameStateValid.load(),
            discoveryPlayerArrayCount.load(), discoveryReadablePlayerStates.load(),
            discoveryDominionPlayerStates.load(), discoveryCharacterGuids.load(),
            discoveryCharacterNames.load(), discoveryDisplayNameCompatibility.load(),
            discoveryDisplayNameFailureStage.load(),
            discoveryDisplayNameRecords.load(), discoverySpawnedPawns.load(),
            discoveryWorldLocations.load(), discoveryRegionLookupAttempts.load(),
            discoveryPlayersProduced.load(),discoveryPingCompatibility.load(),
            discoveryHealthCompatibility.load(),discoverySkillCompatibility.load(),
            discoveryReadablePingSamples.load(),discoveryUnavailablePingSamples.load(),
            discoveryHealthSamples.load(),discoverySkillSamples.load(),
            discoveryMapLocations.load(),discoveryMapProjectionFailures.load(),
            discoveryMapEntranceRejected.load()};
}

void Engine::ReadAttributeArrays(uintptr_t attributesComponent, uintptr_t attributesOffset,
                                 uintptr_t valuesOffset, bool shared,
                                 std::vector<AttributeInfo>& out) const {
    FUEArray attributes = {};
    FUEArray values = {};
    if (!ReadArray(attributesComponent + attributesOffset, attributes, 512)) return;
    if (!ReadArray(attributesComponent + valuesOffset, values, 512)) return;
    if (!Mem::Readable(attributes.Data, sizeof(uintptr_t) * (size_t)attributes.Num)) return;
    if (!Mem::Readable(values.Data, sizeof(float) * (size_t)values.Num)) return;

    int32_t count = attributes.Num < values.Num ? attributes.Num : values.Num;
    for (int32_t i = 0; i < count; i++) {
        uintptr_t attribute = ((uintptr_t*)attributes.Data)[i];
        if (!attribute) continue;

        AttributeInfo info;
        info.name = GetObjectClassName(attribute);
        if (info.name.empty()) continue;
        const std::string suffix = "Attribute";
        if (info.name.size() > suffix.size() &&
            info.name.compare(info.name.size() - suffix.size(), suffix.size(), suffix) == 0) {
            info.name.erase(info.name.size() - suffix.size());
        }
        info.value = ((float*)values.Data)[i];
        info.baseValue = Mem::ReadFloat(attribute + Offsets::FloatAttribute_BaseValue);
        info.shared = shared;
        out.push_back(info);
    }
}

bool Engine::ReadHealthAndAttributes(PlayerInfo& info) const {
    if (!IsA(info.pawnPtr, "DominionPlayerCharacter")) return false;

    const uintptr_t healthOffset=UsesExpandedPlayerCharacterLayout()?0x1538:Offsets::DomPlayerChar_HealthComponent;
    const uintptr_t attributesOffset=UsesExpandedPlayerCharacterLayout()?0x1528:Offsets::DomPlayerChar_AttributesComponent;
    uintptr_t health = Mem::ReadPtr(info.pawnPtr + healthOffset);
    if (!health || !Mem::Readable((void*)health, 0x1B8) || !IsA(health,"PlayerHealthComponent")) return false;

    info.canDie = Mem::ReadU8(health + Offsets::Health_bCanDie) != 0;

    uintptr_t attributesComponent =
        Mem::ReadPtr(info.pawnPtr + attributesOffset);
    if (!attributesComponent || !Mem::Readable((void*)attributesComponent, 0x1B8) || !IsA(attributesComponent,"DominionAttributesComponent")) return false;

    ReadAttributeArrays(attributesComponent, Offsets::Attributes_FloatAttributes,
                        Offsets::Attributes_AttributeValues, false, info.attributes);
    ReadAttributeArrays(attributesComponent, Offsets::Attributes_SharedFloatAttributes,
                        Offsets::Attributes_SharedAttributeValues, true, info.attributes);

    for (const AttributeInfo& attribute : info.attributes) {
        if (attribute.name == "Health") {
            info.health = attribute.value;
            info.hasHealth = true;
        } else if (attribute.name == "MaxHealth") {
            info.maxHealth = attribute.value;
            info.hasHealth = true;
        }
    }
    info.isDead = info.hasHealth && info.health <= 0.0f;
    return info.hasHealth;
}

bool Engine::ReadSkills(PlayerInfo& info) const {
    if (!info.controllerPtr) return false;
    if (!IsA(info.controllerPtr, "DominionPlayerControllerBase")) return false;

    uintptr_t skills = Mem::ReadPtr(info.controllerPtr + Offsets::DomPlayerController_SkillComponent);
    if (!skills || !Mem::Readable((void*)skills, 0x210) || !IsA(skills,"SkillComponent")) return false;

    FUEArray list = {};
    if (!ReadArray(skills + Offsets::Skill_Skills, list, 256)) return false;
    if (!Mem::Readable(list.Data, Offsets::FSkill_Size * (size_t)list.Num)) return false;

    for (int32_t i = 0; i < list.Num; i++) {
        uintptr_t entry = (uintptr_t)list.Data + (uintptr_t)i * Offsets::FSkill_Size;
        uintptr_t skillData = Mem::ReadPtr(entry + Offsets::FSkill_SkillData);
        if (!skillData) continue;

        SkillInfo skill;
        skill.skill = GetObjectName(skillData);
        if (skill.skill.empty()) continue;
        skill.currentXP = Mem::ReadI32(entry + Offsets::FSkill_CurrentXP);
        info.skills.push_back(skill);
    }
    return !info.skills.empty();
}

std::vector<PlayerInfo> Engine::GetAllPlayers() const {
    std::vector<PlayerInfo> players;
    discoverySyncAttempts++;
    discoveryGameStateValid = 0;
    discoveryPlayerArrayCount = 0;
    discoveryReadablePlayerStates = 0;
    discoveryDominionPlayerStates = 0;
    discoveryCharacterGuids = 0;
    discoveryCharacterNames = 0;
    discoveryDisplayNameCompatibility = 0;
    discoveryDisplayNameFailureStage = 0;
    discoveryDisplayNameRecords = 0;
    discoverySpawnedPawns = 0;
    discoveryWorldLocations = 0;
    discoveryMapLocations = 0;
    discoveryRegionLookupAttempts = 0;
    discoveryPlayersProduced = 0;
    discoveryPingCompatibility = 0;
    discoveryHealthCompatibility = 0;
    discoverySkillCompatibility = 0;
    if (!initialized) return players;

    uintptr_t gameState = GetGameState();
    if (!gameState) {
        LogVerbose("GetAllPlayers: no GameState yet");
        return players;
    }
    discoveryGameStateValid = IsA(gameState, "DominionGameStateBase") ? 1 : -1;

    const bool isDominionGameState = IsA(gameState, "DominionGameStateBase");
    std::unordered_map<std::string, std::string> characterNames;
    auto collectCharacterNames = [&](uintptr_t state) {
        if (!state || !IsA(state, "DominionGameStateBase")) return;
        int records = 0, failureStage = 0;
        if (CollectCharacterNames(this, state, characterNames, records, failureStage)) {
            // An empty server proves the component and array layout but cannot
            // validate a display-name record. Keep the compatibility pending.
            const bool recordValidated = records > 0 && !characterNames.empty();
            discoveryDisplayNameCompatibility = records == 0 ? 0 : (recordValidated ? 1 : -1);
            discoveryDisplayNameFailureStage = records > 0 && !recordValidated ? 9 : 0;
            discoveryDisplayNameRecords = std::max(discoveryDisplayNameRecords.load(), records);
        } else if (discoveryDisplayNameCompatibility.load() != 1) {
            discoveryDisplayNameCompatibility = -1;
            discoveryDisplayNameFailureStage = failureStage;
        }
    };
    if (isDominionGameState) collectCharacterNames(gameState);

    FUEArray playerArray = {};
    uintptr_t arrayAddress = gameState + Offsets::GameStateBase_PlayerArray;
    if (!Mem::Readable((void*)arrayAddress, sizeof(FUEArray))) {
        LogVerbose("GetAllPlayers: PlayerArray unreadable");
        return players;
    }
    memcpy(&playerArray, (void*)arrayAddress, sizeof(playerArray));
    discoveryPlayerArrayCount = playerArray.Num;

    if (!playerArray.Data || playerArray.Num <= 0 || playerArray.Num > 512) return players;
    if (!Mem::Readable(playerArray.Data, sizeof(uintptr_t) * (size_t)playerArray.Num)) {
        return players;
    }

    uintptr_t* states = (uintptr_t*)playerArray.Data;
    std::vector<uintptr_t> stateList(states, states + playerArray.Num);

    // PlayerState::PawnPrivate is authoritative in the ordinary steady state.
    // Only pay for the broad recovery scan during the short login/world-
    // streaming window where none of the listed states has a valid pawn.
    std::unordered_set<uintptr_t> actorBackedStates;
    int32_t objectCount = GetObjectCount();
    bool listedStateIsLive = false;
    for (uintptr_t state : stateList) {
        if (!state) continue;
        uintptr_t pawn = Mem::ReadPtr(state + Offsets::PlayerState_PawnPrivate);
        if (pawn && Mem::Readable(reinterpret_cast<void*>(pawn), 0x400) &&
            IsA(pawn, "DominionPlayerCharacter") &&
            Mem::ReadPtr(pawn + Offsets::Pawn_PlayerState) == state) {
            listedStateIsLive = true;
            break;
        }
    }
    if (!listedStateIsLive) {
        for (int32_t i = 0; i < objectCount; ++i) {
            uintptr_t object = GetObjectByIndex(i);
            if (!object) continue;
            if (IsA(object, "DominionPlayerCharacter")) {
                uintptr_t state = Mem::ReadPtr(object + Offsets::Pawn_PlayerState);
                uintptr_t controller = Mem::ReadPtr(object + Offsets::Pawn_Controller);
                if (state && IsA(state, "DominionPlayerState") &&
                    (!controller || Mem::ReadPtr(controller + Offsets::Controller_PlayerState) == state)) {
                    actorBackedStates.insert(state);
                }
            } else if (IsA(object, "DominionPlayerControllerBase")) {
                uintptr_t state = Mem::ReadPtr(object + Offsets::Controller_PlayerState);
                uintptr_t pawn = Mem::ReadPtr(object + Offsets::Controller_Pawn);
                if (state && pawn && IsA(state, "DominionPlayerState") &&
                    IsA(pawn, "DominionPlayerCharacter") &&
                    Mem::ReadPtr(pawn + Offsets::Pawn_Controller) == object) {
                    actorBackedStates.insert(state);
                }
            }
        }
        if (!actorBackedStates.empty()) {
            stateList.assign(actorBackedStates.begin(), actorBackedStates.end());
            // A recovered state may belong to another live GameState during
            // the transition, so merge authoritative character-name tables.
            for (int32_t i = 0; i < objectCount; ++i) {
                uintptr_t object = GetObjectByIndex(i);
                if (object && IsA(object, "DominionGameStateBase")) collectCharacterNames(object);
            }
        }
    }
    std::unordered_set<uintptr_t> pawnSet;

    for (uintptr_t playerState : stateList) {
        if (!playerState || !Mem::Readable((void*)playerState, 0x370)) continue;
        discoveryReadablePlayerStates++;

        PlayerInfo info;
        info.playerStatePtr = playerState;
        info.name = ReadFString(playerState + Offsets::PlayerState_PlayerName);
        info.playerId = Mem::ReadI32(playerState + Offsets::PlayerState_PlayerId);
        info.score = Mem::ReadFloat(playerState + Offsets::PlayerState_Score);
        info.startTime = Mem::ReadI32(playerState + Offsets::PlayerState_StartTime);
        if(Mem::Readable(reinterpret_cast<void*>(playerState+Offsets::PlayerState_CompressedPing),1)){
            info.pingMs=(int32_t)Mem::ReadU8(playerState+Offsets::PlayerState_CompressedPing)*4;
            ++discoveryReadablePingSamples;discoveryPingCompatibility=1;
        }else{info.pingMs=-1;++discoveryUnavailablePingSamples;discoveryPingCompatibility=-1;}

        uint8_t flags = Mem::ReadU8(playerState + Offsets::PlayerState_Flags);
        info.isSpectator = (flags & (1 << 1)) != 0;
        info.isBot = (flags & (1 << 3)) != 0;
        info.isInactive = (flags & (1 << 5)) != 0;

        info.uniqueNetId = ReadUniqueNetId(playerState + Offsets::PlayerState_UniqueID,
                                           info.uniqueNetIdSource);

        if (IsA(playerState, "DominionPlayerState")) {
            discoveryDominionPlayerStates++;
            info.characterGuid = ReadGuid(playerState + Offsets::DomPlayerState_CharacterGuid);
            if (!info.characterGuid.empty()) discoveryCharacterGuids++;

            uintptr_t platformData = playerState + Offsets::DomPlayerState_PlatformData;
            info.platform = ReadFString(platformData + Offsets::PlatformData_PlatformName);
            if (info.uniqueNetId.empty()) {
                info.uniqueNetId = ReadUniqueNetId(platformData + Offsets::PlatformData_UniqueID,
                                                   info.uniqueNetIdSource);
            }

            uintptr_t colorAddress = playerState + Offsets::DomPlayerState_PlayerColor;
            if (Mem::Readable((void*)(colorAddress + Offsets::PlayerColor_Color), sizeof(float) * 4)) {
                memcpy(info.color, (void*)(colorAddress + Offsets::PlayerColor_Color), sizeof(info.color));
                info.hasColor = true;
            }
            info.colorHex = ReadFString(colorAddress + Offsets::PlayerColor_HexString);

            auto nameIt = characterNames.find(info.characterGuid);
            if (nameIt != characterNames.end()) info.characterName = nameIt->second;
            if (!info.characterName.empty()) discoveryCharacterNames++;
        }

        uintptr_t pawn = Mem::ReadPtr(playerState + Offsets::PlayerState_PawnPrivate);
        if (!pawn || !Mem::Readable((void*)pawn, 0x400) ||
            !IsA(pawn, "DominionPlayerCharacter")) {
            pawn = FindPossessedPawnForState(this, playerState);
        }
        if (pawn && Mem::Readable((void*)pawn, 0x400)) {
            discoverySpawnedPawns++;
            info.spawned = true;
            info.pawnPtr = pawn;
            info.pawnClass = GetObjectClassName(pawn);
            info.controllerPtr = Mem::ReadPtr(pawn + Offsets::Pawn_Controller);
            pawnSet.insert(pawn);

            uintptr_t root = Mem::ReadPtr(pawn + Offsets::Actor_RootComponent);
            if (root && Mem::Readable((void*)root, 0x200)) {
                ReadDoubleTriple(root + Offsets::SceneComp_RelativeLocation, info.x, info.y, info.z);
                ReadDoubleTriple(root + Offsets::SceneComp_RelativeRotation,
                                 info.pitch, info.yaw, info.roll);
                info.hasLocation = true;
                discoveryWorldLocations++;
                discoveryRegionLookupAttempts++;
                info.location = GetMapRegionName(pawn, {info.x, info.y, info.z});
                info.dungeonPtr = GetDungeonAtLocation(pawn, {info.x, info.y, info.z});
                FVector3d mapLocation{info.x, info.y, info.z};
                if(info.dungeonPtr){
                    std::string dungeonName=GetDungeonName(info.dungeonPtr);
                    if(!dungeonName.empty()){
                        if(info.location.empty())info.location=GetDungeonRegionName(pawn,info.dungeonPtr);
                        info.location=dungeonName+(info.location.empty()?"":" - "+info.location);
                    }
                    FVector3d entrance{};
                    double entranceMapX=0,entranceMapY=0;
                    if(GetDungeonEntrance(info.dungeonPtr,entrance)&&
                       ProjectWorldToMap(entrance,entranceMapX,entranceMapY)){
                        mapLocation=entrance;
                        info.mapAtDungeonEntrance=true;
                    }else ++discoveryMapEntranceRejected;
                }
                info.hasMapLocation=ProjectWorldToMap(mapLocation,info.mapX,info.mapY);
                if(info.hasMapLocation)++discoveryMapLocations;
                else ++discoveryMapProjectionFailures;
            }

            if (IsA(pawn, "Character")) {
                uintptr_t movement = Mem::ReadPtr(pawn + Offsets::Character_CharacterMovement);
                if (movement && Mem::Readable((void*)movement, 0x300)) {
                    ReadDoubleTriple(movement + Offsets::MovementComp_Velocity,
                                     info.vx, info.vy, info.vz);
                    info.hasVelocity = true;
                    info.movementMode = Mem::ReadU8(movement + Offsets::CharMove_MovementMode);
                }
            }
        }

        players.push_back(info);
        discoveryPlayersProduced++;
    }

    if (pawnSet.empty()) return players;

    std::unordered_map<uintptr_t, PawnComponents> byPawn;
    std::unordered_set<uintptr_t> componentMisses;
    const auto componentNow = std::chrono::steady_clock::now();
    {
        PawnCacheLock lock(pawnComponentCacheMutex);
        for (uintptr_t pawn : pawnSet) {
            auto cached = pawnComponentCache.find(pawn);
            const std::uint64_t identity = GetObjectIdentity(pawn);
            bool valid = cached != pawnComponentCache.end() && identity &&
                         cached->second.pawnIdentity == identity &&
                         componentNow - cached->second.refreshedAt < std::chrono::seconds(30);
            if (valid) {
                const auto& components = cached->second.components;
                for (uintptr_t component : {components.sustenance, components.hydration}) {
                    if (component && (!IsObjectLive(component) ||
                        Mem::ReadPtr(component + Offsets::UObject_Outer) != pawn)) valid = false;
                }
            }
            if (valid) byPawn[pawn] = cached->second.components;
            else componentMisses.insert(pawn);
        }
    }
    if (!componentMisses.empty()) {
        for (uintptr_t pawn : componentMisses) byPawn[pawn] = {};
        for (int32_t i = 0; i < objectCount; i++) {
            uintptr_t object = GetObjectByIndex(i);
            if (!object) continue;
            uintptr_t outer = Mem::ReadPtr(object + Offsets::UObject_Outer);
            if (!outer || componentMisses.find(outer) == componentMisses.end()) continue;
            PawnComponents& slots = byPawn[outer];
            if (!slots.sustenance && IsA(object, "SustenanceComponent")) {
                slots.sustenance = object;
            } else if (!slots.hydration && IsA(object, "HydrationComponent")) {
                slots.hydration = object;
            }
        }
        PawnCacheLock lock(pawnComponentCacheMutex);
        for (uintptr_t pawn : componentMisses) {
            pawnComponentCache[pawn] = {GetObjectIdentity(pawn), byPawn[pawn], componentNow};
        }
        if (pawnComponentCache.size() > 512) pawnComponentCache.clear();
    }

    bool attemptedActivitySources=false,allHealthValid=true,allSkillsValid=true;
    for (PlayerInfo& info : players) {
        if (!info.pawnPtr) continue;

        attemptedActivitySources=true;
        const bool healthValid=ReadHealthAndAttributes(info);
        const bool skillsValid=ReadSkills(info);
        if(healthValid)++discoveryHealthSamples;
        if(skillsValid)++discoverySkillSamples;
        allHealthValid=allHealthValid&&healthValid;
        allSkillsValid=allSkillsValid&&skillsValid;

        auto it = byPawn.find(info.pawnPtr);
        if (it == byPawn.end()) continue;
        const PawnComponents& slots = it->second;

        if (slots.sustenance && Mem::Readable((void*)slots.sustenance, 0x140)) {
            info.hasSustenance = true;
            info.sustenance = Mem::ReadFloat(slots.sustenance + Offsets::SurvivalStat_Current);
            info.maxSustenance = Mem::ReadFloat(slots.sustenance + Offsets::SurvivalStat_CurrentMax);
        }

        if (slots.hydration && Mem::Readable((void*)slots.hydration, 0x140)) {
            info.hasHydration = true;
            info.hydration = Mem::ReadFloat(slots.hydration + Offsets::SurvivalStat_Current);
            info.maxHydration = Mem::ReadFloat(slots.hydration + Offsets::SurvivalStat_CurrentMax);
        }

    }
    if(attemptedActivitySources){discoveryHealthCompatibility=allHealthValid?1:-1;discoverySkillCompatibility=allSkillsValid?1:-1;}

    return players;
}

}
