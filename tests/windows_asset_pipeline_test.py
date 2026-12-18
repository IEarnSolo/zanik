#!/usr/bin/env python3
import importlib.util
import hashlib
import json
import re
import tempfile
import sys
import zipfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
spec = importlib.util.spec_from_file_location("windows_asset_pipeline", ROOT / "tools/windows_asset_pipeline.py")
pipeline = importlib.util.module_from_spec(spec); spec.loader.exec_module(pipeline)
filesystem_spec = importlib.util.spec_from_file_location("asset_filesystem", ROOT / "tools/asset_filesystem.py")
asset_filesystem = importlib.util.module_from_spec(filesystem_spec); filesystem_spec.loader.exec_module(asset_filesystem)
building_spec = importlib.util.spec_from_file_location("generate_building_catalog", ROOT / "tools/generate_building_catalog.py")
buildings = importlib.util.module_from_spec(building_spec); building_spec.loader.exec_module(buildings)
plan_spec = importlib.util.spec_from_file_location("generate_plan_item_catalog", ROOT / "tools/generate_plan_item_catalog.py")
plans = importlib.util.module_from_spec(plan_spec); plan_spec.loader.exec_module(plans)
world_spec = importlib.util.spec_from_file_location("generate_world_catalogs", ROOT / "tools/generate_world_catalogs.py")
world = importlib.util.module_from_spec(world_spec); world_spec.loader.exec_module(world)

recipe = json.loads((ROOT / "asset-tools/extraction-recipes.json").read_text(encoding="utf-8"))
recipe["_path"] = str(ROOT / "asset-tools/extraction-recipes.json")
assert pipeline.RECIPE_VERSION == recipe["schemaVersion"], (
    "the pipeline and extraction recipe versions must be bumped together"
)
snapshot = pipeline.recipe_snapshot(recipe)
assert snapshot["jsonTargets"]
assert recipe["jsonFilter"] == "(?:" + "|".join(snapshot["jsonTargets"]) + ")"
pattern = re.compile(recipe["jsonFilter"], re.I)
assert pattern.search("/Game/Maps/World/L_World.umap")
assert pattern.search("/Game/Maps/World/L_World/_Generated_/ABC.umap")
assert pattern.search("/Game/Gameplay/Items/ITEM_Log.uasset")
assert pattern.search("/Game/Gameplay/Progress/DT_Progression_Core.uasset")
assert pattern.search("/Game/Gameplay/Progress/DT_Progression_BuildPieces.uasset")
assert pattern.search("/Game/Gameplay/NPCs/BP_NPC_GhostCathan_Quest.uasset")
assert pattern.search("/GameFeatures/DowdunReach/Content/World/Spawners/AI/SpawnPoints/BP_SpawnPoint_MagicalRaven.uasset")
assert not pattern.search("/Game/Art/Audio/Music/Unrelated.uasset")
assert not pattern.search("/Game/Art/Characters/Models/Unrelated.uasset")
assert buildings.EXPECTED_ICON_SOURCES == {
    "authored-texture": 1073,
    "embedded-build-ui-thumbnail": 68,
    "procedural-thumbnail": 1,
}
assert plans.canonical_plan_name("PLAN: Example") == "PLAN: Example"
assert plans.canonical_plan_name("Plan: Example") == "PLAN: Example"
assert plans.canonical_plan_name("Ancient Rug") == "PLAN: Ancient Rug"
assert world.RESOURCE_ICON_ITEMS == {
    "BP_Cactus_Barrel": "ITEM_Resources_Steak_Cactus",
    "BP_Cactus_Bunny": "ITEM_Resources_Steak_Cactus",
    "BP_Cactus_Pipe": "ITEM_Resources_Cactus_Pipe",
    "BP_Plant_Explosive_CorpseCotton": "ITEM_Resources_Corpse_Fur",
    "BP_Spawner_Salvage_Metal": "ITEM_Resources_Salvage_Bronze",
    "BP_ThornyRoot_Irit": "ITEM_Herb_Irit",
    "BP_Weed_Desert": "ITEM_Resources_Weed_Desert",
}
assert buildings.icon_source("/Game/Art/UI/Icons/GeneratedIcons/SM_Flag.SM_Flag") == "embedded-build-ui-thumbnail"
assert buildings.icon_source("/Game/Art/UI/Icons/ProceduralThumbnails/T_Tree.T_Tree") == "procedural-thumbnail"
assert buildings.cooked_package_path("/Game/Art/UI/Icons/GeneratedIcons/SM_Flag.SM_Flag") == (
    "RSDragonwilds/Content/Art/UI/Icons/GeneratedIcons/SM_Flag"
)
assert str(asset_filesystem.extended_path(
    r"C:\Users\ExampleUser\AppData\Local\Zanik Manager\asset-work\hash\pipeline\json", "nt"
)).startswith("\\\\?\\C:\\")

with tempfile.TemporaryDirectory() as name:
    root = Path(name)
    migrated = root / "migrated-cache"; migrated_json = migrated / "json"; migrated_json.mkdir(parents=True)
    migration_journal = root / "migration-journal.json"
    migration_journal.write_text(json.dumps({
        "fingerprints": {"recipeSha256": pipeline.sha256(Path(recipe["_path"]))},
        "previousFingerprints": {"recipeSha256": pipeline.sha256(Path(recipe["_path"]))},
    }), encoding="utf-8")
    prior = pipeline.load_prior_incremental_state(migrated, recipe, migration_journal)
    assert prior and prior["recipe"]["jsonTargets"] == snapshot["jsonTargets"]
    pipeline.write_incremental_state(migrated, recipe, ["basename:example"], migration_journal)
    recorded_state = json.loads((migrated / pipeline.INCREMENTAL_STATE).read_text(encoding="utf-8"))
    assert recorded_state["recipe"]["jsonTargets"] == snapshot["jsonTargets"]
    assert recorded_state["textureTargets"] == ["basename:example"]

    exact = root / "exact.png"; first = root / "first.png"; second = root / "second.png"
    exact.write_bytes(b"exact"); first.write_bytes(b"first"); second.write_bytes(b"second")
    icon_asset = "/Game/Art/UI/Icons/GeneratedIcons/SM_Flag.SM_Flag"
    assert buildings.find_icon(
        {"rsdragonwilds/content/art/ui/icons/generatedicons/sm_flag": exact},
        {"sm_flag.png": [first, second]}, icon_asset,
    ) == exact
    try:
        buildings.find_icon({}, {"sm_flag.png": [first, second]}, icon_asset)
        raise AssertionError("ambiguous duplicate icon basenames were accepted")
    except RuntimeError as error:
        assert "ambiguous icon basename" in str(error)
    (root / "item.json").write_text(json.dumps([
        {"Properties": {"Icon": {"AssetPathName": "/Game/UI/T_Icon_Log.T_Icon_Log"}}},
        {"Properties": {"Image": {"ObjectPath": "/Game/UI/T_Icon_Wolf.T_Icon_Wolf"}}},
        {"Properties": {"Icon": {"AssetPathName": "/Game/UI/T_Arrows_Bone.T_Arrows_Bone"}}},
        {"Properties": {"DisplayIcon": {"AssetPathName": "/Game/Art/UI/Icons/GeneratedIcons/SM_Flag.SM_Flag"}}},
        {"Properties": {"DisplayIcon": {"AssetPathName": "/Game/Art/UI/Icons/ProceduralThumbnails/T_Tree.T_Tree"}}},
        {"Properties": {"Icon": {"ObjectName": "BillboardComponent'L_World:PersistentLevel.Icon'",
                                    "ObjectPath": "/Game/Maps/World/L_World.299"}}},
    ]), encoding="utf-8")
    names = pipeline.referenced_textures(root, ["T_WorldMap_Landmass"])
    assert names == [
        "basename:T_WorldMap_Landmass",
        "package:RSDragonwilds/Content/Art/UI/Icons/GeneratedIcons/SM_Flag",
        "package:RSDragonwilds/Content/Art/UI/Icons/ProceduralThumbnails/T_Tree",
        "package:RSDragonwilds/Content/UI/T_Arrows_Bone",
        "package:RSDragonwilds/Content/UI/T_Icon_Log",
        "package:RSDragonwilds/Content/UI/T_Icon_Wolf",
    ]
    assert "package:RSDragonwilds/Content/Maps/World/L_World" not in names
    duplicate_required = pipeline.referenced_textures(root, ["SM_Flag"])
    assert "basename:SM_Flag" not in duplicate_required
    chunks = pipeline.filter_chunks(names, maximum=55)
    assert len(chunks) > 1
    assert any(re.search(chunk, "RSDragonwilds/Content/Art/UI/Icons/GeneratedIcons/SM_Flag.uasset", re.I) for chunk in chunks)
    assert any(re.search(chunk, "/x/T_WorldMap_Landmass.uasset", re.I) for chunk in chunks)
    exported = root / "textures" / "batch-01" / "RSDragonwilds" / "Content" / "UI"
    exported.mkdir(parents=True); (exported / "T_Icon_Log.png").write_bytes(b"png")
    (exported / "T_Icon_Log_Mask.png").write_bytes(b"extra output from the same package")
    assert pipeline.texture_target_inventory(root / "textures") == [
        "package:RSDragonwilds/Content/UI/T_Icon_Log",
        "package:RSDragonwilds/Content/UI/T_Icon_Log_Mask",
    ]
    assert pipeline.missing_texture_targets(root / "textures", [
        "package:RSDragonwilds/Content/UI/T_Icon_Log", "basename:T_Icon_Log"
    ]) == []
    assert pipeline.missing_texture_targets(root / "textures", ["basename:T_Missing"]) == ["basename:T_Missing"]

    additive_old = {
        "jsonTargets": ["same"],
        "requiredTextureAssets": ["T_Existing"],
    }
    additive_new = {
        "_path": str(ROOT / "asset-tools/extraction-recipes.json"),
        "jsonTargets": ["same"],
        "requiredTextureAssets": ["T_Existing", "T_New"],
    }
    with patch.object(pipeline, "recipe_snapshot", return_value={"jsonTargets": ["same"]}), \
         patch.object(pipeline, "referenced_textures", side_effect=AssertionError("JSON rescan")):
        assert pipeline.incremental_texture_targets(
            ["basename:T_Existing", "basename:T_FromJson"], additive_old,
            additive_new, root / "json") == [
                "basename:T_Existing", "basename:T_FromJson", "basename:T_New"]

    removing_new = dict(additive_new, requiredTextureAssets=[])
    (root / "json").mkdir(exist_ok=True)
    with patch.object(pipeline, "recipe_snapshot", return_value={"jsonTargets": ["same"]}), \
         patch.object(pipeline, "referenced_textures", side_effect=AssertionError("JSON rescan")):
        assert pipeline.incremental_texture_targets(
            ["basename:T_Existing", "basename:T_FromJson"], additive_old,
            removing_new, root / "json") == ["basename:T_FromJson"]
        assert pipeline.incremental_texture_targets(
            ["basename:T_Existing", "basename:T_FromJson"], additive_old,
            additive_new, root / "json") == [
                "basename:T_Existing", "basename:T_FromJson", "basename:T_New"]
        mixed_new = dict(additive_new, requiredTextureAssets=["T_New"])
        assert pipeline.incremental_texture_targets(
            ["basename:T_Existing", "basename:T_FromJson"], additive_old,
            mixed_new, root / "json") == ["basename:T_FromJson", "basename:T_New"]
    (root / "json" / "reference.json").write_text(
        '{"ObjectPath":"/Game/UI/T_Existing.T_Existing"}', encoding="utf-8")
    with patch.object(pipeline, "recipe_snapshot", return_value={"jsonTargets": ["same"]}), \
         patch.object(pipeline, "referenced_textures", return_value=["basename:T_Existing"]) as rescan:
        assert pipeline.incremental_texture_targets(
            ["basename:T_Existing", "basename:T_FromJson"], additive_old,
            removing_new, root / "json") == ["basename:T_Existing"]
        rescan.assert_called_once()
    assert pipeline.cooked_package_path("/UmbralSands/UI/T_Icon.T_Icon") == (
        "RSDragonwilds/Plugins/GameFeatures/UmbralSands/Content/UI/T_Icon"
    )
    with patch.object(pipeline, "read_json_file", side_effect=OSError("path too long")):
        try:
            pipeline.referenced_textures(root, [])
            raise AssertionError("an unreadable exported JSON file was silently skipped")
        except RuntimeError as error:
            assert "cannot read exported JSON" in str(error)
    stale_targets = [
        "package:RSDragonwilds/Content/Art/UI/Icons/Resources_ConceptArt/T_Icon_Rune_Earth",
        "package:RSDragonwilds/Content/Art/UI/Icons/Resources_ConceptArt/T_Icon_Rune_Earth_IconRemoved",
    ]
    with patch.object(pipeline, "referenced_textures", return_value=[stale_targets[0]]) as rescan:
        refreshed = pipeline.updated_texture_targets(
            stale_targets, additive_old, additive_new, root / "json", [],
            game_changed=True, target_inputs_unchanged=False)
        assert refreshed == [stale_targets[0]]
        rescan.assert_called_once_with(root / "json", additive_new["requiredTextureAssets"])
    transient = root / "transient"; transient.mkdir(); (transient / "gone.txt").write_text("gone")
    original = pipeline.shutil.rmtree
    def raced(path, onerror=None):
        (Path(path) / "gone.txt").unlink()
        if onerror: onerror(None, str(Path(path) / "gone.txt"), (FileNotFoundError, FileNotFoundError(), None))
        Path(path).rmdir()
    pipeline.shutil.rmtree = raced
    try: pipeline.remove_tree(transient)
    finally: pipeline.shutil.rmtree = original
    assert not transient.exists()
    retry = root / "retry"; retry.mkdir(); attempts = []
    def busy(path, onerror=None):
        attempts.append(path)
        if len(attempts) == 1: raise OSError("directory not empty")
        original(path, onerror=onerror)
    pipeline.shutil.rmtree = busy
    try: pipeline.remove_tree(retry)
    finally: pipeline.shutil.rmtree = original
    assert len(attempts) == 2 and not retry.exists()
    incomplete = root / "incomplete"; incomplete.mkdir()
    (incomplete / "DA_BuildPieceCatalogue_Default.json").write_text(json.dumps([{
        "Properties": {"Pages": [{"Collection": [{"Collection": [
            {"AssetPathName": "/Game/DA_RequiredPiece.DA_RequiredPiece"}
        ]}]}]}
    }]))
    try:
        pipeline.validate_catalog_export(incomplete)
        raise AssertionError("incomplete targeted export was accepted")
    except RuntimeError as error:
        assert "omitted 1 building records" in str(error)
    try:
        pipeline.validate_reviewed_counts({"jsonFiles": 10, "worldPartitionCells": 5},
                                          {"jsonFiles": 11, "worldPartitionCells": 5})
        raise AssertionError("reduced reviewed export coverage was accepted")
    except RuntimeError as error:
        assert "jsonFiles expected at least 11, got 10" in str(error)
    pipeline.validate_reviewed_counts({"jsonFiles": 18, "worldPartitionCells": 8},
                                      {"jsonFiles": 11, "worldPartitionCells": 5})

    empty_json = root / "empty-json"; empty_json.mkdir()
    exact_required = "package:RSDragonwilds/Content/Art/UI/Icons/T_LodestoneMapIcon"
    assert exact_required in pipeline.referenced_textures(empty_json, [exact_required])
    assert "basename:ordinary" in pipeline.referenced_textures(empty_json, ["ordinary"])

    partial = root / "partial-exports"
    partial_json = partial / "json"; partial_json.mkdir(parents=True)
    partial_textures = partial / "textures"; partial_font = partial / "font"
    export_calls = []
    def fake_export(command, label, quiet=False):
        export_calls.append((command, label, quiet))
        output = Path(command[command.index("-o") + 1]); output.mkdir(parents=True, exist_ok=True)
        mode = command[command.index("export") + 1].casefold()
        (output / ".uas-manifest.json").write_text(json.dumps({"schema": 2, "mode": mode}))
        if mode == "textures":
            (output / "required.png").write_bytes(b"png")
        else:
            (output / "Jancient.ufont").write_bytes(b"font")
    partial_recipe = {"requiredTextureAssets": ["required"], "fontFilter": "font"}
    with patch.object(pipeline, "referenced_textures", return_value=["basename:required"]), \
         patch.object(pipeline, "filter_chunks", return_value=["one"]), \
         patch.object(pipeline, "run", side_effect=fake_export):
        pipeline.complete_remaining_exports(
            ["uas"], partial, partial_recipe, partial_json, partial_textures, partial_font)
    assert len(export_calls) == 2
    assert all("-r" in command for command, _label, _quiet in export_calls)
    assert (partial_textures / "batch-01/.uas-manifest.json").is_file()
    assert (partial_font / "Jancient.ufont").is_file()

    export_calls.clear()
    stale_batch = partial_textures / "batch-02"; stale_batch.mkdir()
    (stale_batch / "old.png").write_bytes(b"old")
    with patch.object(pipeline, "referenced_textures", return_value=["basename:required"]), \
         patch.object(pipeline, "filter_chunks", return_value=["one"]), \
         patch.object(pipeline, "run", side_effect=fake_export):
        pipeline.complete_remaining_exports(
            ["uas"], partial, partial_recipe, partial_json, partial_textures, partial_font,
            incremental=True)
    assert len(export_calls) == 2
    assert all("-r" not in command for command, _label, _quiet in export_calls)
    assert not stale_batch.exists(), "obsolete texture batches must be removed from incremental state"

    delta_json = root / "delta-json"; delta_json.mkdir()
    (delta_json / ".uas-manifest.json").write_text(json.dumps({"schema": 2, "mode": "json"}))
    old_json = delta_json / "RSDragonwilds/Content/Gameplay/Old/retired.json"
    keep_json = delta_json / "RSDragonwilds/Content/Gameplay/Keep/current.json"
    old_json.parent.mkdir(parents=True); keep_json.parent.mkdir(parents=True)
    old_json.write_text("{}", encoding="utf-8"); keep_json.write_text("{}", encoding="utf-8")
    json_delta_calls = []
    def fake_json_delta(command, label, quiet=False):
        json_delta_calls.append(command)
        output = Path(command[command.index("-o") + 1]); output.mkdir(parents=True)
        (output / ".uas-manifest.json").write_text(json.dumps({"schema": 2, "mode": "json"}))
        added_file = output / "RSDragonwilds/Content/Gameplay/New/added.json"
        added_file.parent.mkdir(parents=True); added_file.write_text("{}", encoding="utf-8")
    with patch.object(pipeline, "run", side_effect=fake_json_delta):
        pipeline.apply_json_delta(["uas"], root, delta_json,
                                  [r"/Gameplay/Old/", r"/Gameplay/Keep/"],
                                  [r"/Gameplay/Keep/", r"/Gameplay/New/"])
    assert not old_json.exists() and keep_json.exists()
    assert (delta_json / "RSDragonwilds/Content/Gameplay/New/added.json").is_file()
    assert len(json_delta_calls) == 1
    json_delta_calls.clear()
    with patch.object(pipeline, "run", side_effect=fake_json_delta):
        pipeline.apply_json_delta(["uas"], root, delta_json,
                                  [r"/Gameplay/Keep/", r"/Gameplay/New/"],
                                  [r"/Gameplay/Keep/", r"/Gameplay/New/"])
    assert json_delta_calls == [], "unchanged catalog selectors must make zero exporter calls"

    delta_textures = root / "delta-textures"
    retired_batch = delta_textures / "batch-01"; retained_batch = delta_textures / "batch-02"
    retired_batch.mkdir(parents=True); retained_batch.mkdir()
    (retired_batch / "retired.png").write_bytes(b"old")
    (retained_batch / "shared.png").write_bytes(b"shared")
    texture_delta_calls = []
    def fake_texture_delta(command, label, quiet=False):
        texture_delta_calls.append(command)
        output = Path(command[command.index("-o") + 1]); output.mkdir(parents=True, exist_ok=True)
        (output / ".uas-manifest.json").write_text(json.dumps({"schema": 2, "mode": "textures"}))
        (output / "added.png").write_bytes(b"new")
    with patch.object(pipeline, "run", side_effect=fake_texture_delta), \
         patch.object(pipeline, "filter_chunks", return_value=["new-filter"]):
        pipeline.apply_texture_delta(["uas"], root, delta_textures,
                                     ["basename:retired", "basename:shared"],
                                     ["basename:shared", "basename:added"])
    assert not retired_batch.exists() and (retained_batch / "shared.png").is_file()
    assert len(texture_delta_calls) == 1
    texture_delta_calls.clear()
    with patch.object(pipeline, "run", side_effect=fake_texture_delta):
        pipeline.apply_texture_delta(["uas"], root, delta_textures,
                                     ["basename:shared", "basename:added"],
                                     ["basename:shared", "basename:added"])
    assert texture_delta_calls == [], "unchanged texture inventory must make zero exporter calls"

    history = json.loads((ROOT / "asset-tools/extraction-recipe-history.json").read_text(encoding="utf-8"))
    by_version = {entry["recipe"]["schemaVersion"]: entry for entry in history["recipes"]}
    historical_recipe_dir = root / "asset-tools"
    historical_recipe_dir.mkdir(exist_ok=True)
    (historical_recipe_dir / "extraction-recipe-history.json").write_text(json.dumps(history))
    historical_recipe_path = historical_recipe_dir / "extraction-recipes.json"
    historical_recipe_path.write_text(json.dumps(by_version[25]["recipe"], indent=2) + "\n")
    assert hashlib.sha256(historical_recipe_path.read_bytes()).hexdigest() == by_version[25]["sha256"]
    recipe6, recipe7, recipe8, recipe9, recipe10, recipe11, recipe12, recipe13, recipe14, recipe15, recipe16, recipe17 = (
        by_version[index] for index in (6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17))
    recipe18 = by_version[18]
    recipe18["recipe"]["jsonTargets"] = recipe18["jsonTargets"]
    recipe18["recipe"]["_path"] = str(historical_recipe_path)
    recipe19 = by_version[19]
    recipe19["recipe"]["jsonTargets"] = recipe19["jsonTargets"]
    recipe19["recipe"]["_path"] = str(historical_recipe_path)
    recipe19["recipe"]["jsonTargets"] = pipeline.recipe_snapshot(recipe19["recipe"])["jsonTargets"]
    recipe24 = by_version[24]
    recipe24["recipe"]["jsonTargets"] = recipe24["jsonTargets"]
    recipe25 = by_version[25]
    recipe25["recipe"]["jsonTargets"] = recipe25["jsonTargets"]
    recipe25["recipe"]["_path"] = str(historical_recipe_path)
    recipe26 = by_version[26]
    recipe16["recipe"]["_path"] = str(historical_recipe_path)
    recipe6["recipe"]["jsonTargets"] = recipe6["jsonTargets"]
    recipe7["recipe"]["jsonTargets"] = recipe7["jsonTargets"]
    recipe7["recipe"]["_path"] = str(historical_recipe_path)
    contracts = {group: "a" * 64 for group in pipeline.GENERATION_GROUPS}
    dirty = pipeline.selective_generation_groups(
        recipe6["recipe"], recipe7["recipe"], None, contracts,
        ["package:RSDragonwilds/Content/Art/UI/NavIcons/T_DR_Icon_Compass_FragmentCrystal"],
        [], True)
    assert dirty == {"map-icons"}, f"nodestone-only recipe migration rebuilt unrelated groups: {dirty}"
    recipe8["recipe"]["jsonTargets"] = recipe8["jsonTargets"]
    recipe8["recipe"]["_path"] = str(historical_recipe_path)
    dirty = pipeline.selective_generation_groups(
        recipe7["recipe"], recipe8["recipe"], None, contracts,
        [], ["package:RSDragonwilds/Content/Art/UI/NavIcons/T_DR_Icon_Compass_FragmentCrystal"], True)
    assert dirty == {"map-icons"}, f"authored nodestone artwork migration rebuilt unrelated groups: {dirty}"
    dirty = pipeline.selective_generation_groups(
        recipe7["recipe"], recipe8["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, [], [pipeline.RETIRED_FRAGMENT_CRYSTAL_TARGET], True)
    assert dirty == {"map-icons"}, f"reviewed shared-generator migration rebuilt unrelated groups: {dirty}"
    recipe9["recipe"]["jsonTargets"] = recipe9["jsonTargets"]
    recipe9["recipe"]["_path"] = str(historical_recipe_path)
    dirty = pipeline.selective_generation_groups(
        recipe8["recipe"], recipe9["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, ["basename:T_Icon_ObjectiveArrow"], [], True)
    assert dirty == {"map-icons"}, f"one map icon rebuilt unrelated groups: {dirty}"
    recipe10["recipe"]["jsonTargets"] = recipe10["jsonTargets"]
    recipe10["recipe"]["_path"] = str(historical_recipe_path)
    dirty = pipeline.selective_generation_groups(
        recipe9["recipe"], recipe10["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, ["basename:T_Icon_Clipboard"], [], True)
    assert dirty == {"map-icons"}, f"recipe-10 clipboard icon rebuilt unrelated groups: {dirty}"
    recipe11["recipe"]["jsonTargets"] = recipe11["jsonTargets"]
    recipe11["recipe"]["_path"] = str(historical_recipe_path)
    dirty = pipeline.selective_generation_groups(
        recipe10["recipe"], recipe11["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, [], ["basename:T_Icon_Clipboard", "basename:T_Icon_ObjectiveArrow"], True)
    assert dirty == {"map-icons"}, f"recipe-11 test-icon removal rebuilt unrelated groups: {dirty}"
    recipe14["recipe"]["jsonTargets"] = recipe14["jsonTargets"]
    recipe15["recipe"]["jsonTargets"] = recipe15["jsonTargets"]
    recipe15["recipe"]["_path"] = str(historical_recipe_path)
    dirty = pipeline.selective_generation_groups(
        recipe11["recipe"], recipe15["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, sorted(pipeline.QUEST_BADGE_TARGETS), [], True)
    assert dirty == {"npc", "spell-and-perk-artwork", "recipes", "quests", "quest-badges", "quest-destinations"}, (
        f"recipe-11 to recipe-15 migration rebuilt unrelated groups: {dirty}")
    recipe12["recipe"]["jsonTargets"] = recipe12["jsonTargets"]
    dirty = pipeline.selective_generation_groups(
        recipe12["recipe"], recipe15["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, sorted(pipeline.QUEST_BADGE_TARGETS), [], True)
    assert dirty == {"spell-and-perk-artwork", "recipes", "quests", "quest-badges", "quest-destinations"}, (
        f"recipe-12 to recipe-15 migration rebuilt unrelated groups: {dirty}")
    recipe13["recipe"]["jsonTargets"] = recipe13["jsonTargets"]
    dirty = pipeline.selective_generation_groups(
        recipe13["recipe"], recipe15["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, sorted(pipeline.QUEST_BADGE_TARGETS), [], True)
    assert dirty == {"recipes", "quests", "quest-badges", "quest-destinations"}, (
        f"recipe-13 to recipe-15 migration rebuilt unrelated groups: {dirty}")
    dirty = pipeline.selective_generation_groups(
        recipe14["recipe"], recipe15["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, sorted(pipeline.QUEST_BADGE_TARGETS), [], True)
    assert dirty == {"quests", "quest-badges", "quest-destinations"}, (
        f"recipe-15 quest icon migration rebuilt unrelated groups: {dirty}")
    region_icon_target = "package:RSDragonwilds/Content/Art/UI/Icons/T_Icons_Journal_Cat_Knowledge_Places_Selected"
    dirty = pipeline.selective_generation_groups(
        recipe15["recipe"], recipe16["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS}},
        contracts, [region_icon_target], [], True)
    assert dirty == {"map-icons"}, f"recipe-16 region icon migration rebuilt unrelated groups: {dirty}"
    recipe16["recipe"]["jsonTargets"] = recipe16["jsonTargets"]
    recipe17["recipe"]["jsonTargets"] = recipe17["jsonTargets"]
    recipe17["recipe"]["_path"] = str(historical_recipe_path)
    prior_contracts = dict(contracts); prior_contracts["quest-destinations"] = "b" * 64
    dirty = pipeline.selective_generation_groups(
        recipe16["recipe"], recipe17["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": prior_contracts},
        contracts, [], [], True)
    assert dirty == {"quest-destinations"}, f"recipe-17 deer-placement migration rebuilt unrelated groups: {dirty}"
    prior_contracts = dict(contracts); prior_contracts["world-map"] = "b" * 64
    dirty = pipeline.selective_generation_groups(
        recipe17["recipe"], recipe18["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": prior_contracts},
        contracts, [], [], True)
    assert dirty == {"world-map"}, f"recipe-18 map LOD migration rebuilt unrelated groups: {dirty}"
    dirty = pipeline.selective_generation_groups(
        recipe18["recipe"], recipe19["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": contracts},
        contracts, [], [], True)
    assert dirty == set(), f"recipe-19 target-refresh migration rebuilt generated outputs: {dirty}"
    dirty = pipeline.selective_generation_groups(
        recipe24["recipe"], recipe25["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {group: "b" * 64 for group in pipeline.GENERATION_GROUPS if group != "materials"}},
        contracts, [], [], True)
    assert dirty == {"materials", "spell-and-perk-artwork", "skills"}, (
        f"recipe-25 activity catalog migration rebuilt unrelated groups: {dirty}")
    historical_recipe_path.write_text(json.dumps(recipe26["recipe"], indent=2) + "\n")
    assert hashlib.sha256(historical_recipe_path.read_bytes()).hexdigest() == recipe26["sha256"]
    recipe26["recipe"]["jsonTargets"] = recipe26["jsonTargets"]
    recipe26["recipe"]["_path"] = str(historical_recipe_path)
    dirty = pipeline.selective_generation_groups(
        recipe25["recipe"], recipe26["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": contracts}, contracts, [], [], True)
    assert dirty == {"materials", "recipes"}, (
        f"recipe-26 catalog migration rebuilt unrelated groups: {dirty}")
    dirty = pipeline.selective_generation_groups(
        recipe26["recipe"], recipe,
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": contracts}, contracts, [], [], True)
    assert dirty == set(), f"recipe-27 profile migration rebuilt generated outputs: {dirty}"
    old_checkpoint = {"recipeSha256": recipe25["sha256"],
                      "mappingSha256": "mapping", "json": {"manifestSha256": "exports"},
                      "fingerprints": {"recipeSha256": recipe25["sha256"],
                                       "gameContentSha256": "content"}}
    new_checkpoint = json.loads(json.dumps(old_checkpoint))
    new_checkpoint["recipeSha256"] = recipe26["sha256"]
    new_checkpoint["fingerprints"]["recipeSha256"] = new_checkpoint["recipeSha256"]
    assert pipeline.reviewed_recipe_26_checkpoint_migration(old_checkpoint, new_checkpoint)
    altered_export = json.loads(json.dumps(new_checkpoint))
    altered_export["json"]["manifestSha256"] = "different"
    assert not pipeline.reviewed_recipe_26_checkpoint_migration(old_checkpoint, altered_export)
    altered_content = json.loads(json.dumps(new_checkpoint))
    altered_content["fingerprints"]["gameContentSha256"] = "different"
    assert not pipeline.reviewed_recipe_26_checkpoint_migration(old_checkpoint, altered_content)
    latest_checkpoint = json.loads(json.dumps(new_checkpoint))
    latest_checkpoint["recipeSha256"] = hashlib.sha256(
        (ROOT / "asset-tools/extraction-recipes.json").read_bytes()).hexdigest()
    latest_checkpoint["fingerprints"]["recipeSha256"] = latest_checkpoint["recipeSha256"]
    assert pipeline.reviewed_recipe_27_checkpoint_migration(new_checkpoint, latest_checkpoint)
    altered_export = json.loads(json.dumps(latest_checkpoint))
    altered_export["json"]["manifestSha256"] = "different"
    assert not pipeline.reviewed_recipe_27_checkpoint_migration(new_checkpoint, altered_export)
    altered_content = json.loads(json.dumps(latest_checkpoint))
    altered_content["fingerprints"]["gameContentSha256"] = "different"
    assert not pipeline.reviewed_recipe_27_checkpoint_migration(new_checkpoint, altered_content)
    assert pipeline.GROUP_OUTPUTS["world-map"] == (
        "world-map.jpg", "world-map-1024.jpg", "world-map-2048.jpg")
    assert pipeline.GROUP_OUTPUTS["materials"] == ("material-first-pickup-catalog.tsv",)
    assert pipeline.GROUP_OUTPUTS["spell-and-perk-artwork"] == (
        "spells-and-perks", "player-activity-unlock-catalog.tsv")
    dirty = pipeline.selective_generation_groups(
        recipe7["recipe"], recipe7["recipe"],
        {"schemaVersion": 1, "graphVersion": pipeline.GENERATION_GRAPH_VERSION,
         "contracts": {**contracts, "plan-items": "b" * 64}},
        contracts, [], [], False)
    assert {"plan-items", "item-artwork", "recipes"} <= dirty
    assert not ({"npc", "resources", "quests"} & dirty)
    assert pipeline.selective_generation_groups(
        {}, recipe7["recipe"], None, contracts, [], [], False) == set(pipeline.GENERATION_GROUPS)

    baseline_source = root / "baseline-source"; baseline_source.mkdir()
    baseline_file = baseline_source / "lodestone-icon.png"; baseline_file.write_bytes(b"old")
    baseline_manifest = {
        "schemaVersion": 2, "compatibility": "compatible",
        "extractionStage": "validated-and-packaged", "extractionRecipeSha256": "recipe6",
        "sourceExecutable": {"sha256": "game"},
        "files": [{"path": baseline_file.name, "size": baseline_file.stat().st_size,
                   "sha256": pipeline.sha256(baseline_file)}],
    }
    baseline_zip = root / "baseline.zip"
    with zipfile.ZipFile(baseline_zip, "w") as archive:
        archive.writestr("asset-manifest.json", json.dumps(baseline_manifest))
        archive.write(baseline_file, baseline_file.name)
    seeded = root / "seeded"
    pipeline.seed_validated_baseline(baseline_zip, seeded, "recipe6", "game")
    assert (seeded / baseline_file.name).read_bytes() == b"old"
    cached = root / "cached"; cached.mkdir()
    cached_bundle = cached / "baseline.zip"; cached_bundle.write_bytes(baseline_zip.read_bytes())
    canonical = json.dumps(baseline_manifest, sort_keys=True, separators=(",", ":"))
    (cached / "cache.json").write_text(json.dumps({
        "manifestHash": pipeline.hashlib.sha256(canonical.encode()).hexdigest()
    }))
    retained_tree = root / "retained-tree"; retained_tree.mkdir()
    (retained_tree / baseline_file.name).write_bytes(b"old")
    linked_tree = root / "linked-tree"
    pipeline.seed_validated_private_tree(cached_bundle, retained_tree, linked_tree, "recipe6", "game")
    assert (linked_tree / baseline_file.name).read_bytes() == b"old"
    (retained_tree / baseline_file.name).write_bytes(b"changed")
    try:
        pipeline.seed_validated_private_tree(
            cached_bundle, retained_tree, root / "bad-linked-tree", "recipe6", "game")
        raise AssertionError("altered retained generated tree was accepted")
    except RuntimeError as error:
        assert "failed validation" in str(error)
    baseline_manifest["files"][0]["sha256"] = "0" * 64
    bad_zip = root / "bad-baseline.zip"
    with zipfile.ZipFile(bad_zip, "w") as archive:
        archive.writestr("asset-manifest.json", json.dumps(baseline_manifest))
        archive.write(baseline_file, baseline_file.name)
    try:
        pipeline.seed_validated_baseline(bad_zip, root / "bad-seed", "recipe6", "game")
        raise AssertionError("altered cached output was accepted")
    except RuntimeError as error:
        assert "failed validation" in str(error)

    journal = root / "extraction-journal.json"
    original_journal = {
        "schemaVersion": 1, "stage": "mappings", "updatedAt": "old",
        "fingerprints": {"gameExecutableSha256": "game"},
        "futureField": {"preserved": True},
    }
    journal.write_text(json.dumps(original_journal), encoding="utf-8-sig")
    pipeline.update_stage(journal, "exports")
    assert not journal.read_bytes().startswith(b"\xef\xbb\xbf")
    updated = json.loads(journal.read_text(encoding="utf-8"))
    assert updated["stage"] == "exports" and updated["futureField"] == {"preserved": True}

    workspace = root / "resume"; json_root = workspace / "json"; textures = workspace / "textures"
    font = workspace / "font"; json_root.mkdir(parents=True); textures.mkdir(); font.mkdir()
    (json_root / ".uas-manifest.json").write_text(json.dumps({"schema": 2, "mode": "json"}))
    batch = textures / "batch-01"; batch.mkdir()
    (batch / ".uas-manifest.json").write_text(json.dumps({"schema": 2, "mode": "textures"}))
    (batch / "required.png").write_bytes(b"png")
    (font / ".uas-manifest.json").write_text(json.dumps({"schema": 2, "mode": "raw"}))
    (font / "Jancient.ufont").write_bytes(b"font")
    mapping = root / "Mappings.usmap"; mapping.write_bytes(b"mapping")
    recipe_path = root / "recipe.json"; recipe_path.write_text("{}")
    checkpoint_recipe = {"requiredTextureAssets": ["required"], "_path": str(recipe_path)}
    journal.write_text(json.dumps(original_journal), encoding="utf-8-sig")
    with patch.object(pipeline, "validate_catalog_export"), \
         patch.object(pipeline, "referenced_textures", return_value=["basename:required"]), \
         patch.object(pipeline, "filter_chunks", return_value=["one"]):
        checkpoint = pipeline.recover_or_create_export_checkpoint(
            workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
        assert checkpoint["textureBatches"] == [{
            "name": "batch-01",
            "manifestSha256": pipeline.sha256(batch / ".uas-manifest.json"),
            "pngFiles": 1,
        }]
        assert checkpoint["fingerprints"] == original_journal["fingerprints"]
        pipeline.recover_or_create_export_checkpoint(
            workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
        with patch.object(pipeline, "referenced_textures",
                          side_effect=AssertionError("retained JSON was rescanned")):
            overridden = pipeline.verified_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal,
                ["basename:required"])
            assert overridden["textureTargets"] == 1
        json_manifest = json_root / ".uas-manifest.json"
        original_json_manifest = json_manifest.read_text()
        json_manifest.write_text("not json")
        try:
            pipeline.verified_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
            raise AssertionError("corrupt JSON manifest was accepted")
        except RuntimeError as error:
            assert "invalid UnrealAssetScout manifest" in str(error)
        json_manifest.write_text(original_json_manifest)
        exported_font = font / "Jancient.ufont"
        exported_font.unlink()
        try:
            pipeline.verified_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
            raise AssertionError("missing font was accepted")
        except RuntimeError as error:
            assert "exactly one Jancient.ufont" in str(error)
        exported_font.write_bytes(b"font")
        mapping.unlink()
        try:
            pipeline.verified_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
            raise AssertionError("missing mapping was accepted")
        except RuntimeError as error:
            assert "missing its generated mapping" in str(error)
        mapping.write_bytes(b"mapping")
        extra = textures / "batch-02"; extra.mkdir()
        (extra / ".uas-manifest.json").write_text(json.dumps({"schema": 2, "mode": "textures"}))
        try:
            pipeline.verified_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
            raise AssertionError("empty texture batch was accepted")
        except RuntimeError as error:
            assert "texture export batch is empty: batch-02" in str(error)
        (extra / ".uas-manifest.json").unlink(); extra.rmdir()
        moved_batch = textures / "held-batch"
        batch.rename(moved_batch)
        try:
            pipeline.verified_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
            raise AssertionError("workspace without a recognized texture batch was accepted")
        except RuntimeError as error:
            assert "contains no verified batches" in str(error)
        moved_batch.rename(batch)
        (batch / "required.png").unlink()
        try:
            pipeline.verified_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
            raise AssertionError("empty texture batch was accepted")
        except RuntimeError as error:
            assert "texture export batch is empty" in str(error)
        (batch / "required.png").write_bytes(b"png")
        mapping.write_bytes(b"changed mapping")
        try:
            pipeline.recover_or_create_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
            raise AssertionError("changed mapping was accepted by the recorded checkpoint")
        except RuntimeError as error:
            assert "checkpoint no longer matches" in str(error)
        mapping.write_bytes(b"mapping")
        (batch / ".uas-manifest.json").write_text("not json")
        try:
            pipeline.recover_or_create_export_checkpoint(
                workspace, checkpoint_recipe, {"jsonFiles": 1}, mapping, journal)
            raise AssertionError("corrupt UAS manifest was accepted")
        except RuntimeError as error:
            assert "invalid UnrealAssetScout manifest" in str(error)

    raw = workspace / "json" / "keep.json"; raw.write_text("{}")
    generated = workspace / "web"; generated.mkdir(); (generated / "partial.txt").write_text("partial")
    private = workspace / "internal"; private.mkdir(); (private / "partial.txt").write_text("partial")
    pipeline.reset_partial_generation(workspace)
    assert raw.is_file() and not generated.exists()
    assert private.is_dir() and not any(private.iterdir())

    powershell = (ROOT / "scripts" / "init-assets.ps1").read_text(encoding="utf-8")
    writer = powershell[powershell.index("function Write-JsonAtomic"):powershell.index("function Set-ExtractionStage")]
    assert "UTF8Encoding($false)" in writer and "WriteAllText" in writer
    assert "Set-Content" not in writer
    assert "function Get-ZanikSha256" in powershell
    assert "[Security.Cryptography.SHA256]::Create()" in powershell
    assert "Get-FileHash -LiteralPath" not in powershell
    assert "$Resume -and (Test-Path -LiteralPath $PipelineWorkspace" in powershell
    assert "[string]$BaselineBundle" in powershell
    assert "--generation-provenance-file" in powershell
    assert "game launch and UnrealAssetScout extraction are skipped" in powershell
    assert "$Journal.preserveExistingLoader" in powershell
    assert "-NotePropertyName preserveExistingLoader" in powershell
    assert "$env:PATHEXT = '.COM;.EXE;.BAT;.CMD;" in powershell

print("windows asset pipeline tests passed")
