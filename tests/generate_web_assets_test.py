#!/usr/bin/env python3
"""Verify player skill artwork selection without requiring game assets."""

import json
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import generate_web_assets as generator  # noqa: E402


with tempfile.TemporaryDirectory(prefix="zanik-web-assets-") as temporary:
    root = Path(temporary)
    json_root = root / "json"
    textures = root / "textures"
    fonts = root / "fonts"
    web = root / "web"
    for directory in (json_root, textures, fonts):
        directory.mkdir(parents=True)

    for skill in generator.SKILLS:
        (textures / f"T_Icon_SkillTree_{skill}.png").write_bytes(b"skill-tree:" + skill.encode())
        (textures / f"T_Icon_Tag_Skill_{skill}.png").write_bytes(b"tag-skill:" + skill.encode())
    (textures / "T_WorldMap_Landmass.png").write_bytes(b"map")
    (textures / "T_Icon_Lodestone.png").write_bytes(b"wrong-building-icon")
    lodestone_map_icon = (textures / "batch-01" / generator.LODESTONE_MAP_ICON_PACKAGE).with_suffix(".png")
    lodestone_map_icon.parent.mkdir(parents=True)
    lodestone_map_icon.write_bytes(b"correct-map-icon")
    region_discovery_icon = (textures / "batch-01" / generator.REGION_DISCOVERY_ICON_PACKAGE).with_suffix(".png")
    region_discovery_icon.parent.mkdir(parents=True, exist_ok=True)
    region_discovery_icon.write_bytes(b"selected-places-icon")
    (textures / "T_Arrows_Bone.png").write_bytes(b"fang-arrow")
    (textures / "T_Icon_Cactus_Steak_Raw.png").write_bytes(b"cactus")
    (textures / "T_Icon_SM_Terro_bird_02_02.png").write_bytes(b"mount")
    (textures / "T_Skill_Attack_Spell_Tempestshield.png").write_bytes(b"tempest-shield")
    (textures / "T_PrayerIcon_Normal_Vigor.png").write_bytes(b"prayer-vigor")
    primary_quest = (textures / "batch-01" / generator.PRIMARY_QUEST_ICON_PACKAGE).with_suffix(".png")
    secondary_quest = (textures / "batch-01" / generator.SECONDARY_QUEST_ICON_PACKAGE).with_suffix(".png")
    primary_quest.parent.mkdir(parents=True, exist_ok=True)
    primary_quest.write_bytes(b"primary-quest")
    secondary_quest.write_bytes(b"secondary-quest")
    (json_root / "ammo.json").write_text(json.dumps([
        {
            "Name": "ITEM_Ammo_Arrows_Bone_Bodkin", "Type": "RangedAmmoData",
            "Properties": {"Icon": {"AssetPathName": "/Game/UI/T_Arrows_Bone.T_Arrows_Bone"}},
        },
        {
            "Name": "ITEM_Ammo_Arrows_Bone_Poison", "Type": "RangedAmmoData",
            "Properties": {"Icon": {"AssetPathName": "/Game/UI/T_Arrows_Bone.T_Arrows_Bone"}},
        },
    ]), encoding="utf-8")
    (json_root / "tempest.json").write_text(json.dumps([{
        "Name": "PerkV2_Attack_TempestShield", "Type": "SkillPerkData",
        "Properties": {"SkillPerkImage": {
            "AssetPathName": "/Game/UI/T_Skill_Attack_Spell_Tempestshield.T_Skill_Attack_Spell_Tempestshield",
        }},
    }]), encoding="utf-8")
    (json_root / "prayer.json").write_text(json.dumps([{
        "Name": "PerkV2_Prayer_Vigor", "Type": "SkillPerkData",
        "Properties": {"SkillPerkImage": {
            "AssetPathName": "/Prayer/UI/T_PrayerIcon_Locked_Vigor.T_PrayerIcon_Locked_Vigor",
        }},
    }]), encoding="utf-8")
    (json_root / "mount.json").write_text(json.dumps([{
        "Name": "DA_Consumabe_Mount_TerrorBird_02_02", "Type": "ConsumableMountUnlocker",
        "Properties": {"Icon": {
            "AssetPathName": "/Game/UI/T_Icon_SM_Terro_bird_02_02.T_Icon_SM_Terro_bird_02_02",
        }},
    }]), encoding="utf-8")
    (web / "resource-catalog.json").parent.mkdir(parents=True, exist_ok=True)
    (web / "resource-catalog.json").write_text(json.dumps({
        "types": [{"id": "barrel-cactus", "name": "Barrel Cactus"}],
    }), encoding="utf-8")
    (web / "resource-identities.tsv").write_text(
        "# stateKey\topaqueId\ttypeId\trespawnProfile\ticonAsset\n"
        "state\tid\tbarrel-cactus\tprofile\tT_Icon_Cactus_Steak_Raw\n",
        encoding="utf-8",
    )

    generator.convert_map = lambda _source, destination, _size=generator.MAP_SIZE: destination.write_bytes(b"jpeg")
    generator.extract_font = lambda _root, destination: destination.write_bytes(b"font")
    sys.argv = [
        "generate_web_assets.py",
        "--json-root", str(json_root),
        "--texture-root", str(textures),
        "--font-root", str(fonts),
        "--web-root", str(web),
    ]
    assert generator.main() == 0
    for skill in generator.SKILLS:
        assert (web / "skills" / f"{skill}.png").read_bytes() == b"tag-skill:" + skill.encode()
    assert (web / "items" / "ITEM_Ammo_Arrows_Bone_Bodkin.png").read_bytes() == b"fang-arrow"
    assert (web / "items" / "ITEM_Ammo_Arrows_Bone_Poison.png").read_bytes() == b"fang-arrow"
    assert (web / "items" / "DA_Consumabe_Mount_TerrorBird_02_02.png").read_bytes() == b"mount"
    assert (web / "resources" / "barrel-cactus.png").read_bytes() == b"cactus"
    assert (web / "spells-and-perks" / "PerkV2_Attack_TempestShield.png").read_bytes() == b"tempest-shield"
    assert (web / "spells-and-perks" / "PerkV2_Prayer_Vigor.png").read_bytes() == b"prayer-vigor"
    assert (web / "lodestone-icon.png").read_bytes() == b"correct-map-icon"
    assert (web / "nodestone-icon.png").read_bytes() == generator.NODESTONE_MAP_ICON.read_bytes()
    assert (web / "world-map.jpg").read_bytes() == b"jpeg"
    assert (web / "world-map-1024.jpg").read_bytes() == b"jpeg"
    assert (web / "world-map-2048.jpg").read_bytes() == b"jpeg"
    assert (web / "region-discovery-icon.png").read_bytes() == b"selected-places-icon"
    assert (web / "quests/main-quest.png").read_bytes() == b"primary-quest"
    assert (web / "quests/side-quest.png").read_bytes() == b"secondary-quest"
    assert not (web / "quests/clipboard-icon.png").exists()
    assert not (web / "quests/objective-arrow-icon.png").exists()

    # A fixed-map-artwork refresh must not rewrite unrelated generated groups.
    sentinel = web / "npc-catalog.json"; sentinel.write_bytes(b"unchanged-catalog")
    prior_skill = (web / "skills/attack.png").read_bytes()
    sys.argv = [
        "generate_web_assets.py",
        "--json-root", str(json_root),
        "--texture-root", str(textures),
        "--font-root", str(fonts),
        "--web-root", str(web),
        "--group", "map-icons",
    ]
    assert generator.main() == 0
    assert sentinel.read_bytes() == b"unchanged-catalog"
    assert (web / "skills/attack.png").read_bytes() == prior_skill
    assert (web / "nodestone-icon.png").read_bytes() == generator.NODESTONE_MAP_ICON.read_bytes()

print("web asset selection tests passed")
