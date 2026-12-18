#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <unordered_set>
#include <vector>
#include "compatibility_checks.h"
#include "../src/engine/storage_compatibility_policy.h"

struct SymbolRecord { std::uint64_t address, unused; std::uint32_t nameOffset; } __attribute__((packed));
struct ElfHeader { unsigned char ident[16]; std::uint16_t type,machine; std::uint32_t version; std::uint64_t entry,phoff,shoff; std::uint32_t flags; std::uint16_t ehsize,phentsize,phnum; } __attribute__((packed));
struct ProgramHeader { std::uint32_t type,flags; std::uint64_t offset,vaddr,paddr,filesz,memsz,align; } __attribute__((packed));

static std::string Sha256(const std::string& path) {
    std::string command="sha256sum \""+path+"\"";
    FILE* pipe=popen(command.c_str(),"r"); char value[65]{};
    if(!pipe||std::fread(value,1,64,pipe)!=64){if(pipe)pclose(pipe);return {};}
    pclose(pipe); return std::string(value,64);
}

int main(int argc,char** argv){
    const bool dumpNativeOffsets=argc==4&&std::string(argv[3])=="--native-offsets";
    const bool requireStorageProduction=argc==4&&std::string(argv[3])=="--require-storage-production";
    if(argc!=3&&!dumpNativeOffsets&&!requireStorageProduction){std::cerr<<"usage: zanik-compat-analyzer BINARY SYM [--native-offsets|--require-storage-production]\n";return 2;}
    std::ifstream sf(argv[2],std::ios::binary); std::uint32_t count=0; sf.read((char*)&count,4);
    if(!sf||count<1||count>30000000){std::cerr<<"invalid symbol file\n";return 3;}
    std::vector<SymbolRecord> records(count); sf.read((char*)records.data(),records.size()*sizeof(SymbolRecord));
    std::string names((std::istreambuf_iterator<char>(sf)),{});
    const std::string killed="UDominionAISubsystem::OnAIKilled(ADominionAICharacter*, AActor*, FDominionDamageEvent const&)";
    const std::string death="ADominionAICharacter::OnDeath()";
    const std::string display="FTextInspector::GetDisplayString(FText const&)";
    const std::string mapRegion="DominionFunctionLibrary::GetMapRegionAtLocation(UObject const&, UE::Math::TVector<double> const&)";
    const std::string regionNameGetter="AMapRegion::execGetRegionName(UObject*, FFrame&, void*)";
    const std::string dungeon="DominionFunctionLibrary::GetDungeonAtLocation(UObject const&, UE::Math::TVector<double> const&)";
    const std::string registryInstance="AGameplayObjectRegistry::GetInstance(UWorld*)";
    const std::string registryLodestones="AGameplayObjectRegistry::GetLodestones() const";
    const std::string lodestoneLocation="FLodestoneData::GetLodestoneLocation(UWorld*) const";
    const std::string nodestoneBeginPlay="ASwitchableTeleporter::BeginPlay()";
    const std::string nodestoneSubsystem="ASwitchableTeleporter::GetTeleportationSubsystem() const";
    const std::string teleportTargetNames="UTeleportationSubsystem::GetTargetLocationNames() const";
    const std::string teleportTargetTransform="UTeleportationSubsystem::GetTargetLocationTransform(FName const&, UE::Math::TTransform<double>&)";
    const std::string nodestonePerformTeleport="ASwitchableTeleporter::PerformTeleport(ADominionPlayerCharacter*, FName const&)";
    const std::string teleportToNamedLocation="UTeleportationSubsystem::TeleportToNamedLocation(ADominionPlayerCharacter*, FName const&, FTeleportToNamedLocationResult, bool, ETeleportationType, AGraveyard*)";
    const std::string labelTextGetter="UMapRegionIconComponent::execGetLabelText(UObject*, FFrame&, void*)";
    const std::string labelRotationGetter="UMapRegionIconComponent::execGetLabelRotation(UObject*, FFrame&, void*)";
    const std::string labelFontGetter="UMapRegionIconComponent::execGetFontSizeOverride(UObject*, FFrame&, void*)";
    const std::string resourceUnavailable="ABaseInteractableResource::SetUnavailableDueToInteraction(ADominionPlayerCharacter*)";
    const std::string resourceSetAmount="UResourceRespawnComponent::SetResourceAmount(int)";
    const std::string resourceRespawn="UResourceRespawnComponent::OnRespawnTimerElapsed()";
    const std::string resourceInterval="UResourceRespawnComponent::GetRespawnIntervalInGameTimeAdjustedForPlayerAmount(IInGameTimeProvider&) const";
    const std::string gameTime="UInGameTimeFunctionLibrary::GetInGameTime(UObject const*)";
    const std::string timeProvider="UInGameTimeFunctionLibrary::GetTimeProvider(UObject const*)";
    const std::string namePoolGetter="FName::GetEntry(FNameEntryId)";
    const std::string objectArrayConstructor="FUObjectArray::FUObjectArray()";
    const std::string playerTick="ADominionPlayerCharacter::TickActor(float, ELevelTick, FActorTickFunction&)";
    const std::string playerPing="APlayerState::GetPingInMilliseconds() const";
    const std::string actorTeleport="AActor::TeleportTo(UE::Math::TVector<double> const&, UE::Math::TRotator<double> const&, bool, bool)";
    const std::string processEvent="UObject::ProcessEvent(UFunction*, void*)";
    const std::string questGetState="UQuestProgressComponent::execGetQuestState(UObject*, FFrame&, void*)";
    const std::string questCurrentObjective="UQuestProgressComponent::execGetCurrentObjectiveText(UObject*, FFrame&, void*)";
    const std::string activityHealthGetter="ADominionPlayerCharacter::execGetHealthComponent(UObject*, FFrame&, void*)";
    const std::string activityAttributesGetter="ADominionPlayerCharacter::execGetPlayerAttributesComponent(UObject*, FFrame&, void*)";
    const std::string activityIsDead="ADominionPlayerCharacter::IsDead() const";
    const std::string activitySkillGetter="ADominionPlayerControllerBase::execGetPlayerSkillComponent(UObject*, FFrame&, void*)";
    const std::string activitySkillXp="USkillComponent::GetTotalXP(USkillData const*) const";
    const std::string activityRecipeQuery="UProgressComponent::execIsRecipeUnlocked(UObject*, FFrame&, void*)";
    const std::string activityMaterialQuery="UProgressComponent::execHasPickedUpItem(UObject*, FFrame&, void*)";
    const std::string activityPerkQuery="USkillPerkComponent::execIsPerkUnlocked(UObject*, FFrame&, void*)";
    const std::string activityRegionGetter="ADominionPlayerController::execGetRevealedMapFogComponent(UObject*, FFrame&, void*)";
    const std::string activityRegionReveal="URevealedMapFogComponent::Client_OnRegionRevealed(AMapRegion const*, bool)";
    const std::string activityRegionBitmapQuery="URevealedMapFogComponent::IsMapRegionRevealed(unsigned int) const";
    const std::string adminPlayerControllerConstructor="APlayerController::APlayerController(FObjectInitializer const&)";
    const std::string adminEnableCheatsNative="APlayerController::EnableCheats()";
    const std::string adminStaticConstruct="StaticConstructObject_Internal(FStaticConstructObjectParameters const&)";
    const std::string adminStaticParamsConstructor="FStaticConstructObjectParameters::FStaticConstructObjectParameters(UClass const*)";
    const std::string adminCheatManagerInit="UCheatManager::InitCheatManager()";
    const std::string adminNativeSkillReset="USkillComponent::Reset(USkillData const*)";
    const std::string adminNativeSkillXp="USkillComponent::QueueEventSkillXP(TObjectPtr<USkillData>, int)";
    std::unordered_set<std::string> adminActivityReflection={
        adminEnableCheatsNative,
        adminPlayerControllerConstructor,
        adminStaticConstruct,
        adminStaticParamsConstructor,
        adminCheatManagerInit,
        "UDominionCheatManager::StaticClass()",
        "Z_Construct_UFunction_UDominionCheatManager_domResetProgress()",
        "Z_Construct_UFunction_UDominionCheatManager_domResetQuests()",
        "Z_Construct_UFunction_UDominionCheatManager_domGiveQuest()",
        "Z_Construct_UFunction_UDominionCheatManager_domCompleteQuest()",
        "Z_Construct_UFunction_UDominionCheatManager_domAddItem()",
        "Z_Construct_UFunction_UDominionCheatManager_domHurtMe()",
        "Z_Construct_UFunction_UDominionCheatManager_domRevive()",
        "Z_Construct_UFunction_UPersistenceSubsystem_SavePlayerState()",
        "Z_Construct_UFunction_UProgressComponent_UnlockRecipes()",
        "Z_Construct_UFunction_UProgressComponent_UnlockBuildings()",
        "Z_Construct_UFunction_UQuestProgressComponent_SetQuestObjective()",
        "Z_Construct_UFunction_UDominionRuntimeBlueprintLibrary_RevealMapFog()",
        "Z_Construct_UFunction_URevealedMapFogComponent_OnRep_RevealedMapRegionsBitmap()"
        ,"Z_Construct_UFunction_UNetPushModelHelpers_MarkPropertyDirty()"
        ,"Z_Construct_UFunction_UDifficultyFunctionLibrary_GetSettingValueAsFloat()"
        ,"Z_Construct_UFunction_UActorComponent_K2_DestroyComponent()"
        ,"Z_Construct_UFunction_UProgressComponent_Client_OnBuildingsUnlocked()"
        ,"UPersistenceSubsystem::SavePlayerState(ADominionPlayerControllerBase*)"
        ,"UProgressComponent::UnlockRecipes(TArray<URecipeData*, TSizedDefaultAllocator<32> > const&)"
        ,"UProgressComponent::UnlockBuildings(TArray<UBuildingPieceData*, TSizedDefaultAllocator<32> > const&)"
        ,"UQuestProgressComponent::SetQuestObjective(UQuestData const*, FName const&)"
        ,"UDominionRuntimeBlueprintLibrary::RevealMapFog(APlayerController*, AMapRegion const*)"
        ,"URevealedMapFogComponent::OnRep_RevealedMapRegionsBitmap(unsigned long long)"
        ,"UNetPushModelHelpers::MarkPropertyDirty(UObject*, FName)"
        ,"UDifficultyFunctionLibrary::GetSettingValueAsFloat(UObject const*, FGameplayTag const&)"
        ,"UActorComponent::K2_DestroyComponent(UObject*)"
        ,"UProgressComponent::Client_OnBuildingsUnlocked(TArray<FDominionDataAssetNetId, TSizedDefaultAllocator<32> > const&, bool)"
        ,"UProgressComponent::Client_OnBuildingsUnlocked_Implementation(TArray<FDominionDataAssetNetId, TSizedDefaultAllocator<32> > const&, bool)"
    };
    const std::string lodestoneTryTeleport="UBaseTeleportationComponent::TryTeleport(FGuid const&, FGuid const&)";
    const std::string lodestoneCanTeleport="UBaseTeleportationComponent::CanTeleport(FGuid const&, FGuid const&) const";
    const std::string delayedTeleport="ADominionPlayerCharacter::TriggerDelayedTeleport(FPlayerTeleportParams const&, TArray<UE::Math::TVector<double>, TSizedDefaultAllocator<32> >, TFunction<void (bool)>)";
    const std::string delayedTeleportWrapper="ADominionPlayerCharacter::BP_TriggerDelayedTeleport(FPlayerTeleportParams const&)";
    const std::string teleportWithParams="UTeleportationSubsystem::TeleportWithParams(ADominionPlayerCharacter*, FPlayerTeleportParams&, FTeleportToNamedLocationResult)";
    const std::string teleportSuccess="UBaseTeleportationComponent::Client_OnTeleportSuccessful_Implementation(FVector_NetQuantize)";
    const std::string playerBedRespawn="UDominionRuntimeBlueprintLibrary::GetPlayerBedRespawnLocationAndRotation(ADominionPlayerControllerBase*, UE::Math::TVector<double>&, UE::Math::TRotator<double>&)";
    const std::string kismetLineTraceConstruct="Z_Construct_UFunction_UKismetSystemLibrary_LineTraceSingle()";
    const std::string kismetLineTraceExec="UKismetSystemLibrary::execLineTraceSingle(UObject*, FFrame&, void*)";
    const std::string storageOwner="UOwnershipComponent::execGetOwningCharacterGuid(UObject*, FFrame&, void*)";
    const std::string storagePrivate="UOwnershipComponent::execIsPrivatelyOwned(UObject*, FFrame&, void*)";
    const std::string storageLinkable="ULinkedInventoryComponent::execIsLinkable(UObject*, FFrame&, void*)";
    const std::string storageSetLinkableReflection="Z_Construct_UFunction_ULinkedInventoryComponent_SetIsLinkable()";
    const std::string storageSetLinkableNative="ULinkedInventoryComponent::SetIsLinkable(bool)";
    const std::string storageRegisterLinked="ULinkedInventoryComponent::RegisterLinkedInventory() const";
    const std::string storageUnregisterLinked="ULinkedInventoryComponent::UnregisterLinkedInventory() const";
    const std::string storageItems="UInventoryComponent::GetAllItems(TArray<UItem*, TSizedDefaultAllocator<32> >&) const";
    const std::string storageItemData="UItem::execBP_GetItemData(UObject*, FFrame&, void*)";
    const std::string storageSetStackSize="UItem::SetStackSize(int)";
    const std::string storageSetOwningCharacterGuid="UOwnershipComponent::SetOwningCharacterGuid(FDomCharacterGuid const&)";
    const std::string storageAddItemByData="UInventoryComponent::AddItemByData(UItemData const*, int, float, FGameplayTagContainer const&)";
    const std::string storageCanAddItemByData="UInventoryComponent::CanAddItemByData(UItemData const*, int)";
    const std::string storageMoveItem="UInventoryComponent::MoveItem(int, UInventoryComponent*, int, ADominionPlayerController*, int)";
    const std::string storageRemoveFromSlot="UInventoryComponent::RemoveFromSlot(int, int, ADominionPlayerController*)";
    const std::string storageCanAddItem="UInventoryComponent::CanAddItem(UItem*) const";
    const std::string storageAddItem="UInventoryComponent::AddItem(UItem*)";
    const std::string storageCopyItem="UItem::CopyItem(UObject*) const";
    const std::string storageItemPower="UItem::GetPowerLevel_Implementation() const";
    const std::string storageCanMasterwork="UItem::CanHaveMasterWorkUpgrade() const";
    const std::string storageApplyMasterwork="UItem::ApplyMasterWorkUpgrade()";
    const std::string storageOnRepMasterwork="UItem::OnRep_NumMasterworkUpgradesApplied()";
    const std::string playerInventoryGetter="ADominionPlayerController::execGetInventory(UObject*, FFrame&, void*)";
    const std::string playerPersonalInventoryGetter="ADominionPlayerController::execGetPersonalInventory(UObject*, FFrame&, void*)";
    const std::string playerLoadoutGetter="ADominionPlayerController::execGetLoadout(UObject*, FFrame&, void*)";
    const std::string playerLoadoutSlot="ULoadoutComponent::GetSlotForSlotIndex(int) const";
    const std::string playerPagedSlotValid="UPagedInventoryWithLogComponent::IsValidSlotForItem(UItem const*, int, FGameplayTag*) const";
    const std::string playerPagedSlotOffset="UPagedInventoryWithLogComponent::GetSlotOffsetFromSlotType(EInventorySlotType, bool) const";
    const std::string playerPagedSlotCount="UPagedInventoryWithLogComponent::GetSlotCountFromSlotType(EInventorySlotType) const";
    const std::string playerLoadoutSlotValid="ULoadoutComponent::IsValidSlotForItem(UItem const*, int, FGameplayTag*) const";
    const std::string playerLoadoutAddItemToSlot="ULoadoutComponent::DoAddItemToSlotDirect(UItem*, int)";
    const std::string playerLoadoutRemoveItem="ULoadoutComponent::DoRemoveItemDirect(UItem*)";
    const std::string storageStackCount="UItemData::GetNumberOfStacksRequiredForCount(int) const";
    const std::string storageCategory="UItemData::execGetCategory(UObject*, FFrame&, void*)";
    const std::string storageBasePower="UItemData::execGetBasePowerLevel(UObject*, FFrame&, void*)";
    const std::string storageCategoryIcon="UItemData::execGetCategoryClassIcon(UObject*, FFrame&, void*)";
    const std::string storageEmptySlots="UInventoryComponent::GetNumEmptySlots() const";
    const std::string storageFilledSlots="UInventoryComponent::GetNumFilledSlots() const";
    const std::string storageMoveItemInternal="UInventoryComponent::MoveItemInternal(int, UInventoryComponent*, int, int, ADominionPlayerController*)";
    const std::string storageMoveInventoryRpc="UInventoryController::Server_MoveItemBetweenInventories_Implementation(UInventoryComponent*, int, UInventoryComponent*, int)";
    const std::string storageSplitStackRpc="UInventoryController::Server_SplitStack_Implementation(UInventoryComponent*, int, int)";
    const std::string storageSplitPutRpc="UInventoryController::Server_SplitAndPutStack_Implementation(UInventoryComponent*, int, int, UInventoryComponent*, int)";
    const std::string storageMoveInventoryRpcWrapper="UInventoryController::Server_MoveItemBetweenInventories(UInventoryComponent*, int, UInventoryComponent*, int)";
    const std::string storageSplitStackRpcWrapper="UInventoryController::Server_SplitStack(UInventoryComponent*, int, int)";
    const std::string storageSplitPutRpcWrapper="UInventoryController::Server_SplitAndPutStack(UInventoryComponent*, int, int, UInventoryComponent*, int)";
    const std::string storageCompleteBuildingRpc="UInventoryController::Server_ConsumeItemsFromCompletingBuilding_Implementation(TArray<UInventoryComponent*, TSizedDefaultAllocator<32> > const&, FBuildingCompletionStatus)";
    const std::string storagePartialBuildingRpc="UInventoryController::Server_ConsumeItemsFromPartiallyCompletingBuilding_Implementation(TArray<UInventoryComponent*, TSizedDefaultAllocator<32> > const&, FResourceRequirement)";
    const std::string storageCompleteBuildingRpcWrapper="UInventoryController::Server_ConsumeItemsFromCompletingBuilding(TArray<UInventoryComponent*, TSizedDefaultAllocator<32> > const&, FBuildingCompletionStatus)";
    const std::string storagePartialBuildingRpcWrapper="UInventoryController::Server_ConsumeItemsFromPartiallyCompletingBuilding(TArray<UInventoryComponent*, TSizedDefaultAllocator<32> > const&, FResourceRequirement)";
    const std::string validateBuildingMaterials="UBuildValidationComponent::ValidateMaterialsForInventory(TArray<UInventoryComponent*, TSizedDefaultAllocator<32> > const&, bool, FBuildingCompletionStatus const&) const";
    const std::string validateBuildingDonation="UBuildValidationComponent::ValidateDonationMaterials(TArray<UInventoryComponent*, TSizedDefaultAllocator<32> > const&, bool, FBuildingCompletionStatus const&, bool) const";
    const std::string addBuildingCompletion="FBuildingPiece::AddToCompletion(ADominionPlayerController*, FResourceRequirement)";
    const std::string setBuildingCompletion="FBuildingPiece::SetCompletionStatus(FBuildingCompletionStatus const&)";
    const std::string forceBuildingCompletion="FBuildingPiece::ForceCompletion(ADominionPlayerController*)";
    const std::string onBuildingPlaced="FBuildingPiece::OnBuildingPlaced(ADominionPlayerController*)";
    const std::string spawnBuilding="UBuildModeComponent::Server_SpawnBuilding_Implementation(int, UE::Math::TTransform<double> const&, bool, EBuildSnappingMode, int, float, float)";
    const std::string shouldIgnoreBuildingMaterials="UBuildingSubsystem::ShouldIgnoreMaterialCosts() const";
    const std::string actorFlushNetDormancy="AActor::FlushNetDormancy()";
    const std::string actorForceNetUpdate="AActor::ForceNetUpdate()";
    const std::string renameableGetCustomName="IRenameable::Execute_GetCustomName(UObject*)";
    const std::string renameableGetSetterId="IRenameable::Execute_GetSetterID(UObject*)";
    const std::string renameableSetCustomName="IRenameable::Execute_SetCustomName(UObject*, FText const&, FUniqueNetIdRepl const&)";
    const std::string renameableStaticClass="URenameable::StaticClass()";
    const std::string doesImplementInterface="UKismetSystemLibrary::DoesImplementInterface(UObject const*, TSubclassOf<UInterface>)";
    const std::string serverSetObjectCustomName="ADominionPlayerController::Server_SetObjectCustomName_Implementation(UObject*, FText const&)";
    const std::string fTextFromString="FText::FromString(FString const&)";
    const std::string uniqueNetIdDestructor="FUniqueNetIdRepl::~FUniqueNetIdRepl()";
    const std::string fTextDestructor="FText::~FText()";
    const std::string storageCanAddItems="UInventoryComponent::CanAddItemsByData(TArray<FItemDataContainer, TSizedDefaultAllocator<32> > const&)";
    const std::string storageAddItems="UInventoryComponent::AddItemsByData(TArray<UItemData*, TSizedDefaultAllocator<32> > const&, TArray<int, TSizedDefaultAllocator<32> > const&, float, FGameplayTagContainer const&)";
    const std::string buildingRequirements="UBuildingPieceData::GetScaledResourceRequirements(UObject const*) const";
    const std::string memoryFree="FMemory::Free(void*)";
    const std::string memoryRealloc="FMemory::Realloc(void*, unsigned long, unsigned int)";
    const std::string survivalDifficultyOnRep="USurvivalDifficultyComponent::OnRep_DifficultySettings()";
    const std::string survivalDifficultyUpdate="USurvivalDifficultyComponent::UpdateDifficultySubsystem()";
    const std::string stringToNameReflection="Z_Construct_UFunction_UKismetStringLibrary_Conv_StringToName()";
    const std::string worldTick="AActor::TickActor(float, ELevelTick, FActorTickFunction&)";
    const std::string buildingEndPlay="ABaseBuildingActor::EndPlay(EEndPlayReason::Type)";
    const std::string graveGetInventory="AGravestone::GetInventory() const";
    const std::string graveGetOwner="AGravestone::execGetOwningCharacterGuid(UObject*, FFrame&, void*)";
    const std::string graveCanAccess="AGravestone::CanPlayerAccessGravestone(ADominionPlayerController const*) const";
    const std::string graveRemove="AGravestone::Remove()";
    const std::string graveMoveAll="UInventoryComponent::MoveAllItems(UInventoryComponent*)";
    const std::string graveRegistry="AGameplayObjectRegistry::GetGravestones() const";
    const std::string graveRegister="AGameplayObjectRegistry::RegisterGravestone(FGravestoneData const&)";
    const std::string graveUnregister="AGameplayObjectRegistry::UnregisterGravestone(FGuid const&)";
    const std::string graveRespawnActor="USpudState::RespawnActor(FSpudSpawnedActorData const&, FSpudClassMetadata const&, ULevel*)";
    const std::string graveRestoreFromLevel="USpudState::RestoreRuntimeSpawnedActorsFromLevel(UWorld const&, TFunction<bool (UE::Math::TBox<double> const&)> const&, FString const&)";
    const std::string graveRegisterStreaming="UWorldPartitionSubsystem::RegisterStreamingSourceProvider(IWorldPartitionStreamingSourceProvider*)";
    const std::string graveUnregisterStreaming="UWorldPartitionSubsystem::UnregisterStreamingSourceProvider(IWorldPartitionStreamingSourceProvider*)";
    const std::string graveStreamingComplete="UWorldPartitionSubsystem::IsStreamingCompleted(IWorldPartitionStreamingSourceProvider const*) const";
    const std::string graveProviderSources="IWorldPartitionStreamingSourceProvider::GetStreamingSources(TArray<FWorldPartitionStreamingSource, TSizedDefaultAllocator<32> >&) const";
    const std::string gravePlayerSources="APlayerController::GetStreamingSources(TArray<FWorldPartitionStreamingSource, TSizedDefaultAllocator<32> >&) const";
    const std::string graveStreamingSourceCopy="FWorldPartitionStreamingSource::FWorldPartitionStreamingSource(FWorldPartitionStreamingSource const&)";
    const std::string graveStreamingSourceDestroy="FWorldPartitionStreamingSource::~FWorldPartitionStreamingSource()";
    std::uint64_t killedAt=0,deathAt=0,deathEnd=0,displayAt=0,mapRegionAt=0,regionNameGetterAt=0,dungeonAt=0;
    std::uint64_t registryInstanceAt=0,registryLodestonesAt=0,lodestoneLocationAt=0; int killedNames=0;
    std::uint64_t nodestoneBeginPlayAt=0,nodestoneSubsystemAt=0;
    std::uint64_t teleportTargetNamesAt=0,teleportTargetTransformAt=0;
    std::uint64_t nodestonePerformTeleportAt=0,teleportToNamedLocationAt=0;
    std::uint64_t labelTextGetterAt=0,labelRotationGetterAt=0,labelFontGetterAt=0;
    std::uint64_t resourceUnavailableAt=0,resourceSetAmountAt=0,resourceRespawnAt=0,resourceIntervalAt=0,gameTimeAt=0,timeProviderAt=0,foliageDepictableAt=0;
    std::uint64_t playerTickAt=0,playerPingAt=0,actorTeleportAt=0,processEventAt=0,lodestoneTryTeleportAt=0,lodestoneCanTeleportAt=0;
    std::uint64_t questGetStateAt=0,questCurrentObjectiveAt=0,adminPlayerControllerConstructorAt=0,adminEnableCheatsNativeAt=0;
    std::uint64_t adminStaticConstructAt=0,adminStaticParamsConstructorAt=0,adminCheatManagerInitAt=0,adminNativeSkillResetAt=0,adminNativeSkillXpAt=0;
    std::uint64_t activityHealthGetterAt=0,activityAttributesGetterAt=0,activityIsDeadAt=0,activitySkillGetterAt=0,activitySkillXpAt=0;
    std::uint64_t activityRecipeQueryAt=0,activityMaterialQueryAt=0,activityPerkQueryAt=0,activityRegionGetterAt=0,activityRegionRevealAt=0,activityRegionBitmapQueryAt=0;
    std::uint64_t delayedTeleportAt=0,delayedTeleportWrapperAt=0,teleportWithParamsAt=0,teleportSuccessAt=0,playerBedRespawnAt=0,buildingEndPlayAt=0;
    std::uint64_t kismetLineTraceConstructAt=0,kismetLineTraceExecAt=0;
    std::uint64_t storageOwnerAt=0,storagePrivateAt=0,storageLinkableAt=0,storageSetLinkableReflectionAt=0,storageSetLinkableNativeAt=0,storageRegisterLinkedAt=0,storageUnregisterLinkedAt=0,storageItemsAt=0,storageItemDataAt=0,storageSetStackSizeAt=0,storageSetOwningCharacterGuidAt=0;
    std::uint64_t storageAddItemByDataAt=0,storageCanAddItemByDataAt=0,storageMoveItemAt=0,storageRemoveFromSlotAt=0;
    std::uint64_t storageCanAddItemAt=0,storageAddItemAt=0,storageCopyItemAt=0,storageItemPowerAt=0,storageCanMasterworkAt=0,storageApplyMasterworkAt=0,storageOnRepMasterworkAt=0;
    std::uint64_t storageStackCountAt=0,storageCategoryAt=0,storageBasePowerAt=0,storageCategoryIconAt=0,worldTickAt=0;
    std::uint64_t storageCanAddItemsAt=0,storageAddItemsAt=0,buildingRequirementsAt=0,memoryFreeAt=0,memoryReallocAt=0,survivalDifficultyOnRepAt=0,survivalDifficultyUpdateAt=0;
    std::uint64_t storageEmptySlotsAt=0,storageFilledSlotsAt=0;
    std::uint64_t storageMoveItemInternalAt=0,renameableGetCustomNameAt=0,renameableGetSetterIdAt=0,renameableSetCustomNameAt=0,renameableStaticClassAt=0,doesImplementInterfaceAt=0,serverSetObjectCustomNameAt=0,fTextFromStringAt=0,uniqueNetIdDestructorAt=0,fTextDestructorAt=0;
    std::uint64_t playerPagedSlotValidAt=0,playerPagedSlotOffsetAt=0,playerPagedSlotCountAt=0,playerLoadoutSlotValidAt=0,playerLoadoutAddItemToSlotAt=0,playerLoadoutRemoveItemAt=0;
    unsigned storageMoveInventoryRpcMatches=0,storageSplitStackRpcMatches=0,storageSplitPutRpcMatches=0;
    unsigned storageCompleteBuildingRpcMatches=0,storagePartialBuildingRpcMatches=0;
    std::uint64_t storageCompleteBuildingRpcAt=0,storagePartialBuildingRpcAt=0;
    std::uint64_t validateBuildingMaterialsAt=0,validateBuildingDonationAt=0,addBuildingCompletionAt=0,setBuildingCompletionAt=0,forceBuildingCompletionAt=0,onBuildingPlacedAt=0,spawnBuildingAt=0,shouldIgnoreBuildingMaterialsAt=0;
    std::uint64_t storageMoveInventoryRpcWrapperAt=0,storageSplitStackRpcWrapperAt=0,storageSplitPutRpcWrapperAt=0;
    std::uint64_t storageCompleteBuildingRpcWrapperAt=0,storagePartialBuildingRpcWrapperAt=0;
    std::uint64_t actorFlushNetDormancyAt=0,actorForceNetUpdateAt=0;
    std::uint64_t graveGetInventoryAt=0,graveGetOwnerAt=0,graveCanAccessAt=0,graveRemoveAt=0,graveMoveAllAt=0,graveRegistryAt=0,graveRegisterAt=0,graveUnregisterAt=0;
    std::uint64_t graveRespawnActorAt=0,graveRestoreFromLevelAt=0,graveRegisterStreamingAt=0,graveUnregisterStreamingAt=0,graveStreamingCompleteAt=0,graveProviderSourcesAt=0,gravePlayerSourcesAt=0,graveStreamingSourceCopyAt=0,graveStreamingSourceDestroyAt=0;
    auto nameOf=[&](const SymbolRecord&r){if(r.nameOffset>=names.size())return std::string();auto e=names.find('\n',r.nameOffset);return names.substr(r.nameOffset,e-r.nameOffset);};
    std::uint64_t namePoolGetterAt=0,objectArrayConstructorAt=0;
    for(const auto&r:records){const auto n=nameOf(r);if(n==namePoolGetter)namePoolGetterAt=namePoolGetterAt?std::min(namePoolGetterAt,r.address):r.address;if(n==objectArrayConstructor)objectArrayConstructorAt=objectArrayConstructorAt?std::min(objectArrayConstructorAt,r.address):r.address;}
    for(const auto&r:records){const auto n=nameOf(r);if(n==memoryRealloc)memoryReallocAt=memoryReallocAt?std::min(memoryReallocAt,r.address):r.address;if(n==survivalDifficultyOnRep)survivalDifficultyOnRepAt=survivalDifficultyOnRepAt?std::min(survivalDifficultyOnRepAt,r.address):r.address;if(n==survivalDifficultyUpdate)survivalDifficultyUpdateAt=survivalDifficultyUpdateAt?std::min(survivalDifficultyUpdateAt,r.address):r.address;}
    for(const auto&r:records){auto n=nameOf(r);if(n==killed){killedAt=killedAt?std::min(killedAt,r.address):r.address;++killedNames;}if(n==death){deathAt=deathAt?std::min(deathAt,r.address):r.address;deathEnd=std::max(deathEnd,r.address+16);}if(n==display)displayAt=displayAt?std::min(displayAt,r.address):r.address;if(n==mapRegion)mapRegionAt=mapRegionAt?std::min(mapRegionAt,r.address):r.address;if(n==regionNameGetter)regionNameGetterAt=regionNameGetterAt?std::min(regionNameGetterAt,r.address):r.address;if(n==dungeon)dungeonAt=dungeonAt?std::min(dungeonAt,r.address):r.address;if(n==registryInstance)registryInstanceAt=registryInstanceAt?std::min(registryInstanceAt,r.address):r.address;if(n==registryLodestones)registryLodestonesAt=registryLodestonesAt?std::min(registryLodestonesAt,r.address):r.address;if(n==lodestoneLocation)lodestoneLocationAt=lodestoneLocationAt?std::min(lodestoneLocationAt,r.address):r.address;if(n==nodestoneBeginPlay)nodestoneBeginPlayAt=nodestoneBeginPlayAt?std::min(nodestoneBeginPlayAt,r.address):r.address;if(n==nodestoneSubsystem)nodestoneSubsystemAt=nodestoneSubsystemAt?std::min(nodestoneSubsystemAt,r.address):r.address;if(n==teleportTargetNames)teleportTargetNamesAt=teleportTargetNamesAt?std::min(teleportTargetNamesAt,r.address):r.address;if(n==teleportTargetTransform)teleportTargetTransformAt=teleportTargetTransformAt?std::min(teleportTargetTransformAt,r.address):r.address;if(n==nodestonePerformTeleport)nodestonePerformTeleportAt=nodestonePerformTeleportAt?std::min(nodestonePerformTeleportAt,r.address):r.address;if(n==teleportToNamedLocation)teleportToNamedLocationAt=teleportToNamedLocationAt?std::min(teleportToNamedLocationAt,r.address):r.address;if(n==labelTextGetter)labelTextGetterAt=labelTextGetterAt?std::min(labelTextGetterAt,r.address):r.address;if(n==labelRotationGetter)labelRotationGetterAt=labelRotationGetterAt?std::min(labelRotationGetterAt,r.address):r.address;if(n==labelFontGetter)labelFontGetterAt=labelFontGetterAt?std::min(labelFontGetterAt,r.address):r.address;if(n==resourceUnavailable)resourceUnavailableAt=resourceUnavailableAt?std::min(resourceUnavailableAt,r.address):r.address;if(n==resourceSetAmount)resourceSetAmountAt=resourceSetAmountAt?std::min(resourceSetAmountAt,r.address):r.address;if(n==resourceRespawn)resourceRespawnAt=resourceRespawnAt?std::min(resourceRespawnAt,r.address):r.address;if(n==resourceInterval)resourceIntervalAt=resourceIntervalAt?std::min(resourceIntervalAt,r.address):r.address;if(n==gameTime)gameTimeAt=gameTimeAt?std::min(gameTimeAt,r.address):r.address;if(n==timeProvider)timeProviderAt=timeProviderAt?std::min(timeProviderAt,r.address):r.address;if(n.find("AWorldActor::GetFoliageDepictableComponent_Implementation()")!=std::string::npos)foliageDepictableAt=foliageDepictableAt?std::min(foliageDepictableAt,r.address):r.address;}
    for(const auto&r:records){auto n=nameOf(r);if(n==playerTick)playerTickAt=playerTickAt?std::min(playerTickAt,r.address):r.address;if(n==playerPing)playerPingAt=playerPingAt?std::min(playerPingAt,r.address):r.address;if(n==actorTeleport)actorTeleportAt=actorTeleportAt?std::min(actorTeleportAt,r.address):r.address;if(n==processEvent)processEventAt=processEventAt?std::min(processEventAt,r.address):r.address;if(n==lodestoneTryTeleport)lodestoneTryTeleportAt=lodestoneTryTeleportAt?std::min(lodestoneTryTeleportAt,r.address):r.address;if(n==lodestoneCanTeleport)lodestoneCanTeleportAt=lodestoneCanTeleportAt?std::min(lodestoneCanTeleportAt,r.address):r.address;if(n==storageOwner)storageOwnerAt=storageOwnerAt?std::min(storageOwnerAt,r.address):r.address;if(n==storagePrivate)storagePrivateAt=storagePrivateAt?std::min(storagePrivateAt,r.address):r.address;if(n==storageLinkable)storageLinkableAt=storageLinkableAt?std::min(storageLinkableAt,r.address):r.address;if(n==storageItems)storageItemsAt=storageItemsAt?std::min(storageItemsAt,r.address):r.address;if(n==storageItemData)storageItemDataAt=storageItemDataAt?std::min(storageItemDataAt,r.address):r.address;if(n==storageSetStackSize)storageSetStackSizeAt=storageSetStackSizeAt?std::min(storageSetStackSizeAt,r.address):r.address;if(n==storageSetOwningCharacterGuid)storageSetOwningCharacterGuidAt=storageSetOwningCharacterGuidAt?std::min(storageSetOwningCharacterGuidAt,r.address):r.address;if(n==storageAddItemByData)storageAddItemByDataAt=storageAddItemByDataAt?std::min(storageAddItemByDataAt,r.address):r.address;if(n==storageCanAddItemByData)storageCanAddItemByDataAt=storageCanAddItemByDataAt?std::min(storageCanAddItemByDataAt,r.address):r.address;if(n==storageMoveItem)storageMoveItemAt=storageMoveItemAt?std::min(storageMoveItemAt,r.address):r.address;if(n==storageRemoveFromSlot)storageRemoveFromSlotAt=storageRemoveFromSlotAt?std::min(storageRemoveFromSlotAt,r.address):r.address;if(n==storageStackCount)storageStackCountAt=storageStackCountAt?std::min(storageStackCountAt,r.address):r.address;if(n==storageCategory)storageCategoryAt=storageCategoryAt?std::min(storageCategoryAt,r.address):r.address;if(n==storageBasePower)storageBasePowerAt=storageBasePowerAt?std::min(storageBasePowerAt,r.address):r.address;if(n==storageCategoryIcon)storageCategoryIconAt=storageCategoryIconAt?std::min(storageCategoryIconAt,r.address):r.address;if(n==worldTick)worldTickAt=worldTickAt?std::min(worldTickAt,r.address):r.address;}
    for(const auto&r:records){const auto n=nameOf(r);if(n==playerPagedSlotValid)playerPagedSlotValidAt=playerPagedSlotValidAt?std::min(playerPagedSlotValidAt,r.address):r.address;if(n==playerPagedSlotOffset)playerPagedSlotOffsetAt=playerPagedSlotOffsetAt?std::min(playerPagedSlotOffsetAt,r.address):r.address;if(n==playerPagedSlotCount)playerPagedSlotCountAt=playerPagedSlotCountAt?std::min(playerPagedSlotCountAt,r.address):r.address;if(n==playerLoadoutSlotValid)playerLoadoutSlotValidAt=playerLoadoutSlotValidAt?std::min(playerLoadoutSlotValidAt,r.address):r.address;if(n==playerLoadoutAddItemToSlot)playerLoadoutAddItemToSlotAt=playerLoadoutAddItemToSlotAt?std::min(playerLoadoutAddItemToSlotAt,r.address):r.address;if(n==playerLoadoutRemoveItem)playerLoadoutRemoveItemAt=playerLoadoutRemoveItemAt?std::min(playerLoadoutRemoveItemAt,r.address):r.address;}
    for(const auto&r:records){const auto n=nameOf(r);if(n==storageSetLinkableReflection)storageSetLinkableReflectionAt=storageSetLinkableReflectionAt?std::min(storageSetLinkableReflectionAt,r.address):r.address;if(n==storageSetLinkableNative)storageSetLinkableNativeAt=storageSetLinkableNativeAt?std::min(storageSetLinkableNativeAt,r.address):r.address;if(n==storageRegisterLinked)storageRegisterLinkedAt=storageRegisterLinkedAt?std::min(storageRegisterLinkedAt,r.address):r.address;if(n==storageUnregisterLinked)storageUnregisterLinkedAt=storageUnregisterLinkedAt?std::min(storageUnregisterLinkedAt,r.address):r.address;}
    for(const auto&r:records){auto n=nameOf(r);if(n==delayedTeleport)delayedTeleportAt=delayedTeleportAt?std::min(delayedTeleportAt,r.address):r.address;if(n==delayedTeleportWrapper)delayedTeleportWrapperAt=delayedTeleportWrapperAt?std::min(delayedTeleportWrapperAt,r.address):r.address;if(n==teleportWithParams)teleportWithParamsAt=teleportWithParamsAt?std::min(teleportWithParamsAt,r.address):r.address;if(n==teleportSuccess)teleportSuccessAt=teleportSuccessAt?std::min(teleportSuccessAt,r.address):r.address;if(n==playerBedRespawn)playerBedRespawnAt=playerBedRespawnAt?std::min(playerBedRespawnAt,r.address):r.address;if(n==buildingEndPlay)buildingEndPlayAt=buildingEndPlayAt?std::min(buildingEndPlayAt,r.address):r.address;}
    for(const auto&r:records){
        const auto n=nameOf(r);
        if(n==kismetLineTraceConstruct)kismetLineTraceConstructAt=kismetLineTraceConstructAt?std::min(kismetLineTraceConstructAt,r.address):r.address;
        if(n==kismetLineTraceExec)kismetLineTraceExecAt=kismetLineTraceExecAt?std::min(kismetLineTraceExecAt,r.address):r.address;
    }
    for(const auto&r:records){auto n=nameOf(r);adminActivityReflection.erase(n);if(n==adminPlayerControllerConstructor)adminPlayerControllerConstructorAt=adminPlayerControllerConstructorAt?std::min(adminPlayerControllerConstructorAt,r.address):r.address;if(n==adminEnableCheatsNative)adminEnableCheatsNativeAt=adminEnableCheatsNativeAt?std::min(adminEnableCheatsNativeAt,r.address):r.address;if(n==adminStaticConstruct)adminStaticConstructAt=adminStaticConstructAt?std::min(adminStaticConstructAt,r.address):r.address;if(n==adminStaticParamsConstructor)adminStaticParamsConstructorAt=adminStaticParamsConstructorAt?std::min(adminStaticParamsConstructorAt,r.address):r.address;if(n==adminCheatManagerInit)adminCheatManagerInitAt=adminCheatManagerInitAt?std::min(adminCheatManagerInitAt,r.address):r.address;if(n==questGetState)questGetStateAt=questGetStateAt?std::min(questGetStateAt,r.address):r.address;if(n==questCurrentObjective)questCurrentObjectiveAt=questCurrentObjectiveAt?std::min(questCurrentObjectiveAt,r.address):r.address;if(n==activityHealthGetter)activityHealthGetterAt=activityHealthGetterAt?std::min(activityHealthGetterAt,r.address):r.address;if(n==activityAttributesGetter)activityAttributesGetterAt=activityAttributesGetterAt?std::min(activityAttributesGetterAt,r.address):r.address;if(n==activityIsDead)activityIsDeadAt=activityIsDeadAt?std::min(activityIsDeadAt,r.address):r.address;if(n==activitySkillGetter)activitySkillGetterAt=activitySkillGetterAt?std::min(activitySkillGetterAt,r.address):r.address;if(n==activitySkillXp)activitySkillXpAt=activitySkillXpAt?std::min(activitySkillXpAt,r.address):r.address;if(n==activityRecipeQuery)activityRecipeQueryAt=activityRecipeQueryAt?std::min(activityRecipeQueryAt,r.address):r.address;if(n==activityMaterialQuery)activityMaterialQueryAt=activityMaterialQueryAt?std::min(activityMaterialQueryAt,r.address):r.address;if(n==activityPerkQuery)activityPerkQueryAt=activityPerkQueryAt?std::min(activityPerkQueryAt,r.address):r.address;if(n==activityRegionGetter)activityRegionGetterAt=activityRegionGetterAt?std::min(activityRegionGetterAt,r.address):r.address;if(n==activityRegionReveal)activityRegionRevealAt=activityRegionRevealAt?std::min(activityRegionRevealAt,r.address):r.address;if(n==activityRegionBitmapQuery)activityRegionBitmapQueryAt=activityRegionBitmapQueryAt?std::min(activityRegionBitmapQueryAt,r.address):r.address;}
    for(const auto&r:records){const auto n=nameOf(r);if(n==adminNativeSkillReset)adminNativeSkillResetAt=adminNativeSkillResetAt?std::min(adminNativeSkillResetAt,r.address):r.address;if(n==adminNativeSkillXp)adminNativeSkillXpAt=adminNativeSkillXpAt?std::min(adminNativeSkillXpAt,r.address):r.address;}
    if(!killedAt||!deathAt||!displayAt||!mapRegionAt||!regionNameGetterAt||!dungeonAt||killedNames<1){std::cerr<<"required exact symbols missing\n";return 4;}
    if(!questGetStateAt||!questCurrentObjectiveAt){std::cerr<<"quest progress query symbols missing\n";return 4;}
    for(const auto&r:records){const auto n=nameOf(r);if(n==storageCanAddItem)storageCanAddItemAt=storageCanAddItemAt?std::min(storageCanAddItemAt,r.address):r.address;if(n==storageAddItem)storageAddItemAt=storageAddItemAt?std::min(storageAddItemAt,r.address):r.address;if(n==storageCopyItem)storageCopyItemAt=storageCopyItemAt?std::min(storageCopyItemAt,r.address):r.address;if(n==storageItemPower)storageItemPowerAt=storageItemPowerAt?std::min(storageItemPowerAt,r.address):r.address;if(n==storageCanMasterwork)storageCanMasterworkAt=storageCanMasterworkAt?std::min(storageCanMasterworkAt,r.address):r.address;if(n==storageApplyMasterwork)storageApplyMasterworkAt=storageApplyMasterworkAt?std::min(storageApplyMasterworkAt,r.address):r.address;if(n==storageOnRepMasterwork)storageOnRepMasterworkAt=storageOnRepMasterworkAt?std::min(storageOnRepMasterworkAt,r.address):r.address;}
    if(!activityHealthGetterAt||!activityAttributesGetterAt||!activityIsDeadAt||!activitySkillGetterAt||!activitySkillXpAt||!activityRecipeQueryAt||!activityMaterialQueryAt||!activityPerkQueryAt||!activityRegionGetterAt||!activityRegionRevealAt||!activityRegionBitmapQueryAt){std::cerr<<"recent activity source symbols missing\n";return 4;}
    if(!adminActivityReflection.empty()){
        std::cerr<<"admin activity test reflection symbols missing:";
        for(const auto& symbol:adminActivityReflection)std::cerr<<"\n  "<<symbol;
        std::cerr<<"\n";
        return 4;
    }
    if(!adminNativeSkillResetAt||!adminNativeSkillXpAt){std::cerr<<"admin activity native skill reset or XP symbol missing\n";return 4;}
    if(!registryInstanceAt||!registryLodestonesAt||!lodestoneLocationAt){std::cerr<<"lodestone registry symbols missing\n";return 4;}
    if(!nodestoneBeginPlayAt||!nodestoneSubsystemAt){std::cerr<<"nodestone teleporter symbols missing\n";return 4;}
    if(!teleportTargetNamesAt||!teleportTargetTransformAt){std::cerr<<"teleport destination registry symbols missing\n";return 4;}
    if(!nodestonePerformTeleportAt||!teleportToNamedLocationAt){std::cerr<<"native nodestone teleport symbols missing\n";return 4;}
    if(!labelTextGetterAt||!labelRotationGetterAt||!labelFontGetterAt){std::cerr<<"map label getter symbols missing\n";return 4;}
    if(!resourceUnavailableAt||!resourceSetAmountAt||!resourceRespawnAt||!resourceIntervalAt||!gameTimeAt||!timeProviderAt||!foliageDepictableAt){std::cerr<<"resource tracking symbols missing\n";return 4;}
    if(!playerTickAt||!actorTeleportAt||!processEventAt||!lodestoneTryTeleportAt||!lodestoneCanTeleportAt){std::cerr<<"admin teleport symbols missing\n";return 4;}
    if(!delayedTeleportAt||!delayedTeleportWrapperAt||!teleportWithParamsAt||!teleportSuccessAt||!playerBedRespawnAt){std::cerr<<"admin delayed teleport, home destination, wrapper, effect, or parameter pipeline symbols missing\n";return 4;}
    if(!kismetLineTraceConstructAt||!kismetLineTraceExecAt){std::cerr<<"storage teleport ground-trace reflection symbols missing\n";return 4;}
    if(!storageOwnerAt||!storagePrivateAt||!storageLinkableAt||!storageItemsAt||!storageItemDataAt||!storageSetStackSizeAt){std::cerr<<"storage symbols missing\n";return 4;}
    if(!storageSetOwningCharacterGuidAt||!storageSetLinkableReflectionAt||!storageSetLinkableNativeAt||!storageRegisterLinkedAt||!storageUnregisterLinkedAt){std::cerr<<"storage ownership or linked-membership transfer symbol missing\n";return 4;}
    if(!storageAddItemByDataAt||!storageCanAddItemByDataAt||!storageMoveItemAt||!storageRemoveFromSlotAt||!storageStackCountAt||!worldTickAt){std::cerr<<"storage mutation symbols missing\n";return 4;}
    if(!storageCanAddItemAt||!storageAddItemAt||!storageCopyItemAt||!storageItemPowerAt||!storageCanMasterworkAt||!storageApplyMasterworkAt||!storageOnRepMasterworkAt){std::cerr<<"exact item copy or masterwork symbols missing\n";return 4;}
    auto hasExactSymbol=[&](const std::string&symbol){return names.find(symbol+'\n')!=std::string::npos;};
    if(!hasExactSymbol(playerInventoryGetter)||!hasExactSymbol(playerPersonalInventoryGetter)||!hasExactSymbol(playerLoadoutGetter)||!hasExactSymbol(playerLoadoutSlot)||!playerPagedSlotValidAt||!playerPagedSlotOffsetAt||!playerPagedSlotCountAt||!playerLoadoutSlotValidAt||!playerLoadoutAddItemToSlotAt||!playerLoadoutRemoveItemAt){std::cerr<<"player inventory, personal chest, or eight-slot loadout symbols missing\n";return 4;}
    if(!buildingEndPlayAt){std::cerr<<"storage removal tracking symbol missing\n";return 4;}
    for(const auto&r:records){auto n=nameOf(r);if(n==storageMoveInventoryRpc)++storageMoveInventoryRpcMatches;if(n==storageSplitStackRpc)++storageSplitStackRpcMatches;if(n==storageSplitPutRpc)++storageSplitPutRpcMatches;if(n==storageMoveInventoryRpcWrapper)storageMoveInventoryRpcWrapperAt=storageMoveInventoryRpcWrapperAt?std::min(storageMoveInventoryRpcWrapperAt,r.address):r.address;if(n==storageSplitStackRpcWrapper)storageSplitStackRpcWrapperAt=storageSplitStackRpcWrapperAt?std::min(storageSplitStackRpcWrapperAt,r.address):r.address;if(n==storageSplitPutRpcWrapper)storageSplitPutRpcWrapperAt=storageSplitPutRpcWrapperAt?std::min(storageSplitPutRpcWrapperAt,r.address):r.address;if(n==actorFlushNetDormancy)actorFlushNetDormancyAt=actorFlushNetDormancyAt?std::min(actorFlushNetDormancyAt,r.address):r.address;if(n==actorForceNetUpdate)actorForceNetUpdateAt=actorForceNetUpdateAt?std::min(actorForceNetUpdateAt,r.address):r.address;if(n==storageCanAddItems)storageCanAddItemsAt=storageCanAddItemsAt?std::min(storageCanAddItemsAt,r.address):r.address;if(n==storageAddItems)storageAddItemsAt=storageAddItemsAt?std::min(storageAddItemsAt,r.address):r.address;if(n==buildingRequirements)buildingRequirementsAt=buildingRequirementsAt?std::min(buildingRequirementsAt,r.address):r.address;if(n==memoryFree)memoryFreeAt=memoryFreeAt?std::min(memoryFreeAt,r.address):r.address;if(n==storageEmptySlots)storageEmptySlotsAt=storageEmptySlotsAt?std::min(storageEmptySlotsAt,r.address):r.address;if(n==storageFilledSlots)storageFilledSlotsAt=storageFilledSlotsAt?std::min(storageFilledSlotsAt,r.address):r.address;if(n==storageMoveItemInternal)storageMoveItemInternalAt=storageMoveItemInternalAt?std::min(storageMoveItemInternalAt,r.address):r.address;if(n==renameableGetCustomName)renameableGetCustomNameAt=renameableGetCustomNameAt?std::min(renameableGetCustomNameAt,r.address):r.address;if(n==renameableGetSetterId)renameableGetSetterIdAt=renameableGetSetterIdAt?std::min(renameableGetSetterIdAt,r.address):r.address;if(n==renameableSetCustomName)renameableSetCustomNameAt=renameableSetCustomNameAt?std::min(renameableSetCustomNameAt,r.address):r.address;if(n==renameableStaticClass)renameableStaticClassAt=renameableStaticClassAt?std::min(renameableStaticClassAt,r.address):r.address;if(n==doesImplementInterface)doesImplementInterfaceAt=doesImplementInterfaceAt?std::min(doesImplementInterfaceAt,r.address):r.address;if(n==serverSetObjectCustomName)serverSetObjectCustomNameAt=serverSetObjectCustomNameAt?std::min(serverSetObjectCustomNameAt,r.address):r.address;if(n==fTextFromString)fTextFromStringAt=fTextFromStringAt?std::min(fTextFromStringAt,r.address):r.address;if(n==uniqueNetIdDestructor)uniqueNetIdDestructorAt=uniqueNetIdDestructorAt?std::min(uniqueNetIdDestructorAt,r.address):r.address;if(n==fTextDestructor)fTextDestructorAt=fTextDestructorAt?std::min(fTextDestructorAt,r.address):r.address;}
    for(const auto&r:records){const auto n=nameOf(r);if(n==storageCompleteBuildingRpc){++storageCompleteBuildingRpcMatches;storageCompleteBuildingRpcAt=storageCompleteBuildingRpcAt?std::min(storageCompleteBuildingRpcAt,r.address):r.address;}if(n==storagePartialBuildingRpc){++storagePartialBuildingRpcMatches;storagePartialBuildingRpcAt=storagePartialBuildingRpcAt?std::min(storagePartialBuildingRpcAt,r.address):r.address;}if(n==storageCompleteBuildingRpcWrapper)storageCompleteBuildingRpcWrapperAt=storageCompleteBuildingRpcWrapperAt?std::min(storageCompleteBuildingRpcWrapperAt,r.address):r.address;if(n==storagePartialBuildingRpcWrapper)storagePartialBuildingRpcWrapperAt=storagePartialBuildingRpcWrapperAt?std::min(storagePartialBuildingRpcWrapperAt,r.address):r.address;if(n==validateBuildingMaterials)validateBuildingMaterialsAt=validateBuildingMaterialsAt?std::min(validateBuildingMaterialsAt,r.address):r.address;if(n==validateBuildingDonation)validateBuildingDonationAt=validateBuildingDonationAt?std::min(validateBuildingDonationAt,r.address):r.address;if(n==addBuildingCompletion)addBuildingCompletionAt=addBuildingCompletionAt?std::min(addBuildingCompletionAt,r.address):r.address;if(n==setBuildingCompletion)setBuildingCompletionAt=setBuildingCompletionAt?std::min(setBuildingCompletionAt,r.address):r.address;if(n==forceBuildingCompletion)forceBuildingCompletionAt=forceBuildingCompletionAt?std::min(forceBuildingCompletionAt,r.address):r.address;if(n==onBuildingPlaced)onBuildingPlacedAt=onBuildingPlacedAt?std::min(onBuildingPlacedAt,r.address):r.address;if(n==spawnBuilding)spawnBuildingAt=spawnBuildingAt?std::min(spawnBuildingAt,r.address):r.address;if(n==shouldIgnoreBuildingMaterials)shouldIgnoreBuildingMaterialsAt=shouldIgnoreBuildingMaterialsAt?std::min(shouldIgnoreBuildingMaterialsAt,r.address):r.address;}
    for(const auto&r:records){auto n=nameOf(r);if(n==graveGetInventory)graveGetInventoryAt=graveGetInventoryAt?std::min(graveGetInventoryAt,r.address):r.address;if(n==graveGetOwner)graveGetOwnerAt=graveGetOwnerAt?std::min(graveGetOwnerAt,r.address):r.address;if(n==graveCanAccess)graveCanAccessAt=graveCanAccessAt?std::min(graveCanAccessAt,r.address):r.address;if(n==graveRemove)graveRemoveAt=graveRemoveAt?std::min(graveRemoveAt,r.address):r.address;if(n==graveMoveAll)graveMoveAllAt=graveMoveAllAt?std::min(graveMoveAllAt,r.address):r.address;if(n==graveRegistry)graveRegistryAt=graveRegistryAt?std::min(graveRegistryAt,r.address):r.address;if(n==graveRespawnActor)graveRespawnActorAt=graveRespawnActorAt?std::min(graveRespawnActorAt,r.address):r.address;if(n==graveRestoreFromLevel)graveRestoreFromLevelAt=graveRestoreFromLevelAt?std::min(graveRestoreFromLevelAt,r.address):r.address;if(n==graveRegisterStreaming)graveRegisterStreamingAt=graveRegisterStreamingAt?std::min(graveRegisterStreamingAt,r.address):r.address;if(n==graveUnregisterStreaming)graveUnregisterStreamingAt=graveUnregisterStreamingAt?std::min(graveUnregisterStreamingAt,r.address):r.address;if(n==graveStreamingComplete)graveStreamingCompleteAt=graveStreamingCompleteAt?std::min(graveStreamingCompleteAt,r.address):r.address;if(n==graveProviderSources)graveProviderSourcesAt=graveProviderSourcesAt?std::min(graveProviderSourcesAt,r.address):r.address;if(n==gravePlayerSources)gravePlayerSourcesAt=gravePlayerSourcesAt?std::min(gravePlayerSourcesAt,r.address):r.address;if(n==graveStreamingSourceCopy)graveStreamingSourceCopyAt=graveStreamingSourceCopyAt?std::min(graveStreamingSourceCopyAt,r.address):r.address;if(n==graveStreamingSourceDestroy)graveStreamingSourceDestroyAt=graveStreamingSourceDestroyAt?std::min(graveStreamingSourceDestroyAt,r.address):r.address;}
    for(const auto&r:records){const auto n=nameOf(r);if(n==graveRegister)graveRegisterAt=graveRegisterAt?std::min(graveRegisterAt,r.address):r.address;if(n==graveUnregister)graveUnregisterAt=graveUnregisterAt?std::min(graveUnregisterAt,r.address):r.address;}
    if(!storageCategoryAt||!storageBasePowerAt||!storageCategoryIconAt){std::cerr<<"storage catalog metadata symbols missing\n";return 4;}
    if(!storageCanAddItemsAt||!storageAddItemsAt||!buildingRequirementsAt||!memoryFreeAt||!memoryReallocAt){std::cerr<<"recipe batch, building requirement, or allocator symbols missing\n";return 4;}
    if(!survivalDifficultyOnRepAt||!survivalDifficultyUpdateAt){std::cerr<<"owner-only survival difficulty replication symbols missing\n";return 4;}
    if(!hasExactSymbol(stringToNameReflection)){std::cerr<<"owner-only difficulty tag construction reflection symbol missing\n";return 4;}
    if(!storageEmptySlotsAt||!storageFilledSlotsAt){std::cerr<<"storage slot count symbols missing\n";return 4;}
    if(!storageMoveItemInternalAt||!renameableGetCustomNameAt||!renameableGetSetterIdAt||!renameableSetCustomNameAt||!renameableStaticClassAt||!doesImplementInterfaceAt||!serverSetObjectCustomNameAt||!fTextFromStringAt||!uniqueNetIdDestructorAt||!fTextDestructorAt){
        std::cerr<<"storage organization or rename symbols missing:";
        for(const auto& missing:std::initializer_list<std::pair<std::uint64_t,const char*>>{
            {storageMoveItemInternalAt,"storageMoveItemInternal"},{renameableGetCustomNameAt,"renameableGetCustomName"},
            {renameableGetSetterIdAt,"renameableGetSetterId"},{renameableSetCustomNameAt,"renameableSetCustomName"},
            {renameableStaticClassAt,"renameableStaticClass"},{doesImplementInterfaceAt,"doesImplementInterface"},
            {serverSetObjectCustomNameAt,"serverSetObjectCustomName"},{fTextFromStringAt,"fTextFromString"},
            {uniqueNetIdDestructorAt,"uniqueNetIdDestructor"},{fTextDestructorAt,"fTextDestructor"}})
            if(!missing.first)std::cerr<<"\n  "<<missing.second;
        std::cerr<<"\n";
        return 4;
    }
    if(storageMoveInventoryRpcMatches!=1||storageSplitStackRpcMatches!=1||storageSplitPutRpcMatches!=1){std::cerr<<"storage withdrawal RPC symbols missing or ambiguous\n";return 4;}
    if(!storageMoveInventoryRpcWrapperAt||!storageSplitStackRpcWrapperAt||!storageSplitPutRpcWrapperAt){std::cerr<<"storage withdrawal RPC wrapper symbols missing\n";return 4;}
    if(storageCompleteBuildingRpcMatches!=1||storagePartialBuildingRpcMatches!=1||!storageCompleteBuildingRpcWrapperAt||!storagePartialBuildingRpcWrapperAt){std::cerr<<"linked-building consumption RPC symbols missing or ambiguous\n";return 4;}
    if(!validateBuildingMaterialsAt||!validateBuildingDonationAt||!addBuildingCompletionAt||!setBuildingCompletionAt||!forceBuildingCompletionAt||!onBuildingPlacedAt||!spawnBuildingAt||!shouldIgnoreBuildingMaterialsAt){
        std::cerr<<"building material validation, spawn, ignore-cost, or completion symbols missing:";
        for(const auto& missing:std::initializer_list<std::pair<std::uint64_t,const char*>>{
            {validateBuildingMaterialsAt,"validateBuildingMaterials"},{validateBuildingDonationAt,"validateBuildingDonation"},
            {addBuildingCompletionAt,"addBuildingCompletion"},{setBuildingCompletionAt,"setBuildingCompletion"},
            {forceBuildingCompletionAt,"forceBuildingCompletion"},{onBuildingPlacedAt,"onBuildingPlaced"},{spawnBuildingAt,"spawnBuilding"},
            {shouldIgnoreBuildingMaterialsAt,"shouldIgnoreBuildingMaterials"}})
            if(!missing.first)std::cerr<<"\n  "<<missing.second;
        std::cerr<<"\n";
        return 4;
    }
    if(!actorFlushNetDormancyAt||!actorForceNetUpdateAt){std::cerr<<"storage autofill replication wake symbols missing\n";return 4;}
    if(!graveGetInventoryAt||!graveGetOwnerAt||!graveCanAccessAt||!graveRemoveAt||!graveMoveAllAt||!graveRegistryAt||!graveRegisterAt||!graveUnregisterAt){
        std::cerr<<"gravestone ownership, inventory, registry, transfer, or authoritative lifecycle symbols missing:";
        for(const auto& missing:std::initializer_list<std::pair<std::uint64_t,const char*>>{
            {graveGetInventoryAt,"graveGetInventory"},{graveGetOwnerAt,"graveGetOwner"},
            {graveCanAccessAt,"graveCanAccess"},{graveRemoveAt,"graveRemove"},
            {graveMoveAllAt,"graveMoveAll"},{graveRegistryAt,"graveRegistry"},
            {graveRegisterAt,"graveRegister"},{graveUnregisterAt,"graveUnregister"}})
            if(!missing.first)std::cerr<<"\n  "<<missing.second;
        std::cerr<<"\n";
        return 4;
    }
    if(!graveRespawnActorAt||!graveRestoreFromLevelAt||!graveRegisterStreamingAt||!graveUnregisterStreamingAt||!graveStreamingCompleteAt||!graveProviderSourcesAt||!gravePlayerSourcesAt||!graveStreamingSourceCopyAt||!graveStreamingSourceDestroyAt){std::cerr<<"gravestone SPUD restore or World Partition streaming symbols missing\n";return 4;}
    std::ifstream bf(argv[1],std::ios::binary);std::vector<unsigned char> binary((std::istreambuf_iterator<char>(bf)),{});
    auto containsContractText=[&](const char* text){return CompatibilityChecks::ContainsContractText(binary,text);};
    if(!containsContractText("LogMapRegions")||!containsContractText("Revealing map region [%s] (Region %d) for player [%s]")){
        std::cerr<<"region discovery log contract missing\n";return 5;
    }
    if(!containsContractText("CompressedPing")){std::cerr<<"player ping property contract missing\n";return 5;}
    if(!containsContractText("Server_MoveItemBetweenInventories")||!containsContractText("Server_SplitStack")||!containsContractText("Server_SplitAndPutStack")){std::cerr<<"storage withdrawal RPC reflection contract missing\n";return 5;}
    if(!containsContractText("Server_ConsumeItemsFromCompletingBuilding")||!containsContractText("Server_ConsumeItemsFromPartiallyCompletingBuilding")){std::cerr<<"linked-building consumption RPC reflection contract missing\n";return 5;}
    if(!containsContractText("FlushNetDormancy")||!containsContractText("ForceNetUpdate")){std::cerr<<"storage autofill replication reflection contract missing\n";return 5;}
    for(const char*slotType:{"EInventorySlotType::InventoryItems","EInventorySlotType::InventoryRunes","EInventorySlotType::InventoryAmmunition","EInventorySlotType::QuickAction","EInventorySlotType::Loadout"})if(!containsContractText(slotType)){std::cerr<<"player paged-inventory enum contract missing\n";return 5;}
    for(const char*slotType:{"ELoadoutSlot::Head","ELoadoutSlot::Body","ELoadoutSlot::Legs","ELoadoutSlot::Cape","ELoadoutSlot::Trinket","ELoadoutSlot::HeldRight","ELoadoutSlot::Trinket2","ELoadoutSlotStrategy::Necklace"})if(!containsContractText(slotType)){std::cerr<<"player equipment enum contract missing\n";return 5;}
    if(binary.size()<sizeof(ElfHeader)){std::cerr<<"invalid ELF\n";return 5;} auto* eh=(ElfHeader*)binary.data();
    if(std::memcmp(eh->ident,"\177ELF",4)||eh->phoff+std::uint64_t(eh->phnum)*eh->phentsize>binary.size()){std::cerr<<"invalid ELF headers\n";return 5;}
    std::uint64_t baseVma=~0ULL,textOffset=0,textSize=0,textFile=0;
    for(unsigned i=0;i<eh->phnum;++i){auto*p=(ProgramHeader*)(binary.data()+eh->phoff+i*eh->phentsize);if(p->type==1)baseVma=std::min(baseVma,p->vaddr);}
    for(unsigned i=0;i<eh->phnum;++i){auto*p=(ProgramHeader*)(binary.data()+eh->phoff+i*eh->phentsize);if(p->type==1&&(p->flags&1)){textOffset=p->vaddr-baseVma;textSize=p->filesz;textFile=p->offset;}}
    auto fileAt=[&](std::uint64_t sym)->std::uint64_t{std::uint64_t v=sym+baseVma;for(unsigned i=0;i<eh->phnum;++i){auto*p=(ProgramHeader*)(binary.data()+eh->phoff+i*eh->phentsize);if(p->type==1&&v>=p->vaddr&&v<p->vaddr+p->filesz)return p->offset+(v-p->vaddr);}return UINT64_MAX;};
    {
        const auto ownerExecFile=fileAt(graveGetOwnerAt);
        std::uint64_t ownerAccessor=0;
        unsigned ownerAccessorMatches=0;
        if(ownerExecFile!=UINT64_MAX&&ownerExecFile+0x40<=binary.size())for(size_t i=ownerExecFile;i+5<=ownerExecFile+0x40;++i){
            if(binary[i]!=0xe8)continue;
            std::int32_t displacement=0;std::memcpy(&displacement,binary.data()+i+1,sizeof(displacement));
            const std::int64_t targetFile=std::int64_t(i)+5+displacement;
            const unsigned char ownerLayout[]={0x48,0x8d,0x87,0x10,0x04,0x00,0x00,0xc3};
            if(targetFile>=0&&std::uint64_t(targetFile)+sizeof(ownerLayout)<=binary.size()&&!std::memcmp(binary.data()+targetFile,ownerLayout,sizeof(ownerLayout))){
                ownerAccessor=(i-textFile+textOffset)+5+displacement;
                ++ownerAccessorMatches;
            }
        }
        if(ownerAccessorMatches!=1){std::cerr<<"gravestone owner accessor call relationship changed\n";return 12;}
        graveGetOwnerAt=ownerAccessor;
    }
    const unsigned char pagedSlotValidSignature[]={0x55,0x41,0x57,0x41,0x56,0x53,0x48,0x83,0xec,0x28};
    const unsigned char pagedSlotOffsetSignature[]={0x48,0x63,0x87,0x08,0x04,0x00,0x00,0x48,0x85,0xc0};
    const unsigned char pagedSlotCountSignature[]={0x85,0xf6,0x74,0x3e,0x48,0x63,0x8f,0x08,0x04,0x00,0x00};
    const unsigned char loadoutSlotValidSignature[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x18};
    const unsigned char loadoutAddItemSignature[]={0x55,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xec,0x20,0x89,0xd5,0x48,0x89,0xf3,0x49,0x89,0xff};
    const unsigned char loadoutRemoveItemSignature[]={0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xec,0x28,0x48,0x89,0xf3,0x49,0x89,0xff};
    for(const auto&check:{std::make_pair(playerPagedSlotValidAt,std::make_pair(pagedSlotValidSignature,sizeof(pagedSlotValidSignature))),std::make_pair(playerPagedSlotOffsetAt,std::make_pair(pagedSlotOffsetSignature,sizeof(pagedSlotOffsetSignature))),std::make_pair(playerPagedSlotCountAt,std::make_pair(pagedSlotCountSignature,sizeof(pagedSlotCountSignature))),std::make_pair(playerLoadoutSlotValidAt,std::make_pair(loadoutSlotValidSignature,sizeof(loadoutSlotValidSignature))),std::make_pair(playerLoadoutAddItemToSlotAt,std::make_pair(loadoutAddItemSignature,sizeof(loadoutAddItemSignature))),std::make_pair(playerLoadoutRemoveItemAt,std::make_pair(loadoutRemoveItemSignature,sizeof(loadoutRemoveItemSignature)))}){const auto at=fileAt(check.first);if(at==UINT64_MAX||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"player inventory page or loadout-slot ABI changed\n";return 9;}}
    const unsigned char storageSetLinkableSignature[]={0x41,0x56,0x53,0x48,0x83,0xec,0x18,0x89,0xf3,0x38,0x9f,0xf8,0x00,0x00,0x00,0x0f,0x84,0xae,0x00,0x00,0x00};
    const auto storageSetLinkableFile=fileAt(storageSetLinkableNativeAt);
    if(storageSetLinkableFile==UINT64_MAX||storageSetLinkableFile+sizeof(storageSetLinkableSignature)>binary.size()||std::memcmp(binary.data()+storageSetLinkableFile,storageSetLinkableSignature,sizeof(storageSetLinkableSignature))){std::cerr<<"storage linked-membership setter instruction signature changed\n";return 9;}
    const unsigned char adminCheatSlotsLayout[]={0x0f,0x11,0x83,0x28,0x04,0x00,0x00,0x0f,0x11,0x83,0x38,0x04,0x00,0x00};
    const unsigned char adminCheatClassLayout[]={0x4c,0x89,0xb3,0x30,0x04,0x00,0x00};
    const auto adminConstructorFile=fileAt(adminPlayerControllerConstructorAt);
    bool adminSlots=false,adminClass=false;
    if(adminConstructorFile!=UINT64_MAX&&adminConstructorFile+0x300<=binary.size())for(size_t i=adminConstructorFile;i<adminConstructorFile+0x300;++i){
        if(i+sizeof(adminCheatSlotsLayout)<=binary.size()&&!std::memcmp(binary.data()+i,adminCheatSlotsLayout,sizeof(adminCheatSlotsLayout)))adminSlots=true;
        if(i+sizeof(adminCheatClassLayout)<=binary.size()&&!std::memcmp(binary.data()+i,adminCheatClassLayout,sizeof(adminCheatClassLayout)))adminClass=true;
    }
    if(!adminSlots||!adminClass){std::cerr<<"admin activity cheat-manager native layout changed\n";return 9;}
    const unsigned char adminParamsConstructorLayout[]={0x53,0x48,0x89,0xfb,0x48,0x89,0x37,0xe8};
    const unsigned char adminStaticConstructLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x81,0xec,0x58,0x02,0x00,0x00};
    const unsigned char adminCheatInitLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x89,0xfb};
    for(const auto&check:{std::make_pair(adminStaticParamsConstructorAt,std::make_pair(adminParamsConstructorLayout,sizeof(adminParamsConstructorLayout))),std::make_pair(adminStaticConstructAt,std::make_pair(adminStaticConstructLayout,sizeof(adminStaticConstructLayout))),std::make_pair(adminCheatManagerInitAt,std::make_pair(adminCheatInitLayout,sizeof(adminCheatInitLayout)))}){
        const auto at=fileAt(check.first);if(at==UINT64_MAX||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){
            std::cerr<<"admin activity cheat-manager construction ABI changed\n";return 9;
        }
    }
    const unsigned char adminSkillResetSignature[]={0x41,0x56,0x53,0x50,0x48,0x8b,0x87,0xa8,0x00,0x00,0x00,0x80,0xb8,0x70,0x01,0x00,0x00,0x03,0x75,0x67,0x48,0x63,0x87,0x90,0x01,0x00,0x00,0x48,0x85,0xc0,0x74,0x5b,0x48,0x8b,0x9f,0x88,0x01,0x00,0x00,0x48,0xc1,0xe0,0x04,0x0f,0x1f,0x44,0x00,0x00};
    const auto adminSkillResetFile=fileAt(adminNativeSkillResetAt);const bool adminSkillResetAbi=adminSkillResetFile!=UINT64_MAX&&adminSkillResetFile+sizeof(adminSkillResetSignature)<=binary.size()&&!std::memcmp(binary.data()+adminSkillResetFile,adminSkillResetSignature,sizeof(adminSkillResetSignature));
    if(!adminSkillResetAbi){std::cerr<<"admin activity native skill-reset ABI changed\n";return 9;}
    const unsigned char adminSkillXpSignature[]={0x55,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xec,0x50,0x89,0xd5,0x49,0x89,0xf7,0x48,0x89,0xfb,0x4c,0x8d,0xb7,0xb8,0x01,0x00,0x00,0x4c,0x8b,0x26};
    const auto adminSkillXpFile=fileAt(adminNativeSkillXpAt);const bool adminSkillXpAbi=adminSkillXpFile!=UINT64_MAX&&adminSkillXpFile+sizeof(adminSkillXpSignature)<=binary.size()&&!std::memcmp(binary.data()+adminSkillXpFile,adminSkillXpSignature,sizeof(adminSkillXpSignature));
    if(!adminSkillXpAbi){std::cerr<<"admin activity native skill-XP ABI changed\n";return 9;}
    const unsigned char activityRegionBitmapLayout[]={0x83,0xfe,0x3e,0x77,0x0f,0x48,0x8b,0x87,0xe8,0x00,0x00,0x00,0x48,0x0f,0xa3,0xf0,0x0f,0x92,0xc0,0xc3};
    const auto activityRegionBitmapFile=fileAt(activityRegionBitmapQueryAt);const bool activityRegionBitmapAbi=activityRegionBitmapFile!=UINT64_MAX&&activityRegionBitmapFile+sizeof(activityRegionBitmapLayout)<=binary.size()&&!std::memcmp(binary.data()+activityRegionBitmapFile,activityRegionBitmapLayout,sizeof(activityRegionBitmapLayout));
    if(!activityRegionBitmapAbi){std::cerr<<"recent activity revealed-region bitmap ABI changed\n";return 9;}
    const unsigned char activityHealthLayout[]={0x48,0x8b,0x87,0x38,0x15,0x00,0x00,0x48,0x89,0x02,0xc3};
    const unsigned char activityAttributesLayout[]={0x48,0x8b,0x87,0x28,0x15,0x00,0x00,0x48,0x89,0x02,0xc3};
    const unsigned char activitySkillGetterLayout[]={0x48,0x8b,0x87,0x20,0x08,0x00,0x00,0x48,0x89,0x02,0xc3};
    for(const auto&check:{std::make_pair(activityHealthGetterAt,std::make_pair(activityHealthLayout,sizeof(activityHealthLayout))),std::make_pair(activityAttributesGetterAt,std::make_pair(activityAttributesLayout,sizeof(activityAttributesLayout))),std::make_pair(activitySkillGetterAt,std::make_pair(activitySkillGetterLayout,sizeof(activitySkillGetterLayout)))}){const auto at=fileAt(check.first);bool found=false;if(at!=UINT64_MAX)for(size_t delta=0;delta<=32&&!found;++delta)found=CompatibilityChecks::ExactBytesAt(binary,at+delta,check.second.first,check.second.second);if(!found){std::cerr<<"recent activity player component layout changed\n";return 11;}}
    // These complete-instruction prefixes prove the generated ProcessEvent
    // parameter structures used by the runtime fallback: source inventory is
    // at +0, and the optional destination inventory is at +16.
    const unsigned char moveInventoryRpcLayout[]={0x53,0x48,0x83,0xec,0x20,0x48,0x89,0xfb,0x48,0x89,0x34,0x24,0x89,0x54,0x24,0x08,0x48,0x89,0x4c,0x24,0x10,0x44,0x89,0x44,0x24,0x18};
    const unsigned char splitPutRpcLayout[]={0x53,0x48,0x83,0xec,0x20,0x48,0x89,0xfb,0x48,0x89,0x34,0x24,0x89,0x54,0x24,0x08,0x89,0x4c,0x24,0x0c,0x4c,0x89,0x44,0x24,0x10,0x44,0x89,0x4c,0x24,0x18};
    const unsigned char splitRpcLayout[]={0x53,0x48,0x83,0xec,0x10,0x48,0x89,0xfb,0x48,0x89,0x34,0x24,0x89,0x54,0x24,0x08,0x89,0x4c,0x24,0x0c};
    for(const auto&check:{std::make_pair(storageMoveInventoryRpcWrapperAt,std::make_pair(moveInventoryRpcLayout,sizeof(moveInventoryRpcLayout))),std::make_pair(storageSplitPutRpcWrapperAt,std::make_pair(splitPutRpcLayout,sizeof(splitPutRpcLayout))),std::make_pair(storageSplitStackRpcWrapperAt,std::make_pair(splitRpcLayout,sizeof(splitRpcLayout)))}){auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"storage withdrawal RPC parameter ABI changed\n";return 12;}}
    const unsigned char sig[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xEC,0x18,0x48,0x89,0x4C,0x24,0x10,0x8B,0x6F,0x50,0x8B,0x47,0x5C,0x8D,0x48,0x01};
    auto hash=Sha256(argv[1]);if(hash.empty())return 9;
    // The indexed name-block read and object-array constructor encode the
    // exact writable-image addresses used by this build. Keep the gate active
    // for byte-mutated fixtures whose SHA no longer matches the official ELF.
    if(hash=="cb738bf78b3cc184c255882868f978c58e849d0a47b89e29634948315870b064"||
       (namePoolGetterAt==0x04CD6DF0ULL&&objectArrayConstructorAt==0x04F415B0ULL)){
        const unsigned char namePoolReference[]={0x48,0x03,0x04,0xCD,0x80,0xB0,0xF5,0x0D};
        const unsigned char objectArrayReference[]={0x48,0xC7,0x05,0x69,0xE8,0xDE,0x08,0x90,0x65,0x01,0x0E};
        const auto nameReferenceFile=fileAt(namePoolGetterAt),objectReferenceFile=fileAt(objectArrayConstructorAt);
        if(namePoolGetterAt!=0x04CD6DF0ULL||objectArrayConstructorAt!=0x04F415B0ULL||
           nameReferenceFile==~0ULL||objectReferenceFile==~0ULL||
           !CompatibilityChecks::ExactBytesAt(binary,nameReferenceFile+0x27,namePoolReference,sizeof(namePoolReference))||
           !CompatibilityChecks::ExactBytesAt(binary,objectReferenceFile+0xB4,objectArrayReference,sizeof(objectArrayReference))){
            std::cerr<<"Unreal name-pool or object-array global reference changed\n";return 11;
        }
    }
    // The reviewed provider entry point is shared with resource respawn timing.
    // Check its complete instruction prefix for the new build, including
    // mutated fixtures whose file hash no longer matches the official SHA.
    const unsigned char timeProviderSig[]={0x48,0x85,0xFF,0x74,0x39,0x41,0x56,0x53,0x50,0x48,0x8B,0x07,0xFF,0x90,0x88,0x01,0x00,0x00};
    const auto timeProviderFile=fileAt(timeProviderAt);
    if((hash=="cb738bf78b3cc184c255882868f978c58e849d0a47b89e29634948315870b064"||timeProviderAt==0x0A8C2F90ULL)&&
       (timeProviderFile==~0ULL||timeProviderFile+sizeof(timeProviderSig)>binary.size()||std::memcmp(binary.data()+timeProviderFile,timeProviderSig,sizeof(timeProviderSig)))){std::cerr<<"game time provider ABI changed\n";return 11;}
    auto targetFile=fileAt(killedAt);if(targetFile==~0ULL||targetFile+sizeof(sig)>binary.size()||std::memcmp(binary.data()+targetFile,sig,sizeof(sig))){std::cerr<<"fatal hook signature mismatch\n";return 6;}
    size_t matches=0;for(size_t i=textFile;i+sizeof(sig)<=textFile+textSize;++i)if(!std::memcmp(binary.data()+i,sig,sizeof(sig)))++matches;
    if(matches!=1){std::cerr<<"fatal hook signature is not unique\n";return 7;}
    auto deathFile=fileAt(deathAt);auto deathLimit=fileAt(deathEnd);bool caller=false;
    if(deathFile!=~0ULL&&deathLimit!=~0ULL)for(size_t i=deathFile;i+5<=deathLimit;++i)if(binary[i]==0xE8){std::int32_t d;std::memcpy(&d,binary.data()+i+1,4);std::uint64_t callSym=(i-textFile+textOffset)+5+d;if(callSym==killedAt){caller=true;break;}}
    if(!caller){std::cerr<<"OnDeath no longer directly calls OnAIKilled\n";return 8;}
    auto getterFile=fileAt(regionNameGetterAt);std::uint32_t regionNameOffset=0;int getterCalls=0;
    if(getterFile==~0ULL||getterFile+64>binary.size()){std::cerr<<"region name getter outside ELF\n";return 9;}
    for(size_t i=getterFile;i+5<getterFile+64;++i)if(binary[i]==0xE8){
        std::int32_t d;std::memcpy(&d,binary.data()+i+1,4);std::int64_t target=std::int64_t(i)+5+d;
        if(target>=0&&std::uint64_t(target)+8<=binary.size()&&binary[target]==0x48&&binary[target+1]==0x8d&&binary[target+2]==0x87&&binary[target+7]==0xc3){
            std::memcpy(&regionNameOffset,binary.data()+target+3,4);++getterCalls;
        }
    }
    if(getterCalls!=1||regionNameOffset<0x100||regionNameOffset>0x2000){std::cerr<<"region name getter layout changed\n";return 9;}
    auto reflectedOffset=[&](const std::string& property,std::uint32_t minimum,std::uint32_t maximum){
        std::uint32_t result=0;int fields=0;
        for(size_t stringFile=0;stringFile<binary.size();++stringFile){
            auto found=std::search(binary.begin()+stringFile,binary.end(),property.begin(),property.end());
            if(found==binary.end())break;stringFile=static_cast<size_t>(found-binary.begin());
            if(stringFile+property.size()>=binary.size()||binary[stringFile+property.size()]!=0)continue;
            std::uint64_t stringVma=0;
            for(unsigned i=0;i<eh->phnum;++i){auto*p=(ProgramHeader*)(binary.data()+eh->phoff+i*eh->phentsize);if(p->type==1&&stringFile>=p->offset&&stringFile<p->offset+p->filesz){stringVma=p->vaddr+(stringFile-p->offset);break;}}
            if(!stringVma)continue;
            for(size_t descriptor=0;descriptor+56<=binary.size();++descriptor){
                std::uint64_t pointer=0;std::memcpy(&pointer,binary.data()+descriptor,8);if(pointer!=stringVma)continue;
                std::uint32_t encoded=0;std::memcpy(&encoded,binary.data()+descriptor+48,4);
                std::uint32_t offset=encoded>>16;if((encoded&0xffff)==1&&offset>=minimum&&offset<maximum){result=offset;++fields;}
            }
        }
        return fields==1?result:0;
    };
    std::uint32_t dungeonNameOffset=reflectedOffset("UserVisibleName",0x30,0xC0);
    std::uint32_t dungeonEntranceOffset=reflectedOffset("EntranceLocation",0x30,0xC0);
    if(dungeonNameOffset!=0x88||dungeonEntranceOffset!=0x38){std::cerr<<"dungeon field layout changed\n";return 9;}
    for(auto address:{registryInstanceAt,registryLodestonesAt,lodestoneLocationAt}){
        auto at=fileAt(address);if(at==~0ULL||at+8>binary.size()){
            std::cerr<<"lodestone function outside ELF\n";return 9;
        }
        bool any=false;for(size_t i=0;i<8;++i)any|=binary[at+i]!=0;
        if(!any){std::cerr<<"invalid lodestone function prologue\n";return 9;}
    }
    const unsigned char lodestoneArrayLayout[]={0x41,0x57,0x41,0x56,0x53,0x48,0x83,0xec,0x10,0x48,0x89,0xf8,0x80,0xbe,0x40,0x03,0x00,0x00,0x00};
    auto registryGetterFile=fileAt(registryLodestonesAt);
    if(registryGetterFile==~0ULL||registryGetterFile+sizeof(lodestoneArrayLayout)>binary.size()||
       std::memcmp(binary.data()+registryGetterFile,lodestoneArrayLayout,sizeof(lodestoneArrayLayout))){
        std::cerr<<"lodestone registry layout signature changed\n";return 9;
    }
    for(auto address:{nodestoneBeginPlayAt,nodestoneSubsystemAt}){
        auto at=fileAt(address);if(at==~0ULL||at+8>binary.size()){
            std::cerr<<"nodestone function outside ELF\n";return 9;
        }
        bool any=false;for(size_t i=0;i<8;++i)any|=binary[at+i]!=0;
        if(!any){std::cerr<<"invalid nodestone function prologue\n";return 9;}
    }
    auto directlyCalls=[&](std::uint64_t caller,std::uint64_t target,size_t span){
        const auto callerFile=fileAt(caller),targetFile=fileAt(target);
        if(callerFile==UINT64_MAX||targetFile==UINT64_MAX||callerFile+span>binary.size())return false;
        for(size_t i=callerFile;i+5<=callerFile+span;++i)if(binary[i]==0xE8){
            std::int32_t relative=0;std::memcpy(&relative,binary.data()+i+1,4);
            if(std::int64_t(i)+5+relative==std::int64_t(targetFile))return true;
        }
        return false;
    };
    for(auto address:{nodestonePerformTeleportAt,teleportToNamedLocationAt}){
        const auto at=fileAt(address);if(at==UINT64_MAX||at+16>binary.size()){
            std::cerr<<"native nodestone teleport function outside ELF\n";return 9;
        }
        bool any=false;for(size_t i=0;i<16;++i)any|=binary[at+i]!=0;
        if(!any){std::cerr<<"invalid native nodestone teleport function\n";return 9;}
    }
    // Both the switchable-teleporter interaction and the named-location entry
    // must converge on the exact reviewed TeleportWithParams implementation.
    if(!directlyCalls(nodestonePerformTeleportAt,teleportWithParamsAt,0x500)||
       !directlyCalls(teleportToNamedLocationAt,teleportWithParamsAt,0x300)){
        std::cerr<<"native nodestone named-location call relationship changed\n";return 9;
    }
    const unsigned char labelRotationLayout[]={0x48,0x8b,0x46,0x20,0x48,0x83,0xf8,0x01,0x48,0x83,0xd8,0xff,0x48,0x89,0x46,0x20,0xf3,0x0f,0x10,0x87,0xd0,0x07,0x00,0x00};
    const unsigned char labelFontLayout[]={0x48,0x8b,0x46,0x20,0x48,0x83,0xf8,0x01,0x48,0x83,0xd8,0xff,0x48,0x89,0x46,0x20,0xf3,0x0f,0x10,0x87,0xd4,0x07,0x00,0x00};
    const unsigned char labelTextLayout[]={0x41,0x56,0x53,0x48,0x83,0xec,0x18};
    for(const auto& check:{std::make_pair(labelRotationGetterAt,std::make_pair(labelRotationLayout,sizeof(labelRotationLayout))),std::make_pair(labelFontGetterAt,std::make_pair(labelFontLayout,sizeof(labelFontLayout))),std::make_pair(labelTextGetterAt,std::make_pair(labelTextLayout,sizeof(labelTextLayout)))}){
        auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||
           std::memcmp(binary.data()+at,check.second.first,check.second.second)){
            std::cerr<<"map label getter layout changed\n";return 9;
        }
    }
    const unsigned char unavailableLayout[]={0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x50,0x80,0xbf,0x70,0x01,0x00,0x00,0x03,0x0f,0x85,0x01,0x01,0x00,0x00,0x48,0x89,0xfb,0x80,0xbf,0x44,0x04,0x00,0x00,0x00};
    const unsigned char setAmountLayout[]={0x41,0x56,0x53,0x50,0x48,0x89,0xfb,0x8b,0x87,0xdc,0x00,0x00,0x00,0x39,0xc6};
    const unsigned char respawnLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xec,0x10,0x8b,0x87,0xd8,0x00,0x00,0x00,0x8b,0xaf,0xdc,0x00,0x00,0x00,0x2b,0xaf,0x70,0x01,0x00,0x00,0x39,0xc5};
    for(const auto& check:{std::make_pair(resourceUnavailableAt,std::make_pair(unavailableLayout,sizeof(unavailableLayout))),std::make_pair(resourceSetAmountAt,std::make_pair(setAmountLayout,sizeof(setAmountLayout))),std::make_pair(resourceRespawnAt,std::make_pair(respawnLayout,sizeof(respawnLayout)))}){
        auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||
           std::memcmp(binary.data()+at,check.second.first,check.second.second)){
            std::cerr<<"resource hook signature changed\n";return 10;
        }
        size_t found=0;for(size_t i=textFile;i+check.second.second<=textFile+textSize;++i)
            if(!std::memcmp(binary.data()+i,check.second.first,check.second.second))++found;
        if(found!=1){std::cerr<<"resource hook signature is not unique\n";return 10;}
    }
    const unsigned char playerTickLayout[]={0x55,0x41,0x57,0x41,0x56,0x53,0x48,0x83,0xec,0x28,0xf3,0x0f,0x11,0x44,0x24,0x24};
    auto playerTickFile=fileAt(playerTickAt);
    if(playerTickFile==~0ULL||playerTickFile+sizeof(playerTickLayout)>binary.size()||std::memcmp(binary.data()+playerTickFile,playerTickLayout,sizeof(playerTickLayout))){std::cerr<<"admin player tick signature changed\n";return 11;}
    size_t playerTickMatches=0;for(size_t i=textFile;i+sizeof(playerTickLayout)<=textFile+textSize;++i)if(!std::memcmp(binary.data()+i,playerTickLayout,sizeof(playerTickLayout)))++playerTickMatches;
    if(playerTickMatches!=1){std::cerr<<"admin player tick signature is not unique\n";return 11;}
    if(playerPingAt){auto at=fileAt(playerPingAt);bool compressedPingOffset=false;if(at!=~0ULL)for(size_t i=at;i+4<=binary.size()&&i<at+0x100;++i){std::uint32_t value=0;std::memcpy(&value,binary.data()+i,4);if(value==0x2c8){compressedPingOffset=true;break;}}if(!compressedPingOffset){std::cerr<<"player compressed-ping layout changed\n";return 11;}}
    else std::cerr<<"warning: player ping getter symbol unavailable; exact-build hash and runtime bounds remain required\n";
    const unsigned char tryTeleportLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x81,0xec,0x08,0x01,0x00,0x00,0x49,0x89,0xd6,0x49,0x89,0xf7,0x48,0x89,0xfb,0x48,0x8b,0x07,0xff,0x90,0x80,0x05,0x00,0x00};
    const unsigned char canTeleportLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x48,0x49,0x89,0xd7,0x49,0x89,0xf6,0x48,0x89,0xfb,0xf3,0x0f,0x6f,0x06,0x66,0x0f,0x38,0x17,0xc0};
    for(const auto& check:{std::make_pair(lodestoneTryTeleportAt,std::make_pair(tryTeleportLayout,sizeof(tryTeleportLayout))),std::make_pair(lodestoneCanTeleportAt,std::make_pair(canTeleportLayout,sizeof(canTeleportLayout)))}){
        auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"native lodestone teleport signature changed\n";return 11;}
        size_t found=0;for(size_t i=textFile;i+check.second.second<=textFile+textSize;++i)if(!std::memcmp(binary.data()+i,check.second.first,check.second.second))++found;
        if(found!=1){std::cerr<<"native lodestone teleport signature is not unique\n";return 11;}
    }
    {auto at=fileAt(actorTeleportAt);if(at==~0ULL||at+8>binary.size()){std::cerr<<"admin teleport function outside ELF\n";return 11;}bool any=false;for(size_t i=0;i<8;++i)any|=binary[at+i]!=0;if(!any){std::cerr<<"invalid admin teleport function prologue\n";return 11;}}
    // Player quest tracking patches exactly these complete instructions at
    // ProcessEvent+14. Keep the static analyzer and runtime hook on the same
    // signature so an unsupported build fails before the hook can arm.
    const unsigned char processEventQuestHookLayout[]={0x55,0x48,0x89,0xE5,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53};
    const auto processEventFile=fileAt(processEventAt);
    if(processEventFile==~0ULL||!CompatibilityChecks::ExactBytesAt(binary,processEventFile+14,processEventQuestHookLayout,sizeof(processEventQuestHookLayout))){std::cerr<<"quest ProcessEvent hook signature changed\n";return 11;}
    for(auto address:{delayedTeleportAt,delayedTeleportWrapperAt,teleportWithParamsAt,teleportSuccessAt}){auto at=fileAt(address);if(at==~0ULL||at+16>binary.size()){std::cerr<<"admin delayed teleport pipeline outside ELF\n";return 11;}bool any=false;for(size_t i=0;i<16;++i)any|=binary[at+i]!=0;if(!any){std::cerr<<"invalid admin delayed teleport pipeline function\n";return 11;}}
    const unsigned char bedRespawnLayout[]={0x48,0x85,0xff,0x0f,0x84};
    auto bedRespawnFile=fileAt(playerBedRespawnAt);if(bedRespawnFile==~0ULL||bedRespawnFile+sizeof(bedRespawnLayout)>binary.size()||std::memcmp(binary.data()+bedRespawnFile,bedRespawnLayout,sizeof(bedRespawnLayout))){std::cerr<<"home teleport bed-respawn ABI changed\n";return 11;}
    if(!(delayedTeleportAt<delayedTeleportWrapperAt&&delayedTeleportWrapperAt<teleportWithParamsAt)){std::cerr<<"admin delayed teleport call-family relationship changed\n";return 11;}
    // The runtime capture trampoline copies exactly these complete instructions.
    // Require the same unique boundary here and prove that the reflected wrapper's
    // first rel32 call still targets this implementation before approving a build.
    const unsigned char delayedLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x81,0xec,0x28,0x01,0x00,0x00};
    const unsigned char delayedWrapperLayout[]={0x53,0x48,0x83,0xec,0x40,0x0f,0x57,0xc0,0x0f,0x29,0x44,0x24,0x30};
    auto delayedFile=fileAt(delayedTeleportAt),delayedWrapperFile=fileAt(delayedTeleportWrapperAt);
    if(delayedFile==~0ULL||delayedFile+sizeof(delayedLayout)>binary.size()||std::memcmp(binary.data()+delayedFile,delayedLayout,sizeof(delayedLayout))){std::cerr<<"admin delayed teleport capture signature changed\n";return 11;}
    if(delayedWrapperFile==~0ULL||delayedWrapperFile+0x2b>binary.size()||std::memcmp(binary.data()+delayedWrapperFile,delayedWrapperLayout,sizeof(delayedWrapperLayout))||binary[delayedWrapperFile+0x26]!=0xe8){std::cerr<<"admin delayed teleport wrapper signature changed\n";return 11;}
    std::int32_t delayedRelative=0;std::memcpy(&delayedRelative,binary.data()+delayedWrapperFile+0x27,4);
    const std::uint64_t delayedCallTarget=(delayedWrapperFile-textFile+textOffset)+0x2b+delayedRelative;
    if(delayedCallTarget!=delayedTeleportAt){std::cerr<<"admin delayed teleport wrapper call relationship changed\n";return 11;}
    const unsigned char ownerLayout[]={0x48,0x8b,0x46,0x20,0x48,0x83,0xf8,0x01,0x48,0x83,0xd8,0xff,0x48,0x89,0x46,0x20,0x0f,0x10,0x87,0x58,0x01,0x00,0x00};
    const unsigned char privateLayout[]={0x48,0x8b,0x46,0x20,0x48,0x83,0xf8,0x01,0x48,0x83,0xd8,0xff,0x48,0x89,0x46,0x20,0x0f,0xb6,0x87,0x69,0x01,0x00,0x00};
    const unsigned char linkableLayout[]={0x48,0x8b,0x46,0x20,0x48,0x83,0xf8,0x01,0x48,0x83,0xd8,0xff,0x48,0x89,0x46,0x20,0x0f,0xb6,0x87,0xf8,0x00,0x00,0x00};
    const unsigned char itemsLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x50,0x4c,0x63,0xbf,0x70,0x01,0x00,0x00};
    const unsigned char itemDataLayout[]={0x53,0x48,0x89,0xd3,0x48,0x8b,0x46,0x20,0x48,0x83,0xf8,0x01,0x48,0x83,0xd8,0xff};
    for(const auto& check:{std::make_pair(storageOwnerAt,std::make_pair(ownerLayout,sizeof(ownerLayout))),std::make_pair(storagePrivateAt,std::make_pair(privateLayout,sizeof(privateLayout))),std::make_pair(storageLinkableAt,std::make_pair(linkableLayout,sizeof(linkableLayout))),std::make_pair(storageItemsAt,std::make_pair(itemsLayout,sizeof(itemsLayout))),std::make_pair(storageItemDataAt,std::make_pair(itemDataLayout,sizeof(itemDataLayout)))}){
        auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"storage layout signature changed\n";return 12;}
    }
    const unsigned char stackCountLayout[]={0x8b,0x43,0x58,0x39,0xe8,0x74,0x3d,0x89,0x43,0x5c,0x89,0x6b,0x58};
    auto stackFile=fileAt(storageSetStackSizeAt);bool stackLayout=false;
    if(stackFile!=~0ULL)for(size_t i=stackFile;i+sizeof(stackCountLayout)<=binary.size()&&i<stackFile+0x500;++i)if(!std::memcmp(binary.data()+i,stackCountLayout,sizeof(stackCountLayout))){stackLayout=true;break;}
    if(!stackLayout){std::cerr<<"storage item count layout changed\n";return 12;}
    {auto at=fileAt(buildingEndPlayAt);const unsigned char layout[]={0x41,0x56,0x53,0x50,0x89,0xf3,0x49,0x89,0xfe};bool found=false;if(at!=~0ULL&&at>=32)for(size_t i=at-32;i+sizeof(layout)<=at+16;++i)if(!std::memcmp(binary.data()+i,layout,sizeof(layout))){found=true;break;}if(!found){std::cerr<<"storage removal hook signature changed\n";return 12;}}
    const unsigned char storageAddLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xec,0x30};
    // These cover complete instructions copied by the native mutation
    // attribution trampolines. A game update must fail analysis rather than
    // allowing a partial-instruction hook to arm.
    const unsigned char storageMoveLayout[]={0x55,0x53,0x50,0x4c,0x89,0xc0,0x48,0x89,0xfb,0x4c,0x8b,0x17};
    const unsigned char storageRemoveLayout[]={0x55,0x41,0x57,0x41,0x56,0x53,0x48,0x83,0xec,0x28,0x80,0xbf,0x68,0x02,0x00,0x00,0x00};
    for(const auto& check:{std::make_pair(storageAddItemByDataAt,std::make_pair(storageAddLayout,sizeof(storageAddLayout))),std::make_pair(storageMoveItemAt,std::make_pair(storageMoveLayout,sizeof(storageMoveLayout))),std::make_pair(storageRemoveFromSlotAt,std::make_pair(storageRemoveLayout,sizeof(storageRemoveLayout)))}){auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"storage mutation signature changed\n";return 12;}}
    const unsigned char canAddItemLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x85,0xF6};
    const unsigned char addItemLayout[]={0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xEC,0x28,0x48,0x85,0xF6};
    const unsigned char copyItemLayout[]={0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xEC,0x28,0x48,0x89,0xFB};
    const unsigned char itemPowerLayout[]={0x50,0x48,0x8B,0x07,0xFF,0x90,0x70,0x03,0x00,0x00,0xF3,0x0F,0x2A,0xC0,0x58,0xC3};
    const unsigned char canMasterworkLayout[]={0x48,0x8B,0x87,0xB0,0x00,0x00,0x00,0x48,0x85,0xC0,0x74,0x14,0x8B,0x48,0x08,0xF7,0xC1,0x00,0x00,0x00,0x40,0x75,0x09,0x80,0xB8,0x81,0x02,0x00,0x00,0x02};
    const unsigned char applyMasterworkLayout[]={0x41,0x57,0x41,0x56,0x53,0x48,0x83,0xEC,0x20,0x48,0x8B,0x87,0xB0,0x00,0x00,0x00};
    const unsigned char onRepMasterworkLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xEC,0x48,0x48,0x89,0xFB,0x48,0x8B,0x87,0xB0,0x00,0x00,0x00};
    const char* itemInstanceLabels[]={"canAddItem","addItem","copyItem","itemPower","canMasterwork","applyMasterwork","onRepMasterwork"};
    std::size_t itemInstanceIndex=0;
    for(const auto&check:{std::make_pair(storageCanAddItemAt,std::make_pair(canAddItemLayout,sizeof(canAddItemLayout))),std::make_pair(storageAddItemAt,std::make_pair(addItemLayout,sizeof(addItemLayout))),std::make_pair(storageCopyItemAt,std::make_pair(copyItemLayout,sizeof(copyItemLayout))),std::make_pair(storageItemPowerAt,std::make_pair(itemPowerLayout,sizeof(itemPowerLayout))),std::make_pair(storageCanMasterworkAt,std::make_pair(canMasterworkLayout,sizeof(canMasterworkLayout))),std::make_pair(storageApplyMasterworkAt,std::make_pair(applyMasterworkLayout,sizeof(applyMasterworkLayout))),std::make_pair(storageOnRepMasterworkAt,std::make_pair(onRepMasterworkLayout,sizeof(onRepMasterworkLayout)))}){const auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"exact item copy or masterwork signature changed: "<<itemInstanceLabels[itemInstanceIndex]<<"\n";return 12;}++itemInstanceIndex;}
    const unsigned char stackVirtualLayout[]={0x55,0x41,0x56,0x53,0x89,0xf3,0x49,0x89,0xfe,0x48,0x8b,0x07,0xff,0x90,0xd8,0x02,0x00,0x00};auto stackVirtualFile=fileAt(storageStackCountAt);if(stackVirtualFile==~0ULL||stackVirtualFile+sizeof(stackVirtualLayout)>binary.size()||std::memcmp(binary.data()+stackVirtualFile,stackVirtualLayout,sizeof(stackVirtualLayout))){std::cerr<<"storage max stack virtual layout changed\n";return 12;}
    const unsigned char worldTickLayout[]={0x53,0x48,0x83,0xec,0x10,0x8b,0x47,0x08,0xa8,0x10,0x0f,0x85,0x92,0x00,0x00,0x00,0x48,0x8b,0x47,0x20,0x48,0x85,0xc0};
    auto worldTickFile=fileAt(worldTickAt);if(worldTickFile==~0ULL||worldTickFile+sizeof(worldTickLayout)>binary.size()||std::memcmp(binary.data()+worldTickFile,worldTickLayout,sizeof(worldTickLayout))){std::cerr<<"storage world tick signature changed\n";return 12;}
    size_t worldTickMatches=0;for(size_t i=textFile;i+sizeof(worldTickLayout)<=textFile+textSize;++i)if(!std::memcmp(binary.data()+i,worldTickLayout,sizeof(worldTickLayout)))++worldTickMatches;
    if(worldTickMatches!=1){std::cerr<<"storage world tick signature is not unique\n";return 12;}
    for(auto address:{storageCategoryAt,storageBasePowerAt,storageCategoryIconAt}){auto at=fileAt(address);if(at==~0ULL||at+16>binary.size()){std::cerr<<"storage catalog metadata function outside ELF\n";return 12;}bool any=false;for(size_t i=0;i<16;++i)any|=binary[at+i]!=0;if(!any){std::cerr<<"storage catalog metadata function invalid\n";return 12;}}
    const unsigned char addItemsLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54};
    const unsigned char buildingRequirementsLayout[]={0x41,0x57,0x41,0x56,0x41,0x54,0x53};
    for(const auto& check:{std::make_pair(storageAddItemsAt,std::make_pair(addItemsLayout,sizeof(addItemsLayout))),std::make_pair(buildingRequirementsAt,std::make_pair(buildingRequirementsLayout,sizeof(buildingRequirementsLayout)))}){auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"recipe batch signature changed\n";return 12;}}
    auto canBatchFile=fileAt(storageCanAddItemsAt);if(canBatchFile==~0ULL||canBatchFile+16>binary.size()){std::cerr<<"recipe batch capacity function outside ELF\n";return 12;}
    auto memoryFreeFile=fileAt(memoryFreeAt);if(memoryFreeFile==~0ULL||memoryFreeFile>=binary.size()){std::cerr<<"recipe result allocator function outside ELF\n";return 12;}
    for(auto address:{storageEmptySlotsAt,storageFilledSlotsAt}){auto at=fileAt(address);if(at==~0ULL||at+16>binary.size()){std::cerr<<"storage slot count function outside ELF\n";return 12;}bool any=false;for(size_t i=0;i<16;++i)any|=binary[at+i]!=0;if(!any){std::cerr<<"storage slot count function invalid\n";return 12;}}
    for(auto address:{storageMoveItemInternalAt,renameableGetCustomNameAt,renameableGetSetterIdAt,renameableSetCustomNameAt,fTextFromStringAt,uniqueNetIdDestructorAt,fTextDestructorAt}){auto at=fileAt(address);if(at==~0ULL||at+16>binary.size()){std::cerr<<"storage organization function outside ELF\n";return 12;}bool any=false;for(size_t i=0;i<16;++i)any|=binary[at+i]!=0;if(!any){std::cerr<<"storage organization function invalid\n";return 12;}}
    const unsigned char ownershipSetterLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x58};
    const unsigned char ownershipGuidField[]={0x48,0x8d,0x9f,0x58,0x01,0x00,0x00};
    const unsigned char ownershipChangeGate[]={0x41,0x80,0xbf,0x68,0x01,0x00,0x00,0x00};
    const auto ownershipSetterFile=fileAt(storageSetOwningCharacterGuidAt);bool ownershipGuidFieldFound=false,ownershipChangeGateFound=false;
    if(ownershipSetterFile!=~0ULL&&ownershipSetterFile+0x100<=binary.size())for(size_t i=0;i<0x100;++i){if(i+sizeof(ownershipGuidField)<=0x100&&!std::memcmp(binary.data()+ownershipSetterFile+i,ownershipGuidField,sizeof(ownershipGuidField)))ownershipGuidFieldFound=true;if(i+sizeof(ownershipChangeGate)<=0x100&&!std::memcmp(binary.data()+ownershipSetterFile+i,ownershipChangeGate,sizeof(ownershipChangeGate)))ownershipChangeGateFound=true;}
    if(ownershipSetterFile==~0ULL||ownershipSetterFile+sizeof(ownershipSetterLayout)>binary.size()||std::memcmp(binary.data()+ownershipSetterFile,ownershipSetterLayout,sizeof(ownershipSetterLayout))||!ownershipGuidFieldFound||!ownershipChangeGateFound){std::cerr<<"storage ownership setter ABI, owner GUID field, or ownership-change gate changed\n";return 12;}
    for(auto address:{graveGetInventoryAt,graveGetOwnerAt,graveCanAccessAt,graveRemoveAt,graveMoveAllAt,graveRegistryAt,graveRegisterAt,graveUnregisterAt}){auto at=fileAt(address);if(at==~0ULL||at+16>binary.size()){std::cerr<<"gravestone function outside ELF\n";return 12;}bool any=false;for(size_t i=0;i<16;++i)any|=binary[at+i]!=0;if(!any){std::cerr<<"gravestone function invalid\n";return 12;}}
    for(auto address:{graveRestoreFromLevelAt,graveRegisterStreamingAt,graveUnregisterStreamingAt,graveStreamingCompleteAt,graveProviderSourcesAt,gravePlayerSourcesAt,graveStreamingSourceCopyAt,graveStreamingSourceDestroyAt}){auto at=fileAt(address);if(at==~0ULL||at+16>binary.size()){std::cerr<<"gravestone restore or streaming function outside ELF\n";return 12;}bool any=false;for(size_t i=0;i<16;++i)any|=binary[at+i]!=0;if(!any){std::cerr<<"gravestone restore or streaming function invalid\n";return 12;}}
    const unsigned char graveInventoryLayout[]={0x53,0x48,0x83,0xec,0x10,0x48,0x89,0xfb};
    const unsigned char graveOwnerLayout[]={0x48,0x8d,0x87,0x10,0x04,0x00,0x00,0xc3};
    const unsigned char graveRespawnLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x81,0xec,0x28,0x02,0x00,0x00};
    const unsigned char graveRegisterLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x18};
    const unsigned char graveUnregisterLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x28};
    for(const auto&check:{std::make_pair(graveGetInventoryAt,std::make_pair(graveInventoryLayout,sizeof(graveInventoryLayout))),std::make_pair(graveGetOwnerAt,std::make_pair(graveOwnerLayout,sizeof(graveOwnerLayout))),std::make_pair(graveRespawnActorAt,std::make_pair(graveRespawnLayout,sizeof(graveRespawnLayout)))}){auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"gravestone ABI or SPUD respawn signature changed\n";return 12;}}
    auto graveRegisterFile=fileAt(graveRegisterAt);if(graveRegisterFile==~0ULL||graveRegisterFile+sizeof(graveRegisterLayout)>binary.size()||std::memcmp(binary.data()+graveRegisterFile,graveRegisterLayout,sizeof(graveRegisterLayout))){std::cerr<<"authoritative gravestone register signature changed\n";return 12;}
    auto graveUnregisterFile=fileAt(graveUnregisterAt);if(graveUnregisterFile==~0ULL||graveUnregisterFile+sizeof(graveUnregisterLayout)>binary.size()||std::memcmp(binary.data()+graveUnregisterFile,graveUnregisterLayout,sizeof(graveUnregisterLayout))){std::cerr<<"authoritative gravestone unregister signature changed\n";return 12;}
    const unsigned char graveRegistryLayout[]={0x55,0x41,0x56,0x53,0x48,0x83,0xec,0x10,0x48,0x89,0xf8,0x80,0xbe,0x40,0x03,0x00,0x00,0x00};
    auto graveRegistryFile=fileAt(graveRegistryAt);if(graveRegistryFile==~0ULL||graveRegistryFile+0x60>binary.size()||std::memcmp(binary.data()+graveRegistryFile,graveRegistryLayout,sizeof(graveRegistryLayout))){std::cerr<<"gravestone registry getter ABI changed\n";return 12;}
    bool graveRegistryOffset=false,graveRecordSize=false;for(size_t i=graveRegistryFile;i<graveRegistryFile+0x60;++i){if(i+7<=binary.size()&&binary[i]==0x48&&binary[i+1]==0x8b&&binary[i+2]==0x9e&&binary[i+3]==0xe0&&binary[i+4]==0x02&&binary[i+5]==0x00&&binary[i+6]==0x00)graveRegistryOffset=true;if(i+5<=binary.size()&&binary[i]==0xbf&&binary[i+1]==0x68&&binary[i+2]==0x00&&binary[i+3]==0x00&&binary[i+4]==0x00)graveRecordSize=true;}if(!graveRegistryOffset||!graveRecordSize){std::cerr<<"gravestone registry offset or record size changed\n";return 12;}
    const unsigned char getCustomNameLayout[]={0x41,0x56,0x53,0x48,0x83,0xec,0x28};
    const unsigned char getSetterIdLayout[]={0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x81,0xec,0xa0,0x00,0x00,0x00};
    const unsigned char setCustomNameLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x78};
    for(const auto&check:{std::make_pair(renameableGetCustomNameAt,std::make_pair(getCustomNameLayout,sizeof(getCustomNameLayout))),std::make_pair(renameableGetSetterIdAt,std::make_pair(getSetterIdLayout,sizeof(getSetterIdLayout))),std::make_pair(renameableSetCustomNameAt,std::make_pair(setCustomNameLayout,sizeof(setCustomNameLayout)))}){auto at=fileAt(check.first);if(at==~0ULL||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"storage rename ABI signature changed\n";return 12;}}
    const unsigned char fTextUtf16Layout[]={0x55,0x41,0x57,0x41,0x56,0x53,0x48,0x83,0xec,0x18,0x48,0x89,0xfb,0x44,0x8b,0x76,0x08};
    auto fTextUtf16File=fileAt(fTextFromStringAt);if(fTextUtf16File==~0ULL||fTextUtf16File+sizeof(fTextUtf16Layout)>binary.size()||std::memcmp(binary.data()+fTextUtf16File,fTextUtf16Layout,sizeof(fTextUtf16Layout))){std::cerr<<"storage rename UTF-16 FText ABI signature changed\n";return 12;}
    const unsigned char serverSetLayout[]={0x48,0x85,0xf6,0x0f,0x84,0x83,0x01,0x00,0x00,0x8b,0x46,0x08,0xa9,0x00,0x00,0x00,0x40,0x0f,0x85,0x75,0x01,0x00,0x00,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x40};
    auto serverSetFile=fileAt(serverSetObjectCustomNameAt);if(serverSetFile==~0ULL||serverSetFile+0x190>binary.size()||std::memcmp(binary.data()+serverSetFile,serverSetLayout,sizeof(serverSetLayout))){std::cerr<<"storage rename server path changed (server=0x"<<std::hex<<serverSetObjectCustomNameAt<<", interface=0x"<<renameableSetCustomNameAt<<", static-class=0x"<<renameableStaticClassAt<<", implements=0x"<<doesImplementInterfaceAt<<")\n";return 12;}
    bool serverLoadsInterface=false,serverChecksInterface=false,serverCallsRename=false,serverArgumentOrder=false;for(size_t i=serverSetFile;i+5<serverSetFile+0x190;++i)if(binary[i]==0xe8){std::int32_t displacement=0;std::memcpy(&displacement,binary.data()+i+1,4);const std::uint64_t target=(i-textFile+textOffset)+5+displacement;if(target==renameableStaticClassAt)serverLoadsInterface=true;if(target==doesImplementInterfaceAt)serverChecksInterface=true;if(target==renameableSetCustomNameAt){serverCallsRename=true;const unsigned char order[]={0x48,0x8d,0x54,0x24,0x08,0x4c,0x89,0xf7,0x48,0x89,0xde};serverArgumentOrder=i>=serverSetFile+sizeof(order)&&!std::memcmp(binary.data()+i-sizeof(order),order,sizeof(order));}}
    if(!serverLoadsInterface||!serverChecksInterface||!serverCallsRename||!serverArgumentOrder){std::cerr<<"storage rename server interface gate, caller, or argument order changed\n";return 12;}
    // Layout evidence used by the runtime catalog: consumed FItemDataContainer array at
    // URecipeData +0x60/+0x68, output array at +0x90/+0x98, and raw building
    // requirements at UBuildingPieceData +0x100/+0x108. Require all three immediate
    // pairs to remain referenced by the exact build before enabling Recipe mode.
    auto hasImmediatePair=[&](std::uint32_t a,std::uint32_t b){unsigned hitsA=0,hitsB=0;for(size_t i=textFile;i+4<=textFile+textSize;++i){std::uint32_t v=0;std::memcpy(&v,binary.data()+i,4);hitsA+=v==a;hitsB+=v==b;}return hitsA&&hitsB;};
    if(!hasImmediatePair(0x60,0x68)||!hasImmediatePair(0x90,0x98)||!hasImmediatePair(0x100,0x108)){std::cerr<<"recipe object layout evidence changed\n";return 12;}
    const bool storageProductionReviewed=DomEngine::StorageCompatibilityPolicy::IsProductionReviewed(hash);
    if(requireStorageProduction&&!storageProductionReviewed){std::cerr<<"storage mutation production promotion is pending for this executable\n";return 13;}
    const bool currentBuildingAbi=hash==DomEngine::StorageCompatibilityPolicy::CandidateSha||hash==DomEngine::StorageCompatibilityPolicy::NewCandidateSha||hash==DomEngine::StorageCompatibilityPolicy::UpdatedCandidateSha;
    if(hash==DomEngine::StorageCompatibilityPolicy::CurrentReviewedSha||hash==DomEngine::StorageCompatibilityPolicy::LatestReviewedSha||currentBuildingAbi){
        const unsigned char nativeCompleteBuildingTarget[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x58,0x48,0x89,0xf3},nativePartialBuildingTarget[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x18,0x48,0x89,0xcb};auto validThunk=[&](std::uint64_t at,const unsigned char*targetPrefix,std::size_t targetPrefixSize){if(at==UINT64_MAX||at+12>binary.size()||binary[at]!=0xe9||!std::all_of(binary.begin()+at+5,binary.begin()+at+12,[](unsigned char value){return value==0xcc;}))return false;std::int32_t displacement=0;std::memcpy(&displacement,binary.data()+at+1,sizeof(displacement));const auto target=std::int64_t(at)+5+displacement;return target>=0&&std::uint64_t(target)+targetPrefixSize<=binary.size()&&!std::memcmp(binary.data()+target,targetPrefix,targetPrefixSize);};
        if(!validThunk(fileAt(storageCompleteBuildingRpcAt),nativeCompleteBuildingTarget,sizeof(nativeCompleteBuildingTarget))||!validThunk(fileAt(storagePartialBuildingRpcAt),nativePartialBuildingTarget,sizeof(nativePartialBuildingTarget))){std::cerr<<"linked-building native consumption thunk or target changed\n";return 12;}
        const unsigned char validateMaterialsTarget[]={0x55,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xec,0x10,0x48,0x89,0xcb,0x89,0xd5,0x49,0x89,0xf6};
        const unsigned char validateDonationTarget[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x50,0x45,0x89,0xc7,0x48,0x89,0xcb};
        const unsigned char addCompletionTarget[]={0x55,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x49,0x89,0xcf,0x89,0xd5,0x48,0x89,0xf3,0x49,0x89,0xfe};
        const auto materialsAt=fileAt(validateBuildingMaterialsAt),donationAt=fileAt(validateBuildingDonationAt),completionAt=fileAt(addBuildingCompletionAt);
        if(materialsAt==UINT64_MAX||materialsAt+sizeof(validateMaterialsTarget)>binary.size()||std::memcmp(binary.data()+materialsAt,validateMaterialsTarget,sizeof(validateMaterialsTarget))||donationAt==UINT64_MAX||donationAt+sizeof(validateDonationTarget)>binary.size()||std::memcmp(binary.data()+donationAt,validateDonationTarget,sizeof(validateDonationTarget))||completionAt==UINT64_MAX||completionAt+sizeof(addCompletionTarget)>binary.size()||std::memcmp(binary.data()+completionAt,addCompletionTarget,sizeof(addCompletionTarget))){std::cerr<<"building material validation or completion ABI changed\n";return 12;}
        const auto spawnAt=fileAt(spawnBuildingAt),ignoreAt=fileAt(shouldIgnoreBuildingMaterialsAt);const auto spawnScanSize=currentBuildingAbi?std::size_t(0x2000):std::size_t(0xd00);const unsigned char ignorePrefix[]={0x50,0x48,0x8b,0x05},ignoreSuffix[]={0x48,0x89,0x04,0x24};
        if(spawnAt==UINT64_MAX||ignoreAt==UINT64_MAX||spawnAt+spawnScanSize>binary.size()||ignoreAt+12>binary.size()||std::memcmp(binary.data()+ignoreAt,ignorePrefix,sizeof(ignorePrefix))||std::memcmp(binary.data()+ignoreAt+8,ignoreSuffix,sizeof(ignoreSuffix))){std::cerr<<"building spawn ignore-material ABI changed\n";return 12;}
        bool spawnCallsIgnore=false,spawnSetsCompletion=false,spawnCallsOnPlaced=false;std::size_t setCompletionCall=0,onPlacedCall=0;for(std::size_t i=spawnAt;i+5<spawnAt+spawnScanSize;++i)if(binary[i]==0xe8){std::int32_t displacement=0;std::memcpy(&displacement,binary.data()+i+1,sizeof(displacement));const std::uint64_t target=(i-textFile+textOffset)+5+displacement;if(target==shouldIgnoreBuildingMaterialsAt&&binary[i+5]==0x84&&binary[i+6]==0xc0)spawnCallsIgnore=true;if(target==setBuildingCompletionAt&&!spawnSetsCompletion){spawnSetsCompletion=true;setCompletionCall=i;}if(target==onBuildingPlacedAt&&!spawnCallsOnPlaced){spawnCallsOnPlaced=true;onPlacedCall=i;}}
        // Build 27119874 removed the inventories argument and the direct
        // ShouldIgnoreMaterialCosts call from Server_SpawnBuilding. Its
        // reviewed path is gated by the validation, placement-completion,
        // consumption, and replicated difficulty contracts below instead.
        if(!spawnCallsIgnore&&!currentBuildingAbi){std::cerr<<"building spawn no longer calls the authoritative ignore-material query (spawn=0x"<<std::hex<<spawnBuildingAt<<", ignore=0x"<<shouldIgnoreBuildingMaterialsAt<<")\n";return 12;}
        if(currentBuildingAbi){
            const unsigned char onPlacedLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x81,0xec,0x78,0x01,0x00,0x00};
            const unsigned char forceCompletionLayout[]={0x41,0x57,0x41,0x56,0x53,0x48,0x89,0xf3,0x49,0x89,0xfe,0x48,0x8b,0x07};
            const auto onPlacedFile=fileAt(onBuildingPlacedAt),forceCompletionFile=fileAt(forceBuildingCompletionAt);
            if(onPlacedFile==UINT64_MAX||onPlacedFile+sizeof(onPlacedLayout)>binary.size()||std::memcmp(binary.data()+onPlacedFile,onPlacedLayout,sizeof(onPlacedLayout))||forceCompletionFile==UINT64_MAX||forceCompletionFile+sizeof(forceCompletionLayout)>binary.size()||std::memcmp(binary.data()+forceCompletionFile,forceCompletionLayout,sizeof(forceCompletionLayout))){std::cerr<<"current building placement completion ABI changed\n";return 12;}
            if(!spawnSetsCompletion||!spawnCallsOnPlaced||setCompletionCall>=onPlacedCall){std::cerr<<"current building spawn no longer sets completion before the authoritative placed callback\n";return 12;}
        }
        const unsigned char reallocLayout[]={0x55,0x41,0x56,0x53};const unsigned char difficultyOnRepLayout[]={0xc6,0x87,0xd8,0x00,0x00,0x00,0x01,0xe9};const unsigned char difficultyUpdateLayout[]={0x55,0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x53,0x48,0x83,0xec,0x58};
        for(const auto&check:{std::make_pair(memoryReallocAt,std::make_pair(reallocLayout,sizeof(reallocLayout))),std::make_pair(survivalDifficultyOnRepAt,std::make_pair(difficultyOnRepLayout,sizeof(difficultyOnRepLayout))),std::make_pair(survivalDifficultyUpdateAt,std::make_pair(difficultyUpdateLayout,sizeof(difficultyUpdateLayout)))}){const auto at=fileAt(check.first);if(at==UINT64_MAX||at+check.second.second>binary.size()||std::memcmp(binary.data()+at,check.second.first,check.second.second)){std::cerr<<"owner-only survival difficulty replication ABI changed\n";return 12;}}
    }
    if(!storageProductionReviewed)std::cerr<<"warning: storage mutation remains candidate-only for this executable\n";
    if(dumpNativeOffsets){
        std::cerr<<"additional native offsets: setStack=0x"<<std::hex<<storageSetStackSizeAt
                 <<" setIsLinkable=0x"<<storageSetLinkableNativeAt
                 <<" pagedValid=0x"<<playerPagedSlotValidAt<<" pagedOffset=0x"<<playerPagedSlotOffsetAt
                 <<" pagedCount=0x"<<playerPagedSlotCountAt<<" loadoutValid=0x"<<playerLoadoutSlotValidAt
                 <<" loadoutAdd=0x"<<playerLoadoutAddItemToSlotAt<<" loadoutRemove=0x"<<playerLoadoutRemoveItemAt<<"\n";
        auto field=[&](const char*name,std::uint64_t value,bool&first){if(!first)std::cout<<',';first=false;std::cout<<'\"'<<name<<"\":\"0x"<<std::hex<<value<<"\"";if(std::strcmp(name,"fTextDestructor")==0)std::cout<<",\"storageCanAddItem\":\"0x"<<storageCanAddItemAt<<"\",\"storageAddItem\":\"0x"<<storageAddItemAt<<"\",\"storageCopyItem\":\"0x"<<storageCopyItemAt<<"\",\"storageItemPower\":\"0x"<<storageItemPowerAt<<"\",\"storageCanMasterwork\":\"0x"<<storageCanMasterworkAt<<"\",\"storageApplyMasterwork\":\"0x"<<storageApplyMasterworkAt<<"\",\"storageOnRepMasterwork\":\"0x"<<storageOnRepMasterworkAt<<'\"';};
        bool first=true;std::cout<<'{';field("storageAddItemByData",storageAddItemByDataAt,first);field("storageCanAddItemByData",storageCanAddItemByDataAt,first);field("storageMoveItem",storageMoveItemAt,first);field("storageRemoveFromSlot",storageRemoveFromSlotAt,first);field("storageSetOwningCharacterGuid",storageSetOwningCharacterGuidAt,first);field("storageCanAddItems",storageCanAddItemsAt,first);field("storageAddItems",storageAddItemsAt,first);field("buildingRequirements",buildingRequirementsAt,first);field("memoryFree",memoryFreeAt,first);field("memoryRealloc",memoryReallocAt,first);field("worldTick",worldTickAt,first);field("buildingEndPlay",buildingEndPlayAt,first);field("renameableGetCustomName",renameableGetCustomNameAt,first);field("renameableGetSetterId",renameableGetSetterIdAt,first);field("renameableSetCustomName",renameableSetCustomNameAt,first);field("renameableStaticClass",renameableStaticClassAt,first);field("doesImplementInterface",doesImplementInterfaceAt,first);field("serverSetObjectCustomName",serverSetObjectCustomNameAt,first);field("fTextFromString",fTextFromStringAt,first);field("uniqueNetIdDestructor",uniqueNetIdDestructorAt,first);field("fTextDestructor",fTextDestructorAt,first);field("resourceUnavailable",resourceUnavailableAt,first);field("resourceSetAmount",resourceSetAmountAt,first);field("resourceRespawn",resourceRespawnAt,first);field("resourceInterval",resourceIntervalAt,first);field("gameTime",gameTimeAt,first);field("timeProvider",timeProviderAt,first);field("foliageDepictable",foliageDepictableAt,first);field("activitySkillReset",adminNativeSkillResetAt,first);field("activitySkillXp",adminNativeSkillXpAt,first);field("activityRegionQuery",activityRegionBitmapQueryAt,first);field("delayedTeleport",delayedTeleportAt,first);field("delayedTeleportWrapper",delayedTeleportWrapperAt,first);field("validateBuildingMaterials",validateBuildingMaterialsAt,first);field("validateBuildingDonation",validateBuildingDonationAt,first);field("addBuildingCompletion",addBuildingCompletionAt,first);field("setBuildingCompletion",setBuildingCompletionAt,first);field("forceBuildingCompletion",forceBuildingCompletionAt,first);field("onBuildingPlaced",onBuildingPlacedAt,first);field("spawnBuilding",spawnBuildingAt,first);field("completeBuildingRpc",storageCompleteBuildingRpcAt,first);field("partialBuildingRpc",storagePartialBuildingRpcAt,first);field("graveGetInventory",graveGetInventoryAt,first);field("graveGetOwner",graveGetOwnerAt,first);field("graveCanAccess",graveCanAccessAt,first);field("graveRemove",graveRemoveAt,first);field("graveMoveAll",graveMoveAllAt,first);field("graveRegistry",graveRegistryAt,first);field("graveRegister",graveRegisterAt,first);field("graveUnregister",graveUnregisterAt,first);field("graveRespawnActor",graveRespawnActorAt,first);field("graveRestoreFromLevel",graveRestoreFromLevelAt,first);field("graveRegisterStreaming",graveRegisterStreamingAt,first);field("graveUnregisterStreaming",graveUnregisterStreamingAt,first);field("graveStreamingComplete",graveStreamingCompleteAt,first);field("graveProviderSources",graveProviderSourcesAt,first);field("gravePlayerSources",gravePlayerSourcesAt,first);field("graveStreamingSourceCopy",graveStreamingSourceCopyAt,first);field("graveStreamingSourceDestroy",graveStreamingSourceDestroyAt,first);std::cout<<"}\n";return 0;
    }
    const bool knownMap=hash=="d26de80fd01f4b73b726aed855a20377996b7c140ff33f1ec40150c0dd73b259"||
                        hash=="d12145525d88f3828ebeac0aec3865f5b16ba4771861efe65108754a89bbb090"||
                        hash=="445f8b65047d208adb04a3cb03bc7706f069306d814172ae29caec16c15bec7e"||
                        hash=="ef39023c04e1bde785907e13b9b64d72600455f1633bbfe231f639d31d98cfac"||
                        hash=="49512c0ee933c3ee4dda5fb5c2f0a25e66d7f26e34795c45b91b5c1d12b61b0c"||
                        hash=="b5017cf67bc6127dbec443e00fed1f818e82afd5d6d17f912d959a1dd87d5687"||
                        hash=="45cd13cf24658153f4c53777816ffa38ac893a471ebdf5d9c9768f7e4e74c966"||
                        hash=="a350b998ea38955345619b7adde31aa9e29db629e9e9aa32287013957eb41901"||
                        hash=="1b779665120e8d0df8c5d481969cdb2d1a4df52441cd5569ad2309ec62da1d26"||
                        hash=="248e13b8f37f052e3591a726c78ee6bc79c2a6df5d22825c11782cd9c950ae11"||
                        hash=="c99c61b1d85938e928863f5f3bfc4946d92b8474f20e9eda45afc0f20c6f5679"||
                        hash=="30fd75dbf849802d629a90dbba6340c19665ebfc0a845784fafa7f83e84f4ddf"||
                        hash=="cb738bf78b3cc184c255882868f978c58e849d0a47b89e29634948315870b064";
    std::cout<<hash<<'\t'<<"0x"<<std::hex<<killedAt<<'\t'<<"0x"<<textOffset<<'\t'<<"0x"<<textSize<<'\t'<<"0x"<<displayAt<<'\t'<<"0x"<<mapRegionAt<<'\t'<<"0x"<<regionNameOffset<<'\t'<<"0x"<<dungeonAt<<'\t'<<"0x"<<dungeonNameOffset<<'\t'<<"0x"<<dungeonEntranceOffset
             <<std::dec<<'\t'<<(knownMap?-11075:0)<<'\t'<<(knownMap?-117685:0)<<'\t'<<(knownMap?420000:0)<<'\t'<<(knownMap?"world-map-1.0.0.2":"-")
             <<'\t'<<"0x"<<std::hex<<registryInstanceAt<<'\t'<<"0x"<<registryLodestonesAt<<'\t'<<"0x"<<lodestoneLocationAt
             <<'\t'<<"0x"<<labelTextGetterAt<<'\t'<<"0x"<<labelRotationGetterAt<<'\t'<<"0x"<<labelFontGetterAt
             <<'\t'<<"0x"<<teleportTargetNamesAt<<'\t'<<"0x"<<teleportTargetTransformAt
             <<'\t'<<"0x"<<playerTickAt<<'\t'<<"0x"<<actorTeleportAt<<'\t'<<"0x"<<processEventAt
             <<'\t'<<"0x"<<lodestoneTryTeleportAt<<'\t'<<"0x"<<lodestoneCanTeleportAt
             <<'\t'<<"0x"<<storageOwnerAt<<'\t'<<"0x"<<storagePrivateAt<<'\t'<<"0x"<<storageLinkableAt<<'\t'<<"0x"<<storageItemsAt<<'\t'<<"0x"<<storageItemDataAt<<'\t'<<"0x"<<storageSetStackSizeAt
             <<'\t'<<"0x158\t0x169\t0xF8\t0x168\t0x170\t0xB0\t0x58\t0x68"
             <<'\t'<<"0x"<<storageAddItemByDataAt<<'\t'<<"0x"<<storageCanAddItemByDataAt<<'\t'<<"0x"<<storageMoveItemAt<<'\t'<<"0x"<<storageRemoveFromSlotAt<<'\t'<<"0x"<<storageStackCountAt
             <<'\t'<<"0x"<<storageMoveItemInternalAt<<'\t'<<"0x"<<renameableGetCustomNameAt<<'\t'<<"0x"<<fTextDestructorAt
             <<'\t'<<"0x"<<storageCanAddItemAt<<'\t'<<"0x"<<storageAddItemAt<<'\t'<<"0x"<<storageCopyItemAt<<'\t'<<"0x"<<storageItemPowerAt<<'\t'<<"0x"<<storageCanMasterworkAt<<'\t'<<"0x"<<storageApplyMasterworkAt<<'\t'<<"0x"<<storageOnRepMasterworkAt<<"\n";
}
