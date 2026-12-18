#!/usr/bin/env python3
"""Public build-contract checks for the December 2026 Dragonwilds update."""
import hashlib
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
server_sha = "30fd75dbf849802d629a90dbba6340c19665ebfc0a845784fafa7f83e84f4ddf"
rows = [line.split("\t") for line in (root / "deploy/compatibility.tsv").read_text().splitlines()
        if line and not line.startswith("#")]
matches = [row for row in rows if row[0] == server_sha]
assert len(matches) == 1 and len(matches[0]) == 56
row = matches[0]
assert row[5] == "0xabed200" and row[7] == "0xabed750"
assert row[10:14] == ["-11075", "-117685", "420000", "world-map-1.0.0.2"]
assert row[49:56] == ["0xa776be0", "0xa780d90", "0xa79abe0", "0xa79a850",
                      "0xa79c420", "0xa79c1c0", "0xa79c7b0"]

recipe_path = root / "asset-tools/extraction-recipes.json"
history = json.loads((root / "asset-tools/extraction-recipe-history.json").read_text())["recipes"]
previous = [entry for entry in history if entry["recipe"]["schemaVersion"] == 26]
assert len(previous) == 1
recipe = previous[0]["recipe"]
profile = recipe["catalogProfile"]
assert recipe["schemaVersion"] == 26
assert profile["version"] == "client-27268064-reviewed-17"
assert profile["clientBuild"] == "27268064"
assert profile["exportCounts"] == {"jsonFiles": 20815, "worldPartitionCells": 2610}
assert profile["catalogCounts"]["recipe-unlocks.json:entries"] == 1967
assert profile["catalogCounts"]["material-first-pickup-catalog.tsv:entries"] == 460
assert profile["catalogCounts"]["player-activity-unlock-catalog.tsv:entries"] == 234
assert previous[0]["sha256"] == hashlib.sha256((json.dumps(recipe, indent=2) + "\n").encode()).hexdigest()
current = [entry for entry in history if entry["recipe"]["schemaVersion"] == 27]
assert len(current) == 1 and current[0]["recipe"] == json.loads(recipe_path.read_text())
assert current[0]["sha256"] == hashlib.sha256(recipe_path.read_bytes()).hexdigest()

inventory = {entry["id"] for entry in
             json.loads((root / "deploy/compatibility-capabilities.json").read_text())["capabilities"]}
assert {"activity-skill-level", "activity-death", "activity-recipe-unlocked",
        "activity-quest-started", "activity-quest-progressed", "activity-quest-completed",
        "region-discovery", "activity-material-discovered", "activity-perk-unlocked",
        "activity-spell-unlocked"} <= inventory
for path in ("src/engine/storage_compatibility_policy.h", "src/engine/players.cpp",
             "src/engine/resources.cpp", "src/engine/player_activity_discovery.cpp",
             "src/engine/admin_activity_test.cpp", "src/engine/admin_gravestone.cpp",
             "src/engine/uobject.cpp"):
    assert server_sha in (root / path).read_text(), path
assert "0xA898960" in (root / "src/engine/admin_teleport.cpp").read_text()
assert "reviewed_recipe_26_checkpoint_migration" in (root / "tools/windows_asset_pipeline.py").read_text()
print("game update 27267061 compatibility wiring tests passed")
