param(
    [Parameter(Mandatory=$true)][string]$BaseUrl,
    [int]$TimeoutSeconds = 180,
    [ValidateSet('Candidate','Production')][string]$ValidationMode = 'Production'
)
$ErrorActionPreference='Stop'
function Get-HttpStatus([string]$Url) {
    try {
        return [int](Invoke-WebRequest $Url -UseBasicParsing -TimeoutSec 5).StatusCode
    } catch {
        if ($null -ne $_.Exception.Response) {
            return [int]$_.Exception.Response.StatusCode
        }
        throw
    }
}
$deadline=(Get-Date).AddSeconds($TimeoutSeconds)
$lastError='validation conditions not yet satisfied'
do {
    try {
        $pageOk=(Get-HttpStatus "$BaseUrl/") -eq 200
        $players=Invoke-RestMethod "$BaseUrl/api/players" -TimeoutSec 5
        $known=Invoke-RestMethod "$BaseUrl/api/known-players" -TimeoutSec 5
        $leaderboard=Invoke-RestMethod "$BaseUrl/api/kill-leaderboard" -TimeoutSec 5
        $kills=Invoke-RestMethod "$BaseUrl/api/kill-tracker-diagnostics" -TimeoutSec 5
        $mapOk=(Get-HttpStatus "$BaseUrl/map") -eq 200
        $mapPlayers=Invoke-RestMethod "$BaseUrl/api/map/players" -TimeoutSec 5
        $labels=Invoke-RestMethod "$BaseUrl/api/map/labels" -TimeoutSec 5
        $lodestones=Invoke-RestMethod "$BaseUrl/api/map/lodestones" -TimeoutSec 5
        $lodestoneDiagnostics=Invoke-RestMethod "$BaseUrl/api/lodestone-diagnostics" -TimeoutSec 5
        $nodestones=Invoke-RestMethod "$BaseUrl/api/map/nodestones" -TimeoutSec 5
        $nodestoneDiagnostics=Invoke-RestMethod "$BaseUrl/api/nodestone-diagnostics" -TimeoutSec 5
        $resourceCatalog=Invoke-RestMethod "$BaseUrl/api/map/resources/catalog" -TimeoutSec 20
        $resourceState=Invoke-RestMethod "$BaseUrl/api/map/resources/state" -TimeoutSec 5
        $resourceDiagnostics=Invoke-RestMethod "$BaseUrl/api/resource-diagnostics" -TimeoutSec 5
        $npcCatalog=Invoke-RestMethod "$BaseUrl/api/map/npcs/catalog" -TimeoutSec 20
        $npcState=Invoke-RestMethod "$BaseUrl/api/map/npcs/state" -TimeoutSec 5
        $npcDiagnostics=Invoke-RestMethod "$BaseUrl/api/diagnostics/npcs" -TimeoutSec 5
        $npcIconsOk=($npcCatalog.types|Where-Object {$_.icon}).Count -gt 0
        foreach($icon in @('T_Icon_Journal_Black_Knight_Warrior.png','T_Icon_Journal_Lesser_Blue_Dragon.png','T_Icon_Journal_Wise_Old_man.png')){
            $code=Get-HttpStatus "$BaseUrl/assets/npcs/$icon"
            if($code -ne 200){$npcIconsOk=$false;break}
        }
        $playerDiagnostics=Invoke-RestMethod "$BaseUrl/api/player-discovery-diagnostics" -TimeoutSec 5
        $playerRecipeDiagnostics=Invoke-RestMethod "$BaseUrl/api/player-recipe-diagnostics" -TimeoutSec 5
        $questCatalog=Invoke-RestMethod "$BaseUrl/api/quests/catalog" -TimeoutSec 5
        $questDiagnostics=Invoke-RestMethod "$BaseUrl/api/quest-tracker-diagnostics" -TimeoutSec 5
        $activityDiagnostics=Invoke-RestMethod "$BaseUrl/api/player-activity-diagnostics" -TimeoutSec 5
        $playerSkillDiagnostics=Invoke-RestMethod "$BaseUrl/api/diagnostics/player-skills" -TimeoutSec 5
        $planDiagnostics=Invoke-RestMethod "$BaseUrl/api/diagnostics/storage-plans" -TimeoutSec 5
        $update=Invoke-RestMethod "$BaseUrl/api/update-status" -TimeoutSec 5
        $adminDiagnostics=Invoke-RestMethod "$BaseUrl/api/admin-diagnostics" -TimeoutSec 5
        $storageModeOk=if($ValidationMode -eq 'Candidate'){
            ($update.adminStorageProductionCompatibility -eq -1 -and $update.adminStorageCandidateOverride -eq $true -and
             $adminDiagnostics.storageProductionCompatibility -eq -1 -and $adminDiagnostics.storageCandidateOverride -eq 1)
        }else{
            ($update.adminStorageProductionCompatibility -eq 1 -and $update.adminStorageCandidateOverride -eq $false -and
             $adminDiagnostics.storageProductionCompatibility -eq 1 -and $adminDiagnostics.storageCandidateOverride -eq 0)
        }
        $claimCode=Get-HttpStatus "$BaseUrl/admin/claim"
        $claimPageOk=$claimCode -eq 200
        $unauthorizedCode=Get-HttpStatus "$BaseUrl/api/admin/storage/catalog"
        $unlockIconsOk=$true
        foreach($icon in @('DA_Consumable_Vestige_Weapon_Club_Swingslash.png','DA_Consumable_Vestige_Weapon_Longbow_HunterStag.png','DA_Consumable_Vestige_Weapon_Staff_GrievingMoon.png','DA_Consumable_Vestige_Weapon_Staff_ToktzMejTal.png','DA_Consumable_Vestige_Weapon_Whip_Abysmal.png','DA_Consumabe_Mount_TerrorBird_02_04.png','DA_Consumabe_Mount_TerrorBird_02_02.png')){
            $code=Get-HttpStatus "$BaseUrl/assets/items/$icon"
            if($code -ne 200){$unlockIconsOk=$false;break}
        }
        if($pageOk -and $null -ne $players.count -and $null -ne $known.count -and
           $null -ne $leaderboard.players -and $mapOk -and
           $null -ne $mapPlayers.players -and $labels.labels.Count -gt 0 -and
           $lodestoneDiagnostics.compatibility -eq 1 -and $null -ne $lodestones.lodestones -and
           $nodestoneDiagnostics.compatibility -eq 1 -and $null -ne $nodestones.nodestones -and
           $resourceCatalog.nodes.Count -gt 0 -and $null -ne $resourceState.states -and
           $resourceDiagnostics.compatibility -eq 1 -and $playerDiagnostics.gameStateValid -eq 1 -and
           $playerRecipeDiagnostics.compatibility -eq 1 -and $playerRecipeDiagnostics.catalogCompatibility -eq 1 -and
           $playerRecipeDiagnostics.progressLayoutCompatibility -eq 1 -and $playerRecipeDiagnostics.queryCompatibility -eq 1 -and
           $playerRecipeDiagnostics.catalogEntries -eq 1967 -and
           $playerRecipeDiagnostics.catalogEntries -eq $playerRecipeDiagnostics.resolvedEntries -and
           $questCatalog.quests.Count -eq 47 -and $questDiagnostics.compatibility -eq 1 -and
           $questDiagnostics.catalogCompatibility -eq 1 -and $questDiagnostics.componentCompatibility -eq 1 -and
           $questDiagnostics.queryCompatibility -eq 1 -and $questDiagnostics.catalogEntries -eq $questDiagnostics.resolvedEntries -and
           $questDiagnostics.maximumQueryMicroseconds -le 1000 -and $questDiagnostics.slowQueries -eq 0 -and
           $activityDiagnostics.coreCompatibility -eq 1 -and
           $activityDiagnostics.recipeUnlockedCompatibility -eq 1 -and
           $activityDiagnostics.questStartedCompatibility -eq 1 -and $activityDiagnostics.questProgressedCompatibility -eq 1 -and $activityDiagnostics.questCompletedCompatibility -eq 1 -and
           $activityDiagnostics.regionCompatibility -eq 1 -and $activityDiagnostics.materialCompatibility -eq 1 -and
           $activityDiagnostics.perkCompatibility -eq 1 -and $activityDiagnostics.spellCompatibility -eq 1 -and
           $activityDiagnostics.materialCatalogEntries -eq 460 -and
           $activityDiagnostics.resolvedMaterialEntries -eq 460 -and
           ($activityDiagnostics.perkCatalogEntries + $activityDiagnostics.spellCatalogEntries) -eq 234 -and
           $activityDiagnostics.resolvedUnlockEntries -eq 234 -and
           ($players.count -eq 0 -or ($activityDiagnostics.skillLevelCompatibility -eq 1 -and $activityDiagnostics.deathCompatibility -eq 1 -and $activityDiagnostics.compatibility -eq 1)) -and
           ($update.featureStates.adminActivityTesting -eq 'disabled' -or
             ($update.adminActivityTestCompatibility -eq 1 -and $update.adminActivityTestCheatCompatibility -eq 1 -and
              $update.adminActivityTestPersistenceCompatibility -eq 1 -and $update.adminActivityTestRegionCompatibility -eq 1 -and
              $update.adminActivityTestRegionReplicationCompatibility -eq 1 -and $update.adminActivityTestRegionReplicationWakeFailures -eq 0 -and
              $update.adminActivityTestRegionPropertyDirtyCompatibility -eq 1 -and $update.adminActivityTestRegionPropertyDirtyFailures -eq 0 -and
              $update.adminActivityTestRegionCatalogEntries -eq 33 -and $update.adminActivityTestResolvedRegionCatalogEntries -eq 33)) -and
           $playerSkillDiagnostics.iconCompatibility -eq 1 -and $playerSkillDiagnostics.iconAssets -eq 13 -and $playerSkillDiagnostics.missingIconAssets -eq 0 -and
           $planDiagnostics.compatibility -eq 1 -and $planDiagnostics.items -eq 141 -and
           ($players.count -eq 0 -or ($playerRecipeDiagnostics.snapshots -gt 0 -and $playerRecipeDiagnostics.scansCompleted -gt 0)) -and
           $npcCatalog.nodes.Count -gt 0 -and $npcState.states.Count -eq $npcCatalog.nodes.Count -and $npcIconsOk -and
           $npcDiagnostics.catalogCompatibility -eq 1 -and $npcDiagnostics.registryCompatibility -eq 1 -and
           $npcDiagnostics.identityCompatibility -eq 1 -and $npcDiagnostics.transformCompatibility -eq 1 -and
           $npcDiagnostics.lifecycleCompatibility -eq 1 -and $npcDiagnostics.respawnCompatibility -eq 1 -and
           $npcDiagnostics.dungeonExclusionCompatibility -eq 1 -and $npcDiagnostics.completedScans -gt 0 -and
           $npcDiagnostics.iconCompatibility -eq 1 -and $npcDiagnostics.missingIconAssets -eq 0 -and $update.npcIconCompatibility -eq 1 -and
           $npcDiagnostics.maximumSliceMicroseconds -gt 0 -and $npcDiagnostics.maximumSliceMicroseconds -le 10000 -and
           $npcDiagnostics.lastGenerationWorkMicroseconds -gt 0 -and
           $npcDiagnostics.lastFinalizationMicroseconds -gt 0 -and
           $npcDiagnostics.lastDutyCycleBasisPoints -ge 0 -and $npcDiagnostics.lastDutyCycleBasisPoints -le 10000 -and
           $npcDiagnostics.idleMilliseconds -ge 250 -and
           ($players.count -eq 0 -or ($playerDiagnostics.spawnedPawns -ge $players.count -and $playerDiagnostics.worldLocations -ge $players.count -and $kills.regionCompatibility -eq 1)) -and
           $kills.hookCompatibility -eq 1 -and $adminDiagnostics.authorizationStorage -eq 1 -and $adminDiagnostics.consoleCommandCompatibility -eq 1 -and
           $adminDiagnostics.teleportCompatibility -eq 1 -and $adminDiagnostics.teleportGroundTraceCompatibility -eq 1 -and $adminDiagnostics.storageTeleportPipelineCompatibility -eq 1 -and
           $adminDiagnostics.storageCompatibility -eq 1 -and $adminDiagnostics.storageDispatcherCompatibility -eq 1 -and $adminDiagnostics.storageMutationCompatibility -eq 1 -and
           $adminDiagnostics.storageBatchCompatibility -eq 1 -and $adminDiagnostics.storageOrganizationCompatibility -eq 1 -and $adminDiagnostics.storageRenameCompatibility -eq 1 -and
           $adminDiagnostics.storageOwnershipCompatibility -eq 1 -and
           $adminDiagnostics.storageRemovalTrackingCompatibility -eq 1 -and $adminDiagnostics.storageCatalogCompatibility -eq 1 -and $adminDiagnostics.storageUnlockCatalogCompatibility -eq 1 -and $unlockIconsOk -and
           $update.adminBuildingTaxonomyCompatibility -eq 1 -and $update.adminBuildingRequirementsCompatibility -eq 1 -and
           $update.adminBuildingIconsCompatibility -eq 1 -and $update.adminCraftingRecipeCompatibility -eq 1 -and
           $update.adminBuildingExpectedPieces -eq 1142 -and $update.adminBuildingResolvedPieces -eq 1142 -and
           $update.adminBuildingUnavailablePieces -eq 0 -and $update.adminBuildingReferences -eq 1159 -and
           $adminDiagnostics.gravestoneCompatibility -eq 1 -and $adminDiagnostics.gravestoneInventoryCompatibility -eq 1 -and $adminDiagnostics.gravestoneRegistryCompatibility -eq 1 -and
           $adminDiagnostics.gravestoneStreamingCompatibility -eq 1 -and $adminDiagnostics.gravestoneRespawnCaptureCompatibility -eq 0 -and $adminDiagnostics.gravestonePersistenceCompatibility -eq 1 -and
           $update.website -eq $true -and $update.playerSkillIconCompatibility -eq 1 -and $update.playerSkillIconAssets -eq 13 -and $update.playerSkillMissingIconAssets -eq 0 -and $update.adminStoragePlanCatalogCompatibility -eq 1 -and $update.adminStoragePlanCatalogItems -eq 141 -and $update.adminAuthorizationStorage -eq $true -and $update.adminConsoleCompatibility -eq 1 -and
           $update.adminTeleportCompatibility -eq 1 -and $update.adminStorageCompatibility -eq 1 -and $update.adminGravestoneCompatibility -eq 1 -and
           $update.adminStorageAutofillCompatibility -eq 1 -and $update.adminStorageAutofillNormalizationCompatibility -eq 1 -and
           $update.adminStorageAutofillDestructionCompatibility -eq 1 -and $update.adminStorageAutofillDestructionDrops -eq 0 -and $update.adminStorageAutofillDestructionFailures -eq 0 -and
           $update.adminStorageAutofillPersistenceCompatibility -eq 1 -and $update.adminStorageAutofillRpcCaptureCompatibility -eq 1 -and
           $update.adminStorageAutofillBuildingCaptureCompatibility -eq 1 -and $update.adminStorageAutofillBuildingCaptureDrops -eq 0 -and
           ($update.featureStates.adminPlayerSettings -eq 'disabled' -or
             ($update.adminPlayerSettingsPersistenceCompatibility -eq 1 -and $update.adminFreeBuildingValidationCompatibility -eq 1 -and
              $update.adminFreeBuildingClientDifficultyCompatibility -eq 1 -and
              $update.adminFreeBuildingAttributionDrops -eq 0 -and $update.adminFreeBuildingClientOverrideFailures -eq 0 -and
              $update.adminFreeBuildingPlacementSlowCalls -eq 0)) -and
           $update.adminStorageAutofillReplicationWakeCompatibility -eq 1 -and $update.adminStorageAutofillNormalizationFailures -eq 0 -and
           $update.adminStorageOwnershipCompatibility -eq 1 -and $update.adminStorageOwnershipFailures -eq 0 -and
           $update.adminStorageCircuitBreakers -eq 0 -and
           $storageModeOk -and $claimPageOk -and $unauthorizedCode -eq 401 -and $update.mapProjectionCompatibility -eq $true){
            $livePlayerCheck=if($players.count -eq 0){'pending-no-online-player'}else{'passed'}
            [pscustomobject]@{validationMode=$ValidationMode;website='ok';onlinePlayers=$players.count;knownPlayers=$known.count;livePlayerCheck=$livePlayerCheck;recentActivityCompatibility=$activityDiagnostics.compatibility;recentActivitySkillLevelCompatibility=$activityDiagnostics.skillLevelCompatibility;recentActivityDeathCompatibility=$activityDiagnostics.deathCompatibility;recentActivityUnlockCatalogEntries=($activityDiagnostics.perkCatalogEntries + $activityDiagnostics.spellCatalogEntries);recentActivityResolvedUnlockEntries=$activityDiagnostics.resolvedUnlockEntries;playerDataCompatibility=$update.playerDataCompatibility;killHookCompatibility=$kills.hookCompatibility;regionCompatibility=$kills.regionCompatibility;mapProjectionCompatibility=$update.mapProjectionCompatibility;mapLabels=$labels.labels.Count;lodestones=$lodestones.lodestones.Count;lodestoneCompatibility=$lodestoneDiagnostics.compatibility;nodestones=$nodestones.nodestones.Count;nodestoneCompatibility=$nodestoneDiagnostics.compatibility;resourceCatalogNodes=$resourceCatalog.nodes.Count;resourceCompatibility=$resourceDiagnostics.compatibility;npcCatalogNodes=$npcCatalog.nodes.Count;npcIcons=$npcIconsOk;npcLiveNodes=$npcDiagnostics.matchedLiveNodes;npcCatalogCompatibility=$npcDiagnostics.catalogCompatibility;npcRuntimeCompatibility=$npcDiagnostics.registryCompatibility;npcLifecycleCompatibility=$npcDiagnostics.lifecycleCompatibility;npcCompletedScans=$npcDiagnostics.completedScans;npcLastScanMilliseconds=$npcDiagnostics.lastScanMilliseconds;npcMaximumSliceMicroseconds=$npcDiagnostics.maximumSliceMicroseconds;npcGenerationWorkMicroseconds=$npcDiagnostics.lastGenerationWorkMicroseconds;npcFinalizationMicroseconds=$npcDiagnostics.lastFinalizationMicroseconds;npcLiveRefreshMicroseconds=$npcDiagnostics.lastLiveRefreshMicroseconds;npcDutyCycleBasisPoints=$npcDiagnostics.lastDutyCycleBasisPoints;npcClassCacheHits=$npcDiagnostics.classCacheHits;npcClassCacheMisses=$npcDiagnostics.classCacheMisses;npcInvalidObjectSlots=$npcDiagnostics.invalidObjectSlots;npcChangedObjectSlots=$npcDiagnostics.changedObjectSlots;npcIdleMilliseconds=$npcDiagnostics.idleMilliseconds;adminAuthorizationCompatibility=$adminDiagnostics.authorizationStorage;adminConsoleCompatibility=$adminDiagnostics.consoleCommandCompatibility;adminTeleportCompatibility=$adminDiagnostics.teleportCompatibility;adminTeleportGroundTraceCompatibility=$adminDiagnostics.teleportGroundTraceCompatibility;storageCompatibility=$adminDiagnostics.storageCompatibility;storageMutationCompatibility=$adminDiagnostics.storageMutationCompatibility;storageBatchCompatibility=$adminDiagnostics.storageBatchCompatibility;storageRenameCompatibility=$adminDiagnostics.storageRenameCompatibility;storageOwnershipCompatibility=$adminDiagnostics.storageOwnershipCompatibility;storageOwnershipTransfers=$adminDiagnostics.storageOwnershipTransfers;storageOwnershipTransferFailures=$adminDiagnostics.storageOwnershipTransferFailures;storageOwnershipSnapshotMigrations=$adminDiagnostics.storageOwnershipSnapshotMigrations;storageUnlockCatalogCompatibility=$adminDiagnostics.storageUnlockCatalogCompatibility;buildingPieces=$adminDiagnostics.resolvedBuildingPieces;buildingReferences=$adminDiagnostics.buildingReferences;unlockIcons=$unlockIconsOk;gravestoneCompatibility=$adminDiagnostics.gravestoneCompatibility;gravestonePersistenceCompatibility=$adminDiagnostics.gravestonePersistenceCompatibility;freeBuildingFeatureState=$update.featureStates.adminPlayerSettings;freeBuildingValidationCompatibility=$update.adminFreeBuildingValidationCompatibility;freeBuildingClientDifficultyCompatibility=$update.adminFreeBuildingClientDifficultyCompatibility;freeBuildingPlacementCalls=$update.adminFreeBuildingPlacementCalls;freeBuildingPlacementAttributed=$update.adminFreeBuildingPlacementAttributed;freeBuildingPlacementForces=$update.adminFreeBuildingPlacementForces;freeBuildingPlacementMaximumMicroseconds=$update.adminFreeBuildingPlacementMaximumMicroseconds;freeBuildingPlacementSlowCalls=$update.adminFreeBuildingPlacementSlowCalls;freeBuildingAttributionDrops=$update.adminFreeBuildingAttributionDrops;freeBuildingClientOverrideFailures=$update.adminFreeBuildingClientOverrideFailures;update=$update.updater}|ConvertTo-Json -Depth 8
            exit 0
        }
        $lastError='one or more compatibility conditions were false'
    } catch {$lastError="line $($_.InvocationInfo.ScriptLineNumber): $($_.Exception.Message)"}
    Start-Sleep 3
} while((Get-Date)-lt$deadline)
throw "Development validation did not pass within $TimeoutSeconds seconds. Last result: $lastError"
