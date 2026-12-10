import hashlib, json, os, shutil, subprocess, sys, tempfile, zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOOL = ROOT / "tools/zanik_assets.py"
sys.path.insert(0, str(ROOT / "tools"))
from asset_filesystem import extended_path
REQUIRED = ("buildings/catalog.json", "buildings/catalog.tsv", "npc-catalog.json", "plan-items.tsv",
            "quest-catalog.json", "quest-runtime-catalog.tsv", "quest-step-locations.json",
            "recipe-unlocks.json", "recipe-runtime-catalog.tsv", "material-first-pickup-catalog.tsv",
            "player-activity-unlock-catalog.tsv", "resource-catalog.json",
            "resource-identities.tsv", "npc-identities.tsv", "world-map.jpg", "world-map-1024.jpg", "world-map-2048.jpg", "lodestone-icon.png",
            "nodestone-icon.png", "gravestone-icon.png", "region-discovery-icon.png", "Jancient-Regular.ttf",
            "skills/agility.png", "skills/artisan.png", "skills/attack.png", "skills/construction.png",
            "skills/cooking.png", "skills/farming.png", "skills/fishing.png", "skills/magic.png",
            "skills/mining.png", "skills/prayer.png", "skills/ranged.png", "skills/runecrafting.png",
            "skills/woodcutting.png",
            "quests/main-quest.png", "quests/side-quest.png")


def fake_jpeg(width, height):
    # Validation reads only the standard SOF0 dimensions; image decoding is not
    # required for these asset-tool tests.
    return (b"\xff\xd8\xff\xc0\x00\x11\x08" + height.to_bytes(2, "big") +
            width.to_bytes(2, "big") + b"\x03\x01\x11\x00\x02\x11\x00\x03\x11\x00\xff\xd9")

with tempfile.TemporaryDirectory() as name:
    root = Path(name); game = root / "game"; generated = game / "zanik-generated-web"; destination = root / "assets"
    paks = game / "RSDragonwilds/Content/Paks"; paks.mkdir(parents=True)
    (paks / "RSDragonwilds-LinuxServer.utoc").write_bytes(b"container")
    for item in REQUIRED:
        path = generated / item; path.parent.mkdir(parents=True, exist_ok=True)
        if item.startswith("world-map"):
            size = 1024 if "1024" in item else (2048 if "2048" in item else 4096)
            path.write_bytes(fake_jpeg(size, size))
        elif path.suffix == ".tsv":
            if item == "material-first-pickup-catalog.tsv":
                body = "ITEM_Log\tAsh Logs\t/assets/items/ITEM_Log.png\n"
                path.write_text(f"# schema=1 count=1 fingerprint={hashlib.sha256(body.encode()).hexdigest()}\n{body}")
                icon = generated / "items/ITEM_Log.png"; icon.parent.mkdir(parents=True, exist_ok=True); icon.write_bytes(b"png")
            elif item == "player-activity-unlock-catalog.tsv":
                body = "PerkV2_Attack_Test\tperk\tPerkV2_Attack_Test\tTest\t/assets/spells-and-perks/PerkV2_Attack_Test.png\tT_Test\tSKILL_Attack\t2\n"
                path.write_text(f"# schema=2 count=1 fingerprint={hashlib.sha256(body.encode()).hexdigest()}\n{body}")
                icon = generated / "spells-and-perks/PerkV2_Attack_Test.png"; icon.parent.mkdir(parents=True, exist_ok=True); icon.write_bytes(b"png")
            else:
                path.write_text("# schema=1\tid\n")
        else:
            shapes = {"buildings/catalog.json": ("pieces", 100), "npc-catalog.json": ("types", 10),
                      "quest-catalog.json": ("quests", 10), "quest-step-locations.json": ("quests", 10),
                      "recipe-unlocks.json": ("entries", 100), "resource-catalog.json": ("types", 5)}
            value = {}
            if item in shapes:
                key, count = shapes[item]; value[key] = [{"id": f"{key}-{index}"} for index in range(count)]
            if item == "quest-catalog.json":
                for index, quest in enumerate(value["quests"]):
                    quest["objectives"] = [f"Objective {index}"]
            if item == "quest-step-locations.json":
                for index, quest in enumerate(value["quests"]):
                    quest["steps"] = [{"key": f"step-{index}", "text": f"Objective {index}",
                                       "markers": [{"map": {"x": 0.5, "y": 0.5}}]}]
            if item in {"npc-catalog.json", "resource-catalog.json"}:
                value["nodes"] = [{"id": f"node-{index}", "x": 0.5, "y": 0.5} for index in range(10)]
            path.write_text(json.dumps(value) + "\n")
    first = root / "one.zip"; second = root / "two.zip"; env = dict(os.environ, SOURCE_DATE_EPOCH="1767225600")
    tool_lock = root / "tools.lock.json"
    tool_lock.write_text(json.dumps({"tools": {
        "python-embed-windows-x86_64": {"version": "3.12.10"},
        "unreal-asset-scout-windows-x86_64": {"version": "0.5.0"},
    }}))
    generation = root / "generation-state.json"
    generation.write_text(json.dumps({"schemaVersion": 1, "graphVersion": 1,
                                      "contracts": {"map-icons": "a" * 64},
                                      "outputDigests": {"map-icons": "b" * 64}}))
    subprocess.run([sys.executable, str(TOOL), "build", "--game-root", str(game), "--generated-root", str(generated),
                    "--output", str(first), "--tool-versions-file", str(tool_lock),
                    "--generation-provenance-file", str(generation)], check=True, env=env)
    subprocess.run([sys.executable, str(TOOL), "build", "--game-root", str(game), "--generated-root", str(generated),
                    "--output", str(second), "--tool-versions-file", str(tool_lock),
                    "--generation-provenance-file", str(generation)], check=True, env=env)
    assert hashlib.sha256(first.read_bytes()).digest() == hashlib.sha256(second.read_bytes()).digest()
    subprocess.run([sys.executable, str(TOOL), "validate", "--generated-root", str(generated)], check=True)
    invalid_activity = root / "invalid-activity"; shutil.copytree(generated, invalid_activity)
    material_path = invalid_activity / "material-first-pickup-catalog.tsv"
    material_path.write_text(material_path.read_text().replace("ITEM_Log", "ITEM_Other", 1))
    rejected_activity = subprocess.run(
        [sys.executable, str(TOOL), "validate", "--generated-root", str(invalid_activity)], capture_output=True)
    assert rejected_activity.returncode and b"fingerprint does not match" in rejected_activity.stderr
    missing_prayer = root / "missing-prayer"; shutil.copytree(generated, missing_prayer)
    (missing_prayer / "skills/prayer.png").unlink()
    rejected_prayer = subprocess.run(
        [sys.executable, str(TOOL), "validate", "--generated-root", str(missing_prayer)], capture_output=True)
    assert rejected_prayer.returncode and b"skills/prayer.png" in rejected_prayer.stderr
    empty_quests = root / "empty-quests"; shutil.copytree(generated, empty_quests)
    quest_catalog = json.loads((empty_quests / "quest-catalog.json").read_text())
    for quest in quest_catalog["quests"]: quest["objectives"] = []
    (empty_quests / "quest-catalog.json").write_text(json.dumps(quest_catalog))
    rejected_quests = subprocess.run([sys.executable, str(TOOL), "validate", "--generated-root", str(empty_quests)], capture_output=True)
    assert rejected_quests.returncode and b"quest-catalog.json:objectives=0" in rejected_quests.stderr
    wrong_map = root / "wrong-map"; shutil.copytree(generated, wrong_map)
    (wrong_map / "world-map.jpg").write_bytes(fake_jpeg(6144, 6144))
    rejected_map = subprocess.run([sys.executable, str(TOOL), "validate", "--generated-root", str(wrong_map)], capture_output=True)
    assert rejected_map.returncode and b"expected 4096x4096" in rejected_map.stderr
    wrong_lod = root / "wrong-map-lod"; shutil.copytree(generated, wrong_lod)
    (wrong_lod / "world-map-1024.jpg").write_bytes(fake_jpeg(2048, 2048))
    rejected_lod = subprocess.run([sys.executable, str(TOOL), "validate", "--generated-root", str(wrong_lod)], capture_output=True)
    assert rejected_lod.returncode and b"world-map-1024.jpg=2048x2048" in rejected_lod.stderr
    subprocess.run([sys.executable, str(TOOL), "validate", "--bundle", str(first)], check=True)
    with zipfile.ZipFile(first) as archive:
        bundled_manifest = json.loads(archive.read("asset-manifest.json"))
        assert {item.date_time for item in archive.infolist()} == {(2026, 1, 1, 0, 0, 0)}
    assert bundled_manifest["toolVersions"] == {
        "python-embed-windows-x86_64": "3.12.10",
        "unreal-asset-scout-windows-x86_64": "0.5.0",
    }
    assert bundled_manifest["extractionMode"] == "full"
    assert bundled_manifest["extractionRecipeSha256"] is None
    assert bundled_manifest["generationGraphVersion"] == 1
    assert bundled_manifest["generationGroups"] == {
        "map-icons": {"contractSha256": "a" * 64, "outputSha256": "b" * 64}}
    subprocess.run([sys.executable, str(TOOL), "install-bundle", "--bundle", str(first), "--destination", str(destination)], check=True)
    current = destination / "current"; manifest = json.loads((current / "asset-manifest.json").read_text())
    assert manifest["sourceKind"] == "linux-dedicated-server" and not manifest["missingRequired"]
    previous = current.resolve(); bad = root / "bad.zip"
    with zipfile.ZipFile(bad, "w") as archive: archive.writestr("../escape", "bad")
    failed = subprocess.run([sys.executable, str(TOOL), "install", "--bundle", str(bad), "--destination", str(destination)], capture_output=True)
    assert failed.returncode and current.resolve() == previous and not (root / "escape").exists()
    server_extract = subprocess.run([sys.executable, str(TOOL), "extract", "--game-root", str(game), "--output", str(root / "none"), "--source-kind", "server"], capture_output=True)
    assert server_extract.returncode == 4 and b"inventory-only" in server_extract.stdout

    profile = root / "profile.json"
    profile.write_text(json.dumps({"catalogProfile": {"version": "test", "catalogCounts": {"npc-catalog.json:types": 999}}}))
    incompatible = root / "incompatible.zip"
    subprocess.run([sys.executable, str(TOOL), "bundle", "--game-root", str(game), "--generated-root", str(generated),
                    "--output", str(incompatible), "--profile", str(profile),
                    "--extraction-mode", "incremental"], check=True, env=env)
    subprocess.run([sys.executable, str(TOOL), "validate", "--bundle", str(incompatible)], check=True)
    with zipfile.ZipFile(incompatible) as archive:
        incremental_manifest = json.loads(archive.read("asset-manifest.json"))
    assert incremental_manifest["extractionMode"] == "incremental"
    assert incremental_manifest["extractionRecipeSha256"] == hashlib.sha256(profile.read_bytes()).hexdigest()
    rejected_drift = subprocess.run([sys.executable, str(TOOL), "install-bundle", "--bundle", str(incompatible),
                                     "--destination", str(root / "drift-assets")], capture_output=True)
    assert rejected_drift.returncode and b"marked incompatible" in rejected_drift.stderr

    parts = root / "parts"
    subprocess.run([sys.executable, str(TOOL), "bundle-set", "--bundle", str(first), "--output-dir", str(parts), "--max-part-bytes", str(1024 * 1024)], check=True)
    with zipfile.ZipFile(next(parts.glob("part-*.zip"))) as archive:
        assert {item.date_time for item in archive.infolist()} == {(2026, 1, 1, 0, 0, 0)}
    set_destination = root / "set-assets"
    subprocess.run([sys.executable, str(TOOL), "install-bundle-set", "--index", str(parts / "bundle-index.json"), "--destination", str(set_destination)], check=True)
    full_hashes = {p.relative_to(current.resolve()).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest() for p in current.resolve().rglob("*") if p.is_file()}
    set_current = (set_destination / "current").resolve()
    set_hashes = {p.relative_to(set_current).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest() for p in set_current.rglob("*") if p.is_file()}
    assert full_hashes == set_hashes
    corrupt = next(parts.glob("part-*.zip")); corrupt.write_bytes(corrupt.read_bytes() + b"corrupt")
    rejected = subprocess.run([sys.executable, str(TOOL), "install-bundle-set", "--index", str(parts / "bundle-index.json"), "--destination", str(set_destination)], capture_output=True)
    assert rejected.returncode and (set_destination / "current").resolve() == set_current

    replacement_parts = root / "replacement-parts"
    replacement_parts.mkdir(); (replacement_parts / "old.txt").write_text("old")
    subprocess.run([sys.executable, str(TOOL), "bundle-set", "--bundle", str(first),
                    "--output-dir", str(replacement_parts), "--max-part-bytes", str(1024 * 1024),
                    "--replace"], check=True)
    assert (replacement_parts / "bundle-index.json").is_file() and not (replacement_parts / "old.txt").exists()

    work = root / "owned-work"; work.mkdir()
    (work / ".zanik-asset-work.json").write_text(
        json.dumps({"schemaVersion": 1, "owner": "Zanik asset extractor"}), encoding="utf-8-sig")
    nested = work / "nested"; nested.mkdir(); locked = nested / "readonly.txt"; locked.write_text("temporary")
    locked.chmod(0o400)
    deep = work.joinpath(*(["deep-" + "x" * 65] * 4))
    extended_path(deep).mkdir(parents=True)
    extended_path(deep / "retained.json").write_text("{}", encoding="utf-8")
    if os.name == "nt": assert len(str(deep / "retained.json")) >= 260
    subprocess.run([sys.executable, str(TOOL), "cleanup-work", "--work-root", str(work)], check=True)
    assert not work.exists()
    unowned = root / "unowned"; unowned.mkdir(); (unowned / "keep.txt").write_text("keep")
    refused_cleanup = subprocess.run([sys.executable, str(TOOL), "cleanup-work", "--work-root", str(unowned)],
                                     capture_output=True)
    assert refused_cleanup.returncode and (unowned / "keep.txt").is_file()
print("asset tool tests passed")
