from pathlib import Path

root = Path(__file__).resolve().parents[1]
player_recipes = (root / "src/engine/player_recipes.cpp").read_text()
npcs = (root / "src/engine/npcs.cpp").read_text()
storage = (root / "src/engine/admin_storage.cpp").read_text()
validator = (root / "deploy/validate-dev-update.ps1").read_text()

assert 'ValidateQueryLayout(recipeQuery,"RecipeData")' in player_recipes
assert 'ValidateQueryLayout(buildingQuery,"BuildingData")' in player_recipes
assert 'input==0&&result==8' in player_recipes
assert '# zanik-npc-identities' in npcs
assert 'catalog.size()==expected' in npcs
assert 'ValidateTransformLayout()' in npcs
assert 'Offsets::Actor_RootComponent' in npcs and 'Offsets::SceneComp_RelativeLocation' in npcs
assert 'Mem::SafeRead(actor+Offsets::Actor_RootComponent,root)' in npcs
assert 'Mem::SafeRead(root+Offsets::SceneComp_RelativeLocation,location)' in npcs
assert 'confirmedRoot!=root' in npcs
assert 'value.schema==1&&fingerprintValid' in storage
for check in ('adminBuildingExpectedPieces -eq 1142', 'adminBuildingResolvedPieces -eq 1142',
              'adminBuildingUnavailablePieces -eq 0', 'adminBuildingReferences -eq 1159'):
    assert check in validator

print("recipe/NPC/building compatibility coverage: ok")
