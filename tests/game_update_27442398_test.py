#!/usr/bin/env python3
"""Public contracts for the reviewed December 2026 Dragonwilds update."""
import hashlib
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
server_sha = "cb738bf78b3cc184c255882868f978c58e849d0a47b89e29634948315870b064"
rows = [line.split("\t") for line in (root / "deploy/compatibility.tsv").read_text().splitlines()
        if line and not line.startswith("#")]
matches = [row for row in rows if row[0] == server_sha]
assert len(matches) == 1 and len(matches[0]) == 56
row = matches[0]
assert row[1] == "0xa325b50" and row[5] == "0xabed580" and row[7] == "0xabedad0"
assert row[10:14] == ["-11075", "-117685", "420000", "world-map-1.0.0.2"]
assert all(value not in ("", "0", "-") for value in row[14:])

recipe_path = root / "asset-tools/extraction-recipes.json"
recipe = json.loads(recipe_path.read_text())
assert recipe["schemaVersion"] == 27
profile = recipe["catalogProfile"]
assert profile["version"] == "client-27443598-reviewed-18"
assert profile["clientBuild"] == "27443598"
assert profile["exportCounts"] == {"jsonFiles": 20812, "worldPartitionCells": 2610}
assert profile["catalogCounts"] == json.loads(
    (root / "asset-tools/extraction-recipe-history.json").read_text()
)["recipes"][-2]["recipe"]["catalogProfile"]["catalogCounts"]
history = json.loads((root / "asset-tools/extraction-recipe-history.json").read_text())["recipes"]
assert history[-1]["recipe"] == recipe
assert history[-1]["sha256"] == hashlib.sha256(recipe_path.read_bytes()).hexdigest()

inventory = {entry["id"]: entry for entry in json.loads(
    (root / "deploy/compatibility-capabilities.json").read_text())["capabilities"]}
assert len(inventory["engine-globals"]["staticChecks"]) == 2
assert inventory["engine-globals"]["runtimeStatusFields"]
activity = ("skill-level", "death", "recipe-unlocked", "quest-started",
            "quest-progressed", "quest-completed", "material-discovered",
            "perk-unlocked", "spell-unlocked")
for name in activity:
    entry = inventory["activity-" + name]
    assert entry["staticChecks"] and entry["runtimeStatusFields"] and entry["diagnosticsEndpoint"]
assert inventory["region-discovery"]["runtimeStatusFields"] == ["playerActivityRegionCompatibility"]
assert inventory["npc-respawn-timers"]["runtimeStatusFields"] == [
    {"path": "npcAuthoritativeTimerCompatibility", "pendingAllowed": True}]
assert inventory["npc-respawn-timers"]["runtimeDiagnosticFields"] == [
    "npcAuthoritativeTimerFailureStage"]
assert "npcAuthoritativeTimerCompatibility" in (root / "src/main.cpp").read_text()
assert "npcAuthoritativeTimerFailureStage" in (root / "src/main.cpp").read_text()
assert "authoritativeTimerCompat=scanAiDirector?(haveAuthoritativeTimers?1:(authoritativeTimerFailureStage.load()==8?0:-1)):0" in (
    root / "src/engine/npcs.cpp").read_text()
npc_source = (root / "src/engine/npcs.cpp").read_text()
assert 'FileSha256("/proc/self/exe")' in npc_source
assert "readAt(0x490,!validated,out,stage)" in npc_source
assert "if(requireKnown&&result.empty())" in npc_source
assert "static_cast<long double>(deadline)" in npc_source
assert server_sha in npc_source

# The new building-material hook spans two RX pages. This exact build caught
# a one-page mprotect bug during live startup, before any API was available.
hook_offset = 0x0A4D2FF0
hook_length = 19
assert hook_offset & 0xFFF == 0xFF0
assert (hook_offset + hook_length - 1) >> 12 != hook_offset >> 12
storage_source = (root / "src/engine/admin_storage.cpp").read_text()
patch_start = storage_source.index("template<typename Function> bool InstallObservedMutationHook(")
patch_end = storage_source.index("bool InstallObservedMutationHooks(", patch_start)
patch_function = storage_source[patch_start:patch_end]
assert "const std::size_t protectedBytes=" in patch_function
assert "mprotect(reinterpret_cast<void*>(page),protectedBytes,PROT_READ|PROT_WRITE|PROT_EXEC)" in patch_function
assert "mprotect(reinterpret_cast<void*>(page),protectedBytes,PROT_READ|PROT_EXEC)" in patch_function
grave_source = (root / "src/engine/admin_gravestone.cpp").read_text()
assert "hash==CandidateSha||hash==NewCandidateSha||hash==UpdatedCandidateSha)?std::memcmp" in grave_source
assert "cachedDisplayTextOffset.store(hash==UpdatedCandidateSha?0x04B71A80" in grave_source

print("game update 27442398 public contracts passed")
