#!/usr/bin/env python3
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
server_sha = "c99c61b1d85938e928863f5f3bfc4946d92b8474f20e9eda45afc0f20c6f5679"
rows = [line.split("\t") for line in (root / "deploy/compatibility.tsv").read_text().splitlines()
        if line and not line.startswith("#")]
candidate = [row for row in rows if row[0] == server_sha]
assert len(candidate) == 1 and len(candidate[0]) == 56
assert candidate[0][10:14] == ["-11075", "-117685", "420000", "world-map-1.0.0.2"]
assert candidate[0][49:56] == ["0xa776d80", "0xa780f30", "0xa79ad40", "0xa79a9b0",
                                      "0xa79c580", "0xa79c320", "0xa79c910"]

header = (root / "src/engine/dom_engine.h").read_text()
for token in ("GObjects_27119874 = 0x0DE15590", "GNames_27119874   = 0x0DD5A078",
              "GWorld_27119874   = 0x0DF34678", "std::uint64_t regionBitmap"):
    assert token in header

players = (root / "src/engine/players.cpp").read_text()
assert server_sha in players and "0x1538" in players and "0x1528" in players
for token in ("ResolveCharacterNameLayout", "DisplayNameComponent",
              "engine->IsObjectLive(value)", "discoveryDisplayNameCompatibility"):
    assert token in players
kills = (root / "src/engine/kills.cpp").read_text()
uobject = (root / "src/engine/uobject.cpp").read_text()
for token in ("return ReadFTextDisplay(text);",
              "Mem::SafeCopy(text,textCopy.data(),textCopy.size())",
              "std::memcpy(&textData,textCopy.data(),sizeof(textData))",
              "Mem::InImage(reinterpret_cast<void*>(textDataVtable))",
              "Mem::SafeCopy(entry,bounds,sizeof(bounds))",
              "Mem::SafeRead(address,entrance)"):
    assert token in kills
for path in ("uobject.cpp", "player_quests.cpp", "admin_storage.cpp", "admin_gravestone.cpp"):
    source = (root / "src/engine" / path).read_text()
    assert "ReadFTextDisplay(" in source
    assert "GetDisplayStringFn" not in source and "using DisplayFn" not in source
assert "Mem::SafeRead(address, value)" in uobject
assert "Mem::SafeCopy(reinterpret_cast<uintptr_t>(value.Data), copy.data(), bytes)" in uobject
activity = (root / "src/engine/player_activity_discovery.cpp").read_text()
admin_activity = (root / "src/engine/admin_activity_test.cpp").read_text()
for source in (activity, admin_activity):
    assert server_sha in source and "0x0A634680" in source
    assert "expandedRegionQuerySignature" in source
for offset in ("0x0A88BB40", "0x0A88C7F0"):
    assert offset in admin_activity

policy = (root / "src/engine/storage_compatibility_policy.h").read_text()
assert server_sha in policy and "PreviousCandidateSha" in policy
assert "return hash == CandidateSha ||" in policy
storage = (root / "src/engine/admin_storage.cpp").read_text()
for offset in ("0x0A7762F0", "0x0A776E80", "0x0A7789C0", "0x0A77A490",
               "0x0A4D2C30", "0x0A4C3780", "0x0A4B01E0", "0x0A795A90",
               "0x0A4B07E0", "0x0A4B0490", "0x0A795A80", "0x0A6A5490",
               "0x07B66FF0", "0x04B71A80"):
    assert offset in storage
assert "ServerSetObjectCustomNameV2Fn" in storage

resources = (root / "src/engine/resources.cpp").read_text()
for offset in ("0x0A8BA190", "0x0A8C2E20", "0x0AC424F0", "0x0AC69120",
               "0x0AC20DF0", "0x0AC41960", "0x0AC42FC0"):
    assert offset in resources
graves = (root / "src/engine/admin_gravestone.cpp").read_text()
assert server_sha in graves and "0x0A76FA90" in graves and "0x09EC5170" in graves
teleport = (root / "src/engine/admin_teleport.cpp").read_text()
assert "{0xA898B10,0xA689270,0xA689CB0,17" in teleport

analyzer = (root / "tools/compat_analyzer.cpp").read_text()
for token in (server_sha, "unsigned long long", "0x48,0x0f,0xa3,0xf0", "storage rename server path changed",
              "building spawn no longer calls the authoritative ignore-material query",
              "current building spawn no longer sets completion before the authoritative placed callback"):
    assert token in analyzer

capabilities = {entry["id"]: entry for entry in
                json.loads((root / "deploy/compatibility-capabilities.json").read_text())["capabilities"]}
for capability in ("activity-skill-level", "activity-death", "activity-recipe-unlocked",
                   "activity-quest-started", "activity-quest-progressed", "activity-quest-completed",
                   "region-discovery", "activity-material-discovered", "activity-perk-unlocked",
                   "activity-spell-unlocked", "admin-player-free-building"):
    assert capability in capabilities

history = json.loads((root / "asset-tools/extraction-recipe-history.json").read_text())["recipes"]
recipe = next(entry["recipe"] for entry in history if entry["recipe"]["schemaVersion"] == 25)
assert recipe["schemaVersion"] == 25
profile = recipe["catalogProfile"]
assert profile["version"] == "client-27123512-reviewed-16"
assert profile["clientBuild"] == "27123512"
assert profile["exportCounts"] == {"jsonFiles": 20814, "worldPartitionCells": 2610}
assert profile["catalogCounts"] == {
    "buildings/catalog.json:pieces": 1142,
    "material-first-pickup-catalog.tsv:entries": 460,
    "npc-catalog.json:nodes": 3042,
    "npc-catalog.json:types": 175,
    "player-activity-unlock-catalog.tsv:entries": 234,
    "quest-catalog.json:objectives": 246,
    "quest-catalog.json:quests": 47,
    "quest-step-locations.json:markers": 754,
    "quest-step-locations.json:quests": 47,
    "quest-step-locations.json:steps": 262,
    "recipe-unlocks.json:entries": 1963,
    "resource-catalog.json:nodes": 33115,
    "resource-catalog.json:types": 26,
}
recipe22 = next(entry for entry in history if entry["recipe"]["schemaVersion"] == 22)
assert recipe22["sha256"] == "f73f60d29bd033fb05b9ac9a3e2f45b9c32edbbb9a5c1c95fa0874f8dc867f43"
assert recipe22["recipe"]["catalogProfile"]["version"] == "client-27123512-reviewed-13"
recipe24 = next(entry for entry in history if entry["recipe"]["schemaVersion"] == 24)
assert recipe24["sha256"] == "ecb254cb599b88691de4478e45d83800a73ec09cb6a4d8f89f66cb107adb917b"
assert recipe24["recipe"]["catalogProfile"]["version"] == "client-27123512-reviewed-15"
recipe25 = next(entry for entry in history if entry["recipe"]["schemaVersion"] == 25)
assert recipe25["recipe"]["catalogProfile"]["version"] == "client-27123512-reviewed-16"

material_catalog = (root / "config/material-first-pickup-catalog.tsv").read_text().splitlines()
assert "schema=1" in material_catalog[0] and "count=460" in material_catalog[0]
material_rows = [line.split("\t") for line in material_catalog[1:] if line]
assert len(material_rows) == 460
assert any(row[0] == "ITEM_Resources_Bones_Big" and row[1] == "Big Bones" for row in material_rows)

unlock_catalog = (root / "config/player-activity-unlock-catalog.tsv").read_text().splitlines()
assert "schema=2" in unlock_catalog[0] and "count=234" in unlock_catalog[0]
unlock_rows = [line.split("\t") for line in unlock_catalog[1:] if line]
assert len(unlock_rows) == 234
assert any(row[0] == "PerkV2_Prayer_BarkToBones" and row[6] == "SKILL_Prayer" for row in unlock_rows)
assert not any(row[0] == "PerkV2_Artisan_BarkToBones" for row in unlock_rows)

main_source = (root / "src/main.cpp").read_text()
assert 'ActivityCatalogPath("material-first-pickup-catalog.tsv")' in main_source
assert 'ActivityCatalogPath("player-activity-unlock-catalog.tsv")' in main_source
assert '"prayer.png"' in main_source

print("game update 27119874 compatibility wiring tests passed")
