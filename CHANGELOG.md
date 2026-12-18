# Changelog

All notable changes to Zanik are documented here.

## [0.2.104] - 2026-12-17

### Changed

- Review Dragonwilds dedicated-server build 27442398 and Windows-client build 27443598 across native compatibility, Recent Activity, managed updates, and generated website assets.
- Refresh the licensed-client asset profile to recipe 27. The new client retains all 5,306 generated asset paths and the reviewed building, item, material, perk, spell, quest, recipe, NPC, resource, and world-map catalog counts.

### Fixed

- Update build-specific storage, gravestone, resource, teleport, region, and activity-testing offsets with static signatures and fail-closed runtime gates.
- Protect both executable pages when a native building-validation hook crosses a page boundary, and select the reviewed gravestone registry signature for this build.
- Verify the game-time provider ABI used for resource respawn timing and reject altered signatures.
- Make Zanik Manager reconcile an ambiguous panel power timeout against the actual server state before retrying, so a completed start is not replayed.
- Rebind the recipe-26 asset export checkpoint to recipe 27 only when the retained game inputs and every export fingerprint still match.
- Keep authenticated per-player inventory diagnostics separate from public update-status fields in compatibility reports.
- Report NPC respawn-timer compatibility as pending until its authoritative world actor streams in, with its own update-status gate.
- Remove free building's full Unreal registry and name-pool scans from the game-thread login path, add bounded client-refresh retry and timing diagnostics, and count total frame hitches including Zanik work.
- Use a worker-published online-player snapshot for storage autofill and player recipe tracking, avoiding a full player rediscovery and blocking target lock during game-thread dispatch.
- Read the authoritative NPC respawn-timer map through its reviewed native layout when Linux reflection omits the property, and require a known spawn GUID and clock-bounded deadline before reporting timers.
- Keep online players listed on the live map during temporary position-projection gaps, safely fall back from an invalid dungeon entrance to the pawn position, and expose projection diagnostics for live compatibility checks.
- Bound recipe, quest, and Recent Activity player-component and catalog discovery to short worker slices during login and initialization; remove executable hashing from player lookups and defer free-building refresh when its validated worker cache is not ready.

## [0.2.103] - 2026-12-11

### Changed

- Include the corrected server payload in Zanik Manager for managed installation and recovery.

### Fixed

- Recheck the quest component's live identity, class, and virtual dispatch target before each quest-state or objective query. Abort a scan when its player or component changes, preventing an invalid component call from crashing the game server.
- Bind cached quest components to the current controller, pawn, and player state, and expose skipped unsafe queries in quest diagnostics.

## [0.2.102] - 2026-12-11

### Changed

- Review Dragonwilds dedicated-server build 27267061 and Windows-client build 27268064 across native compatibility, Recent Activity, generated website assets, and the managed development update workflow.
- Refresh the licensed-client asset profile for four new festive building unlock recipes, bringing recipe and building routes to 1,967 while retaining the reviewed material, perk, spell, quest, region, map, and building catalogs.
- Preserve prior recipe fingerprints in the Windows asset tools so recipe unlock history survives a fresh extraction after a game update.

### Fixed

- Update build-specific storage, gravestone, resource, teleport, activity-testing, and map offsets with exact static signatures, then promote storage after Candidate-mode development validation and authenticated diagnostics pass.
- Make Zanik Manager and the extractor hash mixed-case game container names in the same order, allowing verified asset workspaces to resume and current bundles to pass the independent game-content contract.
- Migrate a recipe-25 export checkpoint to recipe 26 only when every retained export and content fingerprint still matches.

## [0.2.101] - 2026-12-10

### Changed

- Ship the expanded Recent Activity region catalog and testing-lab validation through Zanik Manager's exact embedded server payload; generated website assets and Manager lifecycle behavior are unchanged.

### Fixed

- Record discoveries of Southern Disgleiried and Northern Disgleiried in Recent Activity using their authoritative expanded-bitmap region IDs.
- Persist and reconcile the expanded 64-bit region bitmap so a Disgleiried discovery missed by the previous 32-bit activity baseline is recovered once without replaying older region events.
- Add both Disgleiried regions to the administrator Recent Activity testing laboratory, and require all 33 authoritative names and IDs to match one unambiguous live map-region object layout before reset or retrigger operations are available.
- Reset expanded-bitmap regions without constructing an unrelated cheat manager, preventing a server crash before the native region reset path runs, and accept the reviewed 64-bit region ID range for Southern and Northern Disgleiried.
- Treat an immediate post-reset region rediscovery as a completed Recent Activity test, show that result in the Testing Lab, and allow a fresh preparation instead of returning a misleading authoritative-scan readiness error.

## [0.2.100] - 2026-12-10

### Changed

- Promote first-pickup material and perk/spell metadata into independently generated, fingerprinted website-asset groups, while retaining matching server-payload fallbacks.
- Require current-build coverage for all 460 first-pickup materials, 234 perk/spell unlocks, 1,963 recipe and building routes, 47 quests, and all ten Recent Activity event contracts during development validation.
- Add the extracted Prayer skill icon to player Overview skill cards and require the complete 13-icon skill set in asset and runtime validation.
- Ship the synchronized fallback catalogs and updated licensed-client extraction workflow through Zanik Manager's exact embedded payload.

### Fixed

- Prevent background player-location polling from passing default or stale dungeon, region, map-label, or enemy `FText` values to Unreal's display-string inspector; invalid shared text data now fails closed and copied strings use fault-contained reads instead of crashing the server.
- Record Big Bones and the other current-update materials in Recent Activity by replacing the stale 393-entry first-pickup catalog with the complete 460-entry licensed-client catalog.
- Keep generated activity catalogs synchronized with future licensed-client asset refreshes so new materials, perks, spells, recipes, building pieces, quests, and their artwork fail closed when coverage drifts.
- Stream full recipe/building-route generation and safely resume legacy extraction journals that predate content fingerprints, avoiding embedded-Python memory exhaustion without bypassing retained-export validation.

## [0.2.99] - 2026-12-09

### Fixed

- Restore per-character free building for the current game build by force-completing an attributed piece through the authoritative placed callback after normal placement validation succeeds, while retaining ordinary stability, shelter, ownership, and permission rules.
- Fail current-build compatibility analysis unless the spawn path sets completion before the exact placed callback and both the placed-callback and force-completion ABIs remain hook-safe.
- Report the administrator player-settings feature in `featureStates` and expose placement-completion counters and timing diagnostics.
- Reconcile stale game-update status in memory when the live Steam app manifest agrees with Manager-verified installation metadata or the canonical launcher's current-build observation.
- Preserve Manager-recorded game-build metadata across ordinary Zanik payload installs and repairs.
- Ship the corrected native runtime and compatibility inventory through Zanik Manager's exact embedded server payload; generated website assets and Manager lifecycle behavior are unchanged.

## [0.2.98] - 2026-12-09

### Changed

- Ship the corrected online-presence and Recent Activity runtime through Zanik Manager's exact embedded server payload; generated website assets and Manager lifecycle behavior are unchanged.

### Fixed

- Restore live online status after the current game update by resolving the current display-name component and record layout, while retaining an already-known character's persisted name when its GUID and pawn remain authoritative and preserving offline inventory access.
- Record recipe and building unlocks introduced by a reviewed catalog transition instead of silently rebasing every character when the catalog fingerprint changes.
- Reconcile matching persisted recipe snapshots at startup so unlocks suppressed before this fix appear once in Recent Activity, while rejecting stale catalogs, unknown transitions, regressions, and duplicate display groups.
- Recover the current update's missed Prayer potions, medium wall, barricades, steep roofs, textile storage, and Undead Oil activity entries without replaying older unlocks.

## [0.2.97] - 2026-12-08

### Fixed

- Make the unsupported-build maintenance checker accept GitHub's minified latest-release response and follow the release-asset redirect before validating `release-manifest.json`, so it can correctly report an available compatible stable release.
- Cover the public response shape and required redirect handling in the compatible-release checker regression test.
- Ship the corrected server payload through Zanik Manager so managed updates replace the broken maintenance checker.

## [0.2.96] - 2026-12-08

### Changed

- Restore native and operational compatibility with Dragonwilds dedicated-server build `27119874`, including reviewed runtime globals, object layouts, world access, region discovery, storage destruction, resources, teleportation, gravestones, and all ten Recent Activity contracts.
- Advance licensed-client extraction to recipe 24 and client build `27123512`, validating and atomically activating the complete 5,299-file generated website bundle with 1,142 building pieces, 33,115 resource nodes, 3,042 NPC nodes, 1,963 recipe routes, 754 quest markers, and refreshed Prayer content.
- Regenerate the complete 234-entry perk and spell catalog, including the new Prayer progression and the moved Bark to Bones unlock, and enforce its current fingerprint in runtime and release validation.
- Promote the reviewed executable fingerprint only after exact analyzer verification, managed game update and payload deployment, fail-closed Candidate-mode validation, authenticated diagnostics, candidate-marker removal, and a second Production-mode deployment and validation on the authorized development target.
- Bind cached generated-asset reuse to the licensed client's content-container inventory so changed `.pak`, `.ucas`, or `.utoc` inputs cannot silently reuse a stale bundle.
- Ship the reviewed server payload, compatibility inventory, and extraction contract through Zanik Manager's exact embedded payload so managed installs and game updates carry the promoted runtime and asset tooling.

### Fixed

- Relocate the updated storage EndPlay relative call safely inside the managed destruction trampoline, preserving the original control flow before Zanik captures a disappearing storage.
- Resolve current quest destinations and Roving Elves steps through type-checked world actors, including the updated Prayer content, without accepting ambiguous or stale object matches.
- Preserve recipe catalog coverage when a current route has no map-region metadata instead of dropping that otherwise valid unlock route.
- Update building catalog validation for the current 1,142-piece, 1,159-reference, and 74-section contract.

## [0.2.95] - 2026-11-25

### Added

- Add an off-by-default administrator setting for free building on individual characters, with durable restricted persistence and authenticated controls on each character's Settings page.
- Bypass building-material validation, donation requirements, completion requirements, and material consumption only for the enabled character while preserving placement, stability, shelter, ownership, and permission rules for everyone.

### Changed

- Replicate an owner-only building-material cost override so an enabled character's build menu accurately shows available pieces without changing the world's difficulty or another character's client state.
- Extend exact-build compatibility analysis, runtime diagnostics, production validation, and automated coverage for the free-building native hooks, persistence, attribution, replication, and safe-failure boundaries.
- Ship the updated native runtime and website UI through Zanik Manager's exact embedded server payload; Manager lifecycle behavior and generated website assets are unchanged.

### Fixed

- Refresh an already-open build menu after free building changes so its pieces dim or undim immediately, using the game's silent loaded-state reconciliation path without displaying an empty “NEW STRUCTURE UNLOCKED!” notification.

## [0.2.94] - 2026-11-23

### Changed

- Ship the updated native runtime, website UI, and compatibility inventory through Zanik Manager's exact embedded server payload; Manager lifecycle behavior and generated website assets are unchanged.

### Fixed

- Add desktop and opt-in compact touch dragging within every Inventory-section grid, including hotbar, equipment, Personal Chest, Rune pouch, and Ammunition pouch, with the storage grid's drag delay, scroll protection, optimistic queue, slot validation, and rollback behavior.
- Prevent full-window inventory and storage dialogs from scrolling the page behind them at either scroll boundary on desktop and compact layouts.
- Mark hand-held inventory items with the game's brown equipped border and change their Inventory action to a duplicate-safe Unequip without decorating the separate Equipment grid.
- Leave the held-left equipment cell empty when a two-handed item mirrors the exact held-right item, while preserving distinct shields and other left-hand equipment.
- Equip weapons, shields, tools, fishing rods, torches, and every other hand-held item through the game's non-owning loadout reference instead of moving it out of the inventory, preventing false rejection errors and duplicate-item loss.
- Correct Add Item and item-tooltip categories for audited weapons, armour, tools, ammunition, resources, quest items, seeds, plans, currencies, tomes, weapon enhancements, and reward packs—including the resource form of Fire Oil as a weapon enhancement—while retaining unusual, unused, raid-pack, throwable Fire Oil, and explicitly expired items in Miscellaneous.
- Add an explicit clear-search control to Add Item searches for character inventories and storages.
- Show the existing compact bottom item-information panel for inventory-grid, Add Item search, and catalog selections, and clear stale inventory or storage grid selections when Item Actions or Add Item interactions begin.
- Clear inventory-family grid selections when clicking blank card space or an empty slot, while preserving selection during interactive control use and explicit multi-selection gestures.
- Let Inventory and Personal Chest Move → Storages fall back to an explicit, capacity-labeled storage picker when none of the character's storages already contains the selected item, while retaining automatic matching-stack placement when available; custom storage names retain the established highlighted treatment.
- Add Equipment Move actions for Personal Chest and explicit storage destinations, including held weapons and tools whose authoritative item remains in the backpack.
- Add Inventory and Personal Chest Withdraw dialogs with searchable aggregate ownership totals, exact quantity movement, and a browser-remembered option to prioritize Personal Chest sources when withdrawing to Inventory.
- Unequip held-right weapons and tools or held-left shields through the game's non-owning loadout removal path while proving the backing inventory and duplicate counts remain unchanged.
- Keep Inventory and Personal Chest action ordering identical on desktop and mobile, including Withdraw after Move and before Equip on long-press menus.

## [0.2.93] - 2026-11-21

### Changed

- Allow administrators to configure whole-container and selected-slot autofill from durable cached inventory, hotbar, personal chest, rune pouch, and ammunition pouch snapshots while a character is offline, without enabling any other offline mutation.
- Keep offline inventory cards visibly dimmed while exposing only their autofill checkbox, selection, and Autofill or Disable autofill actions.
- Ship the updated native runtime and compatibility inventory through Zanik Manager's exact embedded server payload; Manager behavior and generated website assets are unchanged.

### Fixed

- Create Power 9 masterwork equipment whose released native ascension ladder stops below Power 8 by validating and applying the same authoritative replicated upgrade-count state used by imported equipment, with exact readback and rollback.
- Preserve the cached inventory snapshot's original capture time when autofill is configured offline, so the resulting template accurately records the source data's age.

## [0.2.92] - 2026-11-21

### Added

- Preserve the exact effective power level and other item-instance state when administrators copy upgraded masterwork equipment in character inventories or placed storages.
- Add styled power-level selection to contextual Add and Add item workflows for eligible masterwork weapons and armour, including exact Power 9 creation for the native third-upgrade state supported by imported equipment.

### Changed

- Persist masterwork eligibility, base power, and effective power in durable offline inventory snapshots, and dim unavailable offline inventory cards more clearly.
- Extend the reviewed compatibility contract with exact item-copy, masterwork eligibility, native upgrade, replicated upgrade-count, and masterwork refresh ABIs across all supported game builds.
- Ship the updated native runtime and compatibility inventory through Zanik Manager's exact embedded server payload; Manager behavior and generated website assets are unchanged.

### Fixed

- Hide masterwork power controls until eligible equipment is selected, populate every supported choice, and prevent ordinary materials and consumables from displaying irrelevant power labels.
- Resolve compatibility-table FText functions by named columns so newly appended compatibility fields cannot redirect quest cleanup during player login.
- Allow requested Power 9 equipment to cross the released ascension-core catalog's Power 8 boundary using the same bounded replicated state retained by native saves, with exact readback and rollback on failure.

## [0.2.91] - 2026-11-20

### Added

- Add administrator Personal Chest viewing and online mutation support with durable offline display snapshots, slot-level autofill snapshots, and the same item actions available for the character backpack.
- Add inventory Deposit and Deposit to personal chest actions that fill matching stacks before using empty slots in eligible destinations, while excluding hotbar and autofill-protected backpack slots.
- Add single- and multi-selection Move actions between the backpack and Personal Chest, plus matching-stack moves from either container into owned storages.

### Changed

- Keep priority autofill work active across bounded one-action jobs until every distinct eligible item deficit from the triggering mutation has settled, improving multi-material building refills without bypassing game-thread limits.
- Extend player-inventory persistence, diagnostics, compatibility reporting, and offline rendering to include the Personal Chest as an independently validated container.
- Ship the updated native runtime and compatibility inventory through Zanik Manager's exact embedded server payload; Manager behavior and generated website assets are unchanged.

### Fixed

- Clear the tracked quest in the player overview when its active quest completes instead of retaining an unavailable current objective.
- Preserve partially deposited remainder items and allow a new destination stack only inside a storage or Personal Chest that already contains the same item.

## [0.2.90] - 2026-11-20

### Added

- Add administrator views and online-only mutation controls for character inventories, hotbars, equipment, rune pouches, and ammunition pouches, while retaining durable read-only snapshots for offline characters.
- Add persistent autofill snapshots for character inventories, hotbars, rune pouches, and ammunition pouches with immediate native mutation capture, slot-level status indicators, and the same foreign-item protection used for placed storage.
- Add keyboard-driven item selection and quantity submission, contextual single- and multi-stack Take actions, and batched withdrawal support across the storage and character-inventory interfaces.
- Add filtering for every diagnostics spike-analysis alert family, live per-type counts, and compact alert copy actions that preserve the current selection during page polling.

### Changed

- Refill matching autofill stacks only when their quantity falls below the saved target, preserving legitimate quantities above the snapshot in both placed storage and character inventories.
- Unify the global Zanik header typography and fixed logo geometry across page families, tighten desktop and mobile controls, and simplify the logged-out mobile navigation surface.
- Distinguish the hotbar from the backpack grid, complete the equipment layout with shield and amulet support, and route incompatible equipment additions to the appropriate character inventory.
- Ship the updated native runtime and compatibility inventory through Zanik Manager's exact embedded server payload; Manager behavior and generated website assets are unchanged.

### Fixed

- Preserve UTF-8 storage names submitted by the website and reject naming only for storage types the game itself does not allow to retain a name.
- Restore character inventory autofill after moves, consumption, empty-slot transitions, reconnects, and restarts without overwriting foreign items or duplicating held-slot equipment.
- Keep diagnostics filter counts current without replacing an open dropdown during the two-second polling cycle.

## [0.2.89] - 2026-11-18

### Changed

- Restore native and operational compatibility with Dragonwilds dedicated-server build `26670300`, including reviewed runtime globals, storage, gravestone, resource, teleport, object-layout, dispatcher, and administrator activity-test contracts.
- Advance licensed-client extraction to recipe 21 and client build `26658295`, validating the complete 4,513-file generated website bundle and its unchanged catalog coverage before atomic development activation.
- Promote the reviewed executable fingerprint only after exact analyzer verification, managed candidate deployment, fail-closed candidate validation, and a second production-mode deployment and validation on the development server.
- Update Zanik Manager's embedded server payload, compatibility inventory, and extraction contract so managed installs and game updates carry the exact reviewed runtime and asset tooling.

### Fixed

- Migrate linked-inventory membership during a storage ownership transfer by temporarily unlinking the container, authoritatively changing its owner, and restoring its linked state with exact readback and rollback coverage.
- Keep the storage transfer action visible for eligible authenticated administrators and move any existing autofill snapshot to the recipient-derived storage identity without leaving the container linked to its former owner.
- Make administrator Recent Activity test initialization retry-safe after catalog discovery is initially pending, and resolve renamed catalog objects through type-checked, ambiguity-rejecting canonical names.
- Bind storage stack-size mutation to the reviewed `SetStackSize` entry point instead of the nearby stack-count query on the updated game build.

## [0.2.88] - 2026-11-18

### Added

- Add authenticated website transfer of an individual storage to another known character, including authoritative native owner readback and automatic migration of any autofill snapshot to the recipient-derived storage ID.
- Add an off-by-default authenticated recent-activity test laboratory for selected online test characters, with explicit destructive confirmation, bounded native triggers, persistence coordination, and diagnostics for all ten activity types.

### Changed

- Split Recent Activity health into independent per-event compatibility gates and strengthen authoritative health, skill, region, quest-objective, perk, and spell discovery contracts across the runtime, analyzer, API, and UI.
- Extend the reviewed unlock catalog with skill and level requirements and keep quest objective keys in the private runtime catalog so test preparation can target exact native records without publishing game-derived data.
- Ship the reviewed native runtime and compatibility inventory through Zanik Manager's exact embedded server payload; the independently versioned generated website asset contract remains unchanged.

### Fixed

- Allow the authenticated storage-transfer action to temporarily open a placed container's native ownership-change gate, restore it immediately after the authoritative setter, and retain precise failure details after rollback.
- Delete a storage's durable autofill snapshot after authoritative in-game destruction, cancelling pending refills and preventing a replacement at the same location from inheriting the destroyed container's template.
- Refresh the authoritative revealed-region component after character save or reload instead of retaining a still-live but stale object.

## [0.2.87] - 2026-11-14

### Added

- Add responsive mobile layouts for the known-players and individual-player pages, including eight-column storage and gravestone grids, compact portrait and landscape actions, 100-entry recipe pagination, non-dragging mobile maps, and touch-friendly long-press storage menus.
- Capture linked-storage consumption from both partial and completed building actions through exact reviewed native implementation hooks, with independent compatibility, drop, inventory, and end-to-end latency diagnostics.

### Changed

- Give queued storage autofill work one bounded action on the next game tick ahead of background dispatcher rotation, restoring linked-building materials in approximately one server tick without increasing the per-frame native-work budget.
- Keep installed-app same-origin navigation inside the standalone window and apply the shared safe-area and browser-surface behavior across player pages while leaving external links under normal browser control.
- Ship the reviewed native hooks, compatibility inventory, and player-page runtime through Zanik Manager's exact server payload; generated website assets remain unchanged.

### Fixed

- Restore whole-stack autofill quantities after linked building consumption rebalances or clamps matching controlled stacks, retaining exact final readback as the fail-closed boundary.
- Prevent iOS and Android selection, drag, and callout UI from competing with storage long-press actions; consume a mobile dismissal tap so it cannot activate controls beneath the menu.
- Restore desktop click-away dismissal for storage context menus without consuming the underlying desktop pointer action.
- Keep player-page maps from intercepting mobile scrolling and normalize compact-landscape map and section typography.

## [0.2.86] - 2026-11-13

### Changed

- Add fail-closed WSL research-copy preflight for the independently versioned dedicated-server and Windows-client builds, explicit candidate versus production live-validation modes, and durable task plus Manager lifecycle phase timings.
- Make the native Zanik Manager updater wait for the requested process and every running executable inside the portable installation before swapping, requiring two clear scans and failing without renaming or terminating anything on timeout.

### Fixed

- Restore storage snapshot autofill after a native add creates a temporary stack while its snapshotted destination remains partially occupied, merging only the required quantity into that matching slot before exact per-slot normalization.
- Expose the autofill normalization subfeature as its own fail-closed compatibility gate and failure counter, and require it in the machine-readable capability report so future game updates cannot report autofill compatible after this path fails.
- Update Zanik Manager's embedded server payload and compatibility inventory with the reviewed autofill normalization fix; generated website assets are unchanged.

## [0.2.85] - 2026-11-12

### Changed

- Restore native and operational compatibility with Dragonwilds dedicated-server build `26574459`, including updated runtime globals, storage, gravestone, resource, teleport, and dispatcher entry points plus exact analyzer coverage for the generated full-stack and split-stack withdrawal RPC parameter layouts.
- Advance the licensed-client website extraction contract to recipe 20 and client build `26574764`, validating and atomically activating the complete 4,513-file generated bundle without catalog drift or missing assets.
- Promote the reviewed game fingerprint from the development-only storage gate after managed development deployment, strict live diagnostics, production-only analyzer validation, and independent negative signature tests.
- Update Zanik Manager's embedded server payload and compatibility metadata so managed installs and game updates carry the exact reviewed runtime.

### Fixed

- Keep instant storage autofill withdrawal capture armed when the updated Linux server strips reflected RPC parameter metadata by binding the fallback layout to the exact reviewed executable and complete generated-wrapper instruction prefixes.
- Select the reviewed build's correct display-text implementation for gravestone item rendering instead of falling back to an older ABI.

## [0.2.84] - 2026-11-12

### Added

- Let administrators select one or multiple storage stacks and use the context menu to add only those live slots to an existing autofill snapshot or remove only those slots, automatically enabling the storage snapshot when adding the first entries and disabling it after removing the last entry.
- Disable the Autofill context action for mixed enabled and non-enabled selections, with pointer and keyboard-accessible guidance explaining how to make a uniform selection.

### Changed

- Place the contextual Autofill or Disable autofill action directly below Organize and above Delete, keeping mutation and destructive actions in a predictable order.
- Ship selective autofill through Zanik Manager's verified server payload while preserving the existing persistence format, saved templates, feature configuration, and generated website-asset contract.

## [0.2.83] - 2026-11-12

### Added

- Add an off-by-default administrator storage-autofill capability that captures each occupied slot's item and quantity, persists templates across restarts, restores exact saved stacks, and never overwrites or removes an unexpected item occupying a snapshotted slot.
- Expose the storage-autofill gate through Zanik Manager's schema-driven server configuration while preserving existing installations and saved templates through managed payload updates.
- Mark exact snapshot matches in the authenticated player storage grid with teal restore badges and protected foreign replacements with amber warning badges; pointer and keyboard tooltips explain each state and show the item and quantity expected in that slot.
- Publish focused autofill persistence, withdrawal-capture, queue-latency, targeted-refresh, normalization, protection, and replication-wake diagnostics through the compatibility inventory and runtime status APIs.

### Changed

- Show same-day and previous-day player activity as “Today at” and “Yesterday at” on both the known-players page and individual player pages while retaining the existing localized date and time for older activity.
- Prioritize identity-verified storage reconciliation directly from authoritative full-stack and split-stack withdrawal RPCs, reread only the affected chest, and wake dormant storage replication after a successful refill; the independent 500-millisecond reconciliation remains as a fail-safe.

### Fixed

- Complete autofill additions and exact per-slot normalization in one bounded game-thread transaction so native stack consolidation is corrected before the updated storage state is published.
- Preserve matching stacks placed in slots that were empty when snapshotted at their pre-refill quantities, while continuing to protect any different item occupying a saved slot.

## [0.2.82] - 2026-11-10

### Fixed

- Promote storage mutation and naming on the reviewed current and previous Dragonwilds builds out of the development-only performance-candidate gate, so an enabled production server can mutate and rename storage after the same native, timing, and rollback validation already used on development.
- Make the compatibility analyzer expose a release-blocking storage production-promotion check, publish production-versus-candidate status through runtime diagnostics, and require that status in capability reports and development validation so a reviewed build cannot be released while silently dependent on a development override.
- Ship the corrected server payload through Zanik Manager; Manager behavior and generated website-asset contracts are unchanged.

## [0.2.81] - 2026-11-10

### Changed

- Restore native and operational compatibility with Dragonwilds dedicated-server build `26419371`, including updated runtime globals, storage and gravestone entry points, resource lifecycle helpers, analyzer signatures, capability inventory, and fail-closed runtime gates.
- Advance the licensed-client website extraction contract to recipe 19 and client build `26420214`, refreshing the complete NPC, resource, quest, recipe, building, map, and artwork catalogs while retaining incremental extraction and atomic activation.
- Give recipe artwork opaque public filenames backed by a versioned runtime-catalog history so recipe icons remain stable without exposing private internal identifiers.
- Establish shared safe-area, dynamic visual-viewport, responsive-mode, coarse-pointer, and 44-pixel touch-target contracts; add compact top and bottom navigation with a shared More surface; begin the map's mobile composition with one coordinated toolbar, exclusive portrait bottom sheets and short-landscape side sheets, consistent SVG controls, reduced-motion handling, and safe-rectangle marker focusing that preserves zoom while cycling destinations.
- Complete the map's compact detail composition with focus-restoring close controls, expandable secondary details, portrait sheets, short-landscape side sheets, orientation-safe map state, and 44-pixel interactive targets; make representative site layouts tolerate 150% UI scaling without page-level horizontal overflow.
- Move the compact Players and Map finder launchers directly above bottom navigation, hide the competing launcher while either sheet is open, retain map controls beside open sheets, and reduce map-local launchers, tabs, fields, selectors, chips, quest rows, cycling buttons, and zoom controls to a dedicated 75%-size compact density.
- Replace the live map's crowded secondary header with a tabbed Resources, NPCs, and Quest Steps finder, wrapping selection chips, and a dedicated map-display popover; move UI scaling and the active administrator logout control into the shared site header so they work consistently across every page, while keeping quest groups expanded when their last selected objective is cleared.
- Tighten the map finder's width, add dedicated clear controls to each search field, and list each region's alphabetized main-story quests before its side quests.
- Advance the website-asset recipe so the shared quest-step destination catalog excludes two inaccessible Dowdun Reach deer placements from Dragon Slayer on both the public map and player pages.
- Synchronize the shared UI-size preference across already-open Zanik tabs so changing it on one page immediately resizes the others without a reload.
- Tighten the compact map finder tabs and match quest-marker detail typography to the quest-step list; advertise every page as the same installable home-screen web app with standalone display mode, authored icons, full-site scope, and a home-page launch URL.
- Route supported admin claim links into the installed Zanik app and add a secure five-minute single-use copy/paste handoff for iPhone, whose Safari and Home Screen app sessions are isolated; anonymous compact navigation now exposes an Admin login entry for completing that handoff inside the app.
- Reduce zoomed-out mobile map work with 1024-, 2048-, and 4096-pixel map-image levels, a matching zoom-aware region-label canvas, and simplified low-detail marker shadows while preserving the map's 4096-coordinate geometry and exact marker placement; advance the website-asset recipe with a world-map-only incremental migration.
- Cache static map images, icons, fonts, and finder catalogs with browser validators; preload compact map detail and lazy-load the large Resource, NPC, and Quest catalogs only when their active tab or saved selections require them.

### Fixed

- Validate the building-removal hook against exactly the complete instructions replaced by its trampoline, avoiding a false incompatibility when an untouched following call moves between game builds.
- Include mount-unlock item subclasses in generated website artwork so storage unlock catalogs retain their required mount icons after incremental asset regeneration.
- Use PowerShell-native HTTP status checks in development validation so noninteractive Manager-driven runs do not depend on an external curl process.
- Smooth mobile world-map panning and pinching by coalescing pointer updates to one compositor transform per animation frame, caching viewport dimensions during gestures, and flushing the final frame without changing marker coordinates or hit behavior.
- Rebase the remaining touch pointer when a two-finger map pinch becomes a one-finger pan, preventing the map from jumping to a distant location when one finger lifts slightly before the other.
- Prevent iOS from terminating the map web app during a drag by keeping image decoding and label-canvas allocation out of active gestures, deferring visual-detail changes until the map is idle, and capping compact devices at the 2048-pixel image and label tier.
- Stop forcing the complete 4096-pixel map stage into a GPU compositor surface; mobile Safari could exhaust its graphics budget during ordinary panning even with a lower-resolution map image, making the texture disappear before the installed web app entered a repeated reload failure.
- Render the compact/mobile map on a 1024-pixel CSS surface while retaining marker overlays in their original 4096-coordinate plane through quarter-scale layout, preventing WebKit from rasterizing an oversized moving surface without changing marker placement, hit testing, focusing, or tooltip anchors.
- Cap compact manual pinch and button zoom at the same 18-times level used by mobile marker focusing, preventing repeated gestures from expanding the small-phone map to a 12,000-pixel visual span.
- Restore sharp compact marker artwork by removing quarter-scale CSS `zoom` from complete overlay planes, and render region labels as resolution-independent SVG text without restoring the crash-prone 4096-pixel mobile canvas.
- Prevent background renders and unused catalog/state requests from repeatedly postponing the compact map's 2048-pixel upgrade when a visitor begins zooming before the page finishes its initial load.
- Keep compact region labels sharp and visually stable both during and after mobile pan and pinch gestures by replacing Safari's inconsistently cached SVG with independent two-times-resolution screen-space text; zoom now scales each already-shaped label as a small unit instead of repeatedly re-hinting and morphing its font and outline at fractional sizes.
- Preserve full-quality compact resource icons while removing their per-marker CSS drop shadows at every zoom tier, avoiding hundreds of simultaneous WebKit filter surfaces when dense resource types fill the middle-zoom viewport.
- Preserve compact NPC classification and runtime-state colors with inexpensive radial marker glows while removing per-image filter chains and no-icon box shadows, reducing dense NPC drag cost without lowering icon quality or changing marker interactions.
- Keep a selected quest-step tooltip anchored to its marker during animated map focusing, and keep it open while its previous and next controls move between multiple destinations.
- Let map dragging begin over non-interactive quest-tooltip content, while preserving the tooltip's previous and next marker buttons, and release the hidden search-clear button's reserved padding so the empty Quest Steps placeholder is no longer truncated.
- Preserve the open map detail, selected destination, center, and relative zoom when mobile orientation or visible browser height changes, and prevent compact Diagnostics cards, headings, and pagination from widening the page at large UI scales.
- Keep compact map launcher labels readable without truncation, reserve a useful portion of the map above open sheets on iPhone SE-sized viewports, and prevent Finder sheets from colliding with zoom or display controls.
- Let touch swipes scroll an open quest-marker detail sheet without dismissing it or starting a map drag, while retaining mouse dragging through non-interactive tooltip content.
- Keep compact Finder and Online Players headers anchored above their sole scrolling list, eliminating the narrow quest-text bleed above the tabs; let their header handles resize the sheet with a slow drag or close it with a full or fast downward swipe while preserving tap-to-close.
- Restore native vertical touch panning inside the compact Finder and Online Players lists after separating their fixed drag headers from their scrolling content.
- Give compact Finder and Online Players content an explicit top-and-bottom-bounded scroll viewport instead of relying on flex sizing inside Safari's native details element.
- Tighten the short-landscape bottom navigator around its labels and anchor the compact map-settings popover to open left of its gear button in both orientations instead of covering the Finder launcher.
- Reduce repeated quest-destination previous and next controls in both Finder rows and marker details, and restore explicit desktop sizing and centering for the map control SVG icons.
- Anchor the Finder title, opaque tab boundary, and sole list scroller in short landscape as well as portrait, and normalize every compact map-control row gap to the existing gear-to-zoom spacing.
- Add a compact Back action to mobile quest-marker details that restores the Quest Steps Finder, and reduce the separate detail close button so it no longer dominates the card.
- Remove the redundant swipe indicator from mobile quest details so their top row contains only Back and close controls.
- Tighten portrait bottom navigation to a normal touch row plus the device safe area, and mask the sticky Finder tabs above their visible border so scrolled text cannot bleed through the landscape seam.
- Remove swipe handles from fixed-height landscape map modals and reclaim their unused handle space with a tighter title row.
- Distinguish absent optional server locations from real empty folders in Zanik Manager's Files tab: missing release-upload and incoming-asset roots now appear as disabled “Not present” entries, genuine listing failures appear as “Unavailable,” and one top-level discovery request avoids probing each nonexistent path.
- Slim server releases and installations to operational files by excluding the repository README, changelog, and documentation tree while retaining required legal notices; identify IEarnSolo as the copyright holder for Zanik's MIT-licensed original work and preserve RSDWServerAPI's MIT attribution separately; also restore the standalone installer's omitted version file, runtime activity catalogs, and asset filesystem helper.
- Sanitize public documentation, examples, research instructions, and validation reports so they retain reproducible compatibility evidence without exposing operator-specific server identifiers, character identities, local paths, GitLab infrastructure, or exact recovery locations; add automated tracked-file privacy and credential-shape checks.

## [0.2.80] - 2026-11-10

### Reserved

- Reserve immutable tag `v0.2.80` after its pre-publication tag-verification job encountered a stale reusable CI remote-tracking ref; no packages or releases were published, the verification fetch is corrected in `0.2.81`, and the complete `0.2.80` candidate changes ship in `0.2.81`.

## [0.2.79] - 2026-11-03

### Fixed

- Keep Zanik Manager's passive server refreshes single-flight and bounded: file indexing now coalesces invalidations behind one worker per server, stale generations cannot continue alongside replacements, manual and automatic Doctor runs do not overlap, and background file, game-update, installation, asset, configuration, and health checks no longer inherit operation-wide infinite Pterodactyl retries.

## [0.2.78] - 2026-11-03

### Fixed

- Prevent Zanik Manager's advisory post-update checks and pending server-report polls from trapping completed Zanik, website-asset, or Dragonwilds update operations in the operation-wide 60-second Pterodactyl retry loop when Wings reports a not-yet-created result file as HTTP 500; transient validation failures now produce a clear retry-later warning, and future retry messages identify the sanitized request category that failed.
- Stop the Admin Sessions page from rebuilding its player dropdown every two seconds; session data now refreshes only on explicit page actions or when returning to the tab, while preserving the selected player.
- Verify large server-payload files through Pterodactyl's signed download route so development and full-install staging cannot fail on Wings' file-editor size limit.

## [0.2.77] - 2026-11-03

### Changed

- Bind Zanik Manager replacement-mode Dragonwilds updates to one verified operation ID across the expected build, Manager journal, recovery manifest, launcher hash, request, result, and transient cleanup; make wrapper update permissions conditional on whether `AUTO_UPDATE` must change.
- Bound optional backup-manifest probes to one request so Wings' missing-file HTTP 500 response cannot trap Manager retention cleanup in an endless retry loop.
- Retire the obsolete automatic deep-analysis bootstrap so end-user game updates can only use the Manager-owned maintenance-first lifecycle, and document game, Manager, server-payload, and website-asset freshness as independent contracts.
- Derive native runtime, persistence, generated-asset, save, logging, and research paths from the selected server root so self-hosted installations are no longer coupled to Pterodactyl's `/home/container` layout.
- Update the public distribution contract for Manager's Windows role, root-relative lifecycle paths, shared read-only diagnostics infrastructure, independently validated embedded payloads, and candidate-specific ignored evidence.
- Persist learned gravestone item metadata under `zanik-data` with restrictive permissions instead of mutating the atomically activated website-asset tree, while retaining the generated catalog as its migration seed.
- Unified Pterodactyl panel and node retry handling for temporary connection failures and HTTP 500, 502, 503, 504, and 522 responses while retaining bounded missing-directory detection and explicit cancellation.
- Locked the reserved automatic-compost feature off in configuration parsing, the Manager UI, and the native runtime until its implementation and safety evidence are complete.
- Attribute slow Zanik game-thread work to its feature, exact operation, origin, and initiating player when the authoritative event or website request supplies one, with bounded dropped-trace accounting and explicit attribution gaps instead of guesses.
- Attribute in-game item moves and removals to the initiating player by timing Dragonwilds' native inventory calls, deferring player and storage/gravestone resolution through a fixed non-blocking queue, and measuring Zanik's capture overhead separately.
- Keep gravestone compatibility available after the native inventory observer arms by sharing its already-validated original move/remove trampolines instead of revalidating Zanik's patched entry points as if they were a game update.
- Diagnose network latency with per-player ping and jitter histories, a ten-second login grace period, three-sample sustained-alert confirmation, and correlated Linux interface traffic, drop, and error counters collected off the game thread.
- Split new-gravestone persistence into a fixed-size, one-raw-slot-per-tick capture and service-thread metadata enrichment, keeping item names, localized text, stack-size calls, icon construction, and snapshot allocation off the game thread.
- Harden releases around immutable annotated tags contained in GitLab `main`, exact validated pipeline artifacts, seven-day development artifact retention, synchronized GitLab/GitHub release-note corrections, explicit reserved-version recovery, and independent Manager, server, asset, and game compatibility contracts.
- Use the game’s selected gold Knowledge → Places journal icon for region-discovery activity, including existing saved discoveries, and advance the website extraction recipe with a map-icon-only incremental migration.
- Coordinate recipe, quest, activity, storage, gravestone, and custom-name work through one rotating game-thread dispatcher, and defer kill, resource, quest, logging, teleport-capture, and gravestone metadata processing to bounded worker queues.
- Maintain a machine-readable per-capability compatibility inventory and generate fail-closed JSON plus derived Markdown reports with exact game, payload, and asset provenance.
- Separate Manager preservation and migration coverage from native, payload, and website-asset compatibility instead of copying untouched persistent secrets into every routine update backup.

### Fixed

- Hardened the master runtime gate so persisted master-off configuration cannot be overridden back on, inherited preloads are removed from the official-server bypass, direct library preloads remain inert while disabled, and wrapper plus replacement lifecycle tests prove preservation and reversible re-enabling.
- Distinguish Zanik-added game-thread timings from original Dragonwilds/native operations throughout Spike Analysis, apply Zanik's critical thresholds only to Zanik work, and measure gravestone observer overhead separately from the game's own registration and removal functions.
- Replace ambiguous “uncaptured route” web spikes with explicit receive-timeout, client-disconnect, malformed-request, receive-error, or non-blocking attribution-contention reasons; preserve the matching slow route when performance history is compacted and explain when a slow asset is more consistent with the client/network path without claiming certainty.
- Stop normal connection warm-up ping values from appearing as network incidents immediately after a player joins.
- Count every successfully finalized gravestone capture in diagnostics, including captures whose durable snapshot is unchanged.
- Show a retired gravestone as soon as retirement is recorded, without waiting for its already-removed Unreal actor to disappear from the object registry; the stale actor remains excluded from Active results.
- Persist and display whether a newly retired gravestone was claimed in game, claimed from the website, or deleted from the website; older records retain their original historical reason.
- Queue a post-mutation gravestone refresh behind any already-running two-second poll, so an immediate Active-to-Retired transition cannot be discarded by an overlapping stale request.
- Stage claim-all, populated-grave deletion, and retired-item copies as one native inventory mutation per eligible game tick; prepare item resolution and capacity batches on the service worker, and rebuild detailed grave snapshots outside the game thread.
- Fix individual website gravestone claims targeting a duplicate restored runtime actor: bounded grave resolution now completes before any restore fallback, duplicate live representations collapse to one registry identity, player/grave inventory discovery is prepared off the game thread, and successful moves verify that the source stack actually changed.
- Prevent the first newly created gravestone after restart from hashing the full game executable on the game thread, remove obsolete native gravestone research dumps, and keep authoritative registration/removal capture fixed-size and non-blocking.
- Preserve gravestone claim, delete, retirement, and retired-item copy behavior while changing its request and empty-grave queues to safe deferred retries instead of blocking the game thread.
- Refresh the global header's online-player count through the shared two-second polling scheduler so joins and disconnects appear without a full page refresh.
- Restore authoritative region-discovery activity by following only newly appended dedicated-server `LogMapRegions` reveal records, matching the logged controller to a live player, and persisting each region immediately without retroactive backfill or repeated whole-object registry scans.
- Persist captured Home teleport destinations in the protected server data store so player home cards and rune-free admin teleports survive restarts.
- Make the Home teleport card respond to its own width, preserving readable text in narrow layouts and placing the teleport button directly beneath the map in wide layouts.
- Show the gravestone map marker on death entries in Recent Activity.
- Restore near-live website updates through one shared two-second browser scheduler that pauses hidden tabs, prevents overlapping requests, and staggers work instead of letting each feature maintain an unrelated timer.
- Refresh already-discovered storage inventories and gravestones directly every two seconds without walking the global Unreal object registry; retain lifecycle hooks and an infrequent 30-second discovery fallback for newly created or missed objects.
- Keep the Overview active-quest map destination synchronized through the shared polling scheduler instead of limiting destination refreshes to the Quests tab.
- Keep the player online-session duration advancing on one wall-clock-aligned local timer instead of letting two-second server refreshes compete with and visually bunch its updates.
- Stop unchanged Recent Activity refreshes from rebuilding their DOM or temporarily disabling pagination controls, eliminating two-second button and icon flicker while still updating relative times.
- Validate the exact complete `UObject::ProcessEvent` instruction range used by tracked-quest capture in both static analysis and runtime installation, with real altered-byte and truncated-signature negative tests.
- Report home-location persistence, quest objective/tracked-state, native inventory attribution, and player-ping compatibility independently through update status and detailed diagnostics; reject malformed home records and expose durable-write or permission failures.

## [0.2.76] - 2026-10-31

### Added

- Add a Home teleport card to player Overview pages with the authoritative bed destination, a mini-map using the existing Home Teleport artwork, and an admin-only rune-free teleport control.
- Validate the exact native bed-respawn accessor and its reflected web-runtime contract during game-update analysis so Home teleport fails closed after incompatible game updates.
- Split player gravestones into Active and Retired tabs. Preserve claimed and deleted gravestone snapshots with their retirement reason and time; pre-retirement legacy snapshots are intentionally hidden.
- Allow administrators to restore a copy of one item or every item from a retired gravestone into the owner or linked administrator inventory without removing the retired record.
- Add named-storage interface-gate, server-caller, and argument-order validation to the compatibility analyzer, plus a mandatory reversible live check to the game-update procedure.

### Fixed

- Keep Zanik Manager's managed install and recovery lifecycle compatible with this server payload; the release changes no generated website asset paths or extraction recipes, so retained asset bundles do not require a rebuild.
- Stop the two-second player-status synchronizer from walking the entire Unreal object registry twice per cycle; steady-state players now use the authoritative PlayerState pawn link and identity-checked component snapshots, retaining broad discovery only for login, respawn, and world-transition recovery.
- Stop hidden player-page Storage, Gravestones, Recipes, Quests, Activity, and map sections from polling in the background; expensive live-world requests are now scoped to the visible section, cannot overlap, and reuse generation-invalidated native snapshots for 30 seconds instead of repeatedly scanning the live object registry.
- Prevent the NPC background scanner from crashing a long-running server when an AI actor is unloaded between its pointer validation and location copy; volatile transform reads now fail closed through the kernel and revalidate the root component.
- Restore chest names and website rename controls through the authoritative player-controller server path and bounded name cache, verify every interface readback before reporting success, and keep unsupported inventory types from disabling naming for compatible chests.
- Refresh the Retired gravestone tab immediately after website mutations, poll authoritative in-game retirement while the section is open, and preserve both stable persistence and object identities so retired item copies remain resolvable across game updates.

## [0.2.75] - 2026-10-30

### Fixed

- Keep the global Admin navigation link hidden for visitors without a valid admin session, even though the shared navigation layout renders visible links with flexbox.

### Changed

- Ship the anonymous admin-link visibility fix through Zanik Manager 0.2.75.

## [0.2.74] - 2026-10-30

### Added

- Add `zanik-player-id [name]` to list or search known character public IDs from the server console, with last-seen UTC timestamps when names are duplicated.
- Add the authenticated `/admin/sessions` page for creating single-use login links, authorizing known players in `admins.txt`, viewing valid sessions, and revoking individual sessions.

### Security

- Require a valid allowlisted admin session for the session manager and its APIs, require CSRF validation for authorization, link creation, and revocation, and audit each privilege or session change.

### Changed

- Ship player-ID lookup and administrator session management through Zanik Manager 0.2.74.

## [0.2.73] - 2026-10-30

### Added

- Capture authoritative gravestone registration and removal events directly from the gameplay-object registry, with bounded queues and compatibility diagnostics for calls, matches, applications, drops, and hook duration.
- Recover missing gravestone item names, icons, and stack limits by validating persisted item IDs against reflected live `ItemData` metadata, then retain the healed metadata across unloads and restarts.

### Changed

- Ship the authoritative gravestone lifecycle, remote synchronization, and metadata recovery fixes through Zanik Manager 0.2.73.
- Replace periodic whole-object gravestone inventory scans with registry-triggered, time-budgeted discovery and incremental slot capture; durable snapshot serialization now runs only on the website worker.
- Preserve verified active-grave provenance across restarts while keeping unverified legacy snapshots hidden, so old retained records cannot reappear as live gravestones.
- Resolve remote gravestone operations from live actors, authoritative registry rows, or owner-bound verified snapshots, restoring saved actors from `L_World` with the geographic SPUD cell as a compatibility fallback.

### Fixed

- Keep remote gravestone claiming, deletion, and teleportation working while the owner is offline, after server restarts, and while the gravestone's World Partition area is unloaded.
- Prevent bounded remote gravestone restoration and capture from freezing the game thread or causing extremely slow player login.
- Retire snapshots only from authoritative unregister events or a verified empty inventory instead of transient registry, actor, or inventory visibility.
- Preserve item display names and icons when a loaded gravestone unloads instead of replacing them with opaque persistence identifiers, including self-healing snapshots already degraded by an older build.
- Make the latest verified live inventory win over an older SPUD copy so individual items taken in game or through the website remain removed after the area unloads.
- Recapture and persist remaining slots after partial website claims, hide confirmed empty SPUD inventories, and remove a confirmed empty native gravestone from both the game and website.
- Make website claim-all verify the native inventory is empty and invoke the game's own gravestone removal lifecycle so the physical gravestone does not remain behind.
- Capture newly created graves from the authoritative register call even when their actor unloads before the next registry poll.

## [0.2.72] - 2026-10-30

### Changed

- Rename the administrator quest action to “Teleport to quest step” on both Active quest and full quest-section maps.
- Clarify that the Administrator teleport configuration toggle governs player, lodestone, nodestone, storage, gravestone, and quest-step teleports.
- Ship automatic gravestone inventory snapshotting and persistence through Zanik Manager 0.2.72.

### Fixed

- Capture live gravestone inventories every 500 milliseconds on the bounded game-thread dispatcher instead of depending on an administrator page request occurring while the World Partition actor is loaded.
- Keep gravestone contents available after a player teleports away and the grave actor unloads, even when the current SPUD cell exposes the registry marker but no independently readable inventory record.
- Atomically persist captured gravestone contents in the existing permission-restricted `zanik-data/gravestone-snapshots.v1` store and load them after server restarts.
- Associate live snapshots with the authoritative registry marker and remove their persisted records when the gravestone is deleted or emptied.

## [0.2.71] - 2026-10-29

### Added

- Add an admin-only teleport button beneath the Active quest mini-map on player Overview pages.
- Add the same admin teleport control beneath every current quest-step mini-map in the player Quests section, including marker selection for objectives with multiple destinations.

### Changed

- Ship admin quest-destination teleports and their player-page controls through Zanik Manager 0.2.71.
- Reuse the validated native delayed-teleport, ground-checking, loading-transition, rate-limit, and compatibility pipeline already used by storage and gravestone teleports.
- Resolve quest destinations from the server's activated quest-step catalog instead of accepting world coordinates from the browser.

### Fixed

- Hide quest teleport controls from non-admin sessions and disable them when the linked admin character is offline or the displayed step lacks a valid world destination.
- Reject quest teleport requests when the player, quest catalog fingerprint, current quest state, objective text, or selected marker no longer matches the server's persisted snapshot.
- Keep every quest-section teleport control synchronized with changing admin capability and online state, including maps rendered before the admin session finishes loading.

## [0.2.70] - 2026-10-29

### Added

- Show the viewed player's live map marker and name on the Active quest mini-map, updating from the same two-second position feed as the world map.
- Add an Active quest map control that centers the mini-map on the player whenever a valid live position is available.

### Changed

- Ship the live Active quest player marker and map-centering control through Zanik Manager 0.2.70.
- Size the player marker and name label for the mini-map's zoom level so they remain readable without obscuring the quest destination.

### Fixed

- Hide the Active quest player marker and centering control when the character is offline or has no valid live map coordinates instead of displaying stale or invented positioning.
- Keep the Active quest player marker non-interactive so it does not introduce the world map's player tooltip into the compact Overview card.

## [0.2.69] - 2026-10-29

### Added

- Capture the quest selected in a player's journal from the validated server and login notifications, including on Linux game builds where the direct tracked-quest properties are stripped.
- Report successful live tracked-quest notification captures in quest diagnostics.
- Extract the game's authored gold primary-quest and blue secondary-quest icons from the licensed Windows client for player pages, activity entries, and quest maps.

### Changed

- Ship the tracked-quest capture, authentic quest artwork, and responsive Active quest layout through Zanik Manager 0.2.69.
- Advance the website extraction contract to recipe 15 and migrate a recipe-14 retained cache by exporting only the two quest textures and regenerating only quest-related outputs.
- Replace the generated quest-badge placeholders with the actual game artwork throughout generated catalogs and web views.
- Make the Active quest card respond to its own available width: it keeps the details and mini-map side by side when spacious, then places the full-width map below readable quest details at cramped intermediate widths.

### Fixed

- Populate the Active quest card after a player logs in or changes their tracked quest instead of leaving it unavailable when Linux reflection metadata omits the tracked-quest fields.
- Prevent narrow Active quest cards from squeezing quest names and objectives into an unusably thin column beside the mini-map.
- Validate captured quest objects and constrain dynamic notification resolution to known live quest components so unrelated engine events cannot create a tracked-quest sample.
- Mark recipe-14 bundles as needing the required website-asset refresh, while preserving the smallest reviewed incremental rebuild for older retained recipes.

## [0.2.68] - 2026-10-29

### Added

- Add an Active quest card to each player Overview, showing the quest currently tracked in the in-game journal, its current objective, primary or secondary quest artwork, location, and the same objective mini-map used by the full quest view.
- Persist the tracked quest selection with saved quest progress so offline player pages retain the last verified selection across server restarts.
- Report tracked-quest compatibility and rejected samples in diagnostics, with bounded validation of the live Unreal quest map and a fallback for older game layouts.

### Changed

- Ship the tracked-quest, player Overview, and Recent activity updates through Zanik Manager 0.2.68.
- Replace Recent activity's expanding “Show more” list with Previous and Next pagination showing ten entries at a time.
- Use the existing gold primary-quest and blue secondary-quest artwork for quest-started, quest-progressed, and quest-completed activity entries.
- Document how development agents should inspect Windows attachments through mounted drive paths when working from WSL.

### Fixed

- Retain the previous verified tracked quest when a live engine sample is incomplete or incompatible instead of replacing it with uncertain data.
- Keep activity pagination stable while moving between pages and expose ten entries by default from the player-activity endpoint.

## [0.2.67] - 2026-10-29

### Changed

- Enlarge Recent activity artwork and timeline markers so discovered materials, recipes, perks, and spells are easier to recognize.
- Advance Zanik Manager's Windows website-asset extraction contract to recipe 14, incrementally regenerating only the recipe catalog for recipe-13 caches while preserving the reviewed recipe-11 and recipe-12 migrations.

### Fixed

- Present Bronze, Silver, and Gold Medal unlock requirements as one clean all-course condition instead of repeating raw `ALL BRONZE`, `ALL SILVER`, or `ALL GOLD` backend expressions.
- Resolve the six agility courses to their authored in-game names—Chasm Dash, Thunder Assault, Grave Run, Tower Climb, Lava Fields, and Fractured Ruins—and show a concise medal requirement beneath each course on the Recipe Unlocks page.

## [0.2.66] - 2026-10-29

### Fixed

- Allow Zanik Manager to update a verified retained website-asset cache while Dragonwilds is running when the game executable and reusable mapping are unchanged.
- Continue requiring Dragonwilds to close for fresh extraction, a changed game executable, a missing or incompatible cache, or any other run that genuinely needs mapping generation.

## [0.2.65] - 2026-10-29

### Changed

- Rename the generated spell and perk artwork directory from `spells and perks` to `spells-and-perks`, avoiding spaces and URL encoding in both asset bundles and web requests.
- Advance Zanik Manager's website extraction contract to recipe 13 and migrate recipe-11 or recipe-12 retained caches with only the necessary incremental rebuild.

## [0.2.64] - 2026-10-29

### Changed

- Advance Zanik Manager's website extraction contract to recipe 12 so installations with a recipe-11 asset bundle are correctly offered an incremental refresh for the new spell and perk icons.
- Store generated spell and perk artwork in the descriptive `spells and perks` folder, retiring the former `unlocks` output during incremental generation.

### Fixed

- Serve encoded `/assets/spells%20and%20perks/...` icon URLs from the literal asset folder so Recent activity can display the extracted artwork.
- Limit the recipe-11-to-12 migration to spell/perk artwork and the updated NPC identity catalog while reusing every other validated output group.

### Development

- Require every generated website-asset change to advance and test the extraction recipe contract before a release is tagged.

## [0.2.63] - 2026-10-29

### Added

- Add a generated 161-entry perk and spell activity catalog to Zanik Manager with canonical in-game display names, shared unlock identities, and extracted skill-menu/spellbook icons.
- Reconcile NPC deaths with the game director's authoritative spawn-GUID respawn timers, including bounded compatibility diagnostics and schema-2 private NPC identities.

### Changed

- Display expired distant NPC deaths as “Respawn ready · area currently unloaded” until a streamed live actor confirms the physical spawn.
- Measure the authoritative game clock every four seconds and pause browser-side NPC countdowns when that clock is not advancing.

### Fixed

- Deduplicate alternate perk/spell records such as Tempest Shield, replacing backend identifiers with their in-game display name and icon in Recent activity.
- Prevent dragon and other NPC markers from remaining dead after actor reuse, distant replenishment, a missed death hook, or a Zanik/server restart during the respawn timer.
- Validate the authoritative NPC timer map's reflected bounds, sparse allocation bitmap, stable header, and reviewed GUID mapping before using it.

## [0.2.62] - 2026-10-29

### Changed

- Reserve the protected release tag after its release-notes contract check failed. No `0.2.62` packages or releases were published; the complete changes shipped in `0.2.63`.

## [0.2.61] - 2026-10-28

### Added

- Package an authoritative 393-entry first-pickup item catalog in the Zanik Manager server payload, generated from the game's `bShowNotificationOnFirstPickup` data, with resolved-entry counts in player activity diagnostics.

### Fixed

- Restore recent-activity material discoveries by validating the real `HasPickedUpItem` parameter instead of unrelated inherited reflection fields.
- Resolve first-pickup item objects continuously rather than relying on whichever item assets happened to be loaded during server startup; Small Animal Fang and other newly loaded materials can now be detected reliably.

## [0.2.60] - 2026-10-28

### Changed

- Ship independent material, perk, and spell compatibility states plus their resolved runtime catalog counts through Zanik Manager so unavailable activity sources are immediately diagnosable.

### Fixed

- Initialize first-pickup material tracking independently from perk and spell tracking, preventing an unavailable unlock query from disabling material discoveries such as Ash Plank.

## [0.2.59] - 2026-10-28

### Added

- Record newly unlocked skill perks and utility spells in each player's persistent Recent activity timeline, with restart-safe duplicate suppression and silent first-observation baselines.

### Changed

- Refresh first-pickup materials, perks, spells, recipes, and building unlocks in tightly bounded game-thread batches so new activity appears promptly without introducing frame-time spikes.
- Bring the Zanik Manager Assets tab up to date with retained incremental extraction: distinguish incremental updates, resumable work, and incompatible work; require an explicit bundle and server target; and clarify no-change uploads and cache cleanup.
- Make Recover interrupted available only for unresolved transactions and restrict it to the exact rollback actions recorded by the newest recoverable operation instead of guessing or replaying the original workflow.

### Fixed

- Detect first-pickup materials through the game's authoritative progress query instead of decoding an internal sparse set, fixing missed discoveries such as flax.
- Ignore malformed and superseded Manager recovery journals when deciding whether a server needs recovery.

## [0.2.58] - 2026-10-28

### Changed

- Reserve the protected release tag after its release-notes contract check failed. No `0.2.58` packages or releases were published; the complete changes shipped in `0.2.59`.

## [0.2.57] - 2026-10-28

### Changed

- Bring Zanik Manager uninstall up to date with current wrapper and replacement installs: restore only verified Zanik-managed startup settings, preserve offline state, verify removal and official-executable restoration, retain all `zanik-data` persistence by default, and leave older/manual wrappers stopped when operator startup action is required.

## [0.2.56] - 2026-10-27

### Changed

- Ship the corrected Server Diagnostics monitor and dashboard through Zanik Manager 0.2.56.
- Sample and refresh Server Diagnostics every two seconds, pause browser polling in hidden tabs, preserve full-uptime history with bounded loss-aware in-memory compaction, and keep its append file open to avoid repeated filesystem setup.
- Add resident-memory history and group consecutive spike samples into incidents with duration, occurrence count, and worst timing.

### Fixed

- Measure actual elapsed engine-dispatcher execution with a monotonic clock instead of interpreting an unrelated native hook argument as frame time, eliminating continuous false one-second hitch reports.
- Treat isolated sub-100 ms engine samples as noise unless multiple hitches occur in the same sample, distinguish ordinary startup pressure, and avoid network warnings when no player is online.

## [0.2.55] - 2026-10-27

### Added

- Add a persistent Server Diagnostics page with selectable one-, three-, five-, twelve-, twenty-four-hour and full-uptime charts for engine frame time, Zanik game-thread work, authoritative player ping, process CPU and memory, host load, and web latency, including correlated spike attribution.

### Changed

- Ship the new diagnostics dashboard and timing sampler through Zanik Manager 0.2.55.

### Fixed

- Hide the combat kill total and its label while viewing Skills highscores.

## [0.2.54] - 2026-10-27

### Changed

- Publish the player activity, Overview, skills-highscore, and Zanik Manager changes first tagged in 0.2.53 after correcting the release-notes contract.
- Remove stale generated release archives before local packaging so repeated builds validate only the current version's five artifacts.

## [0.2.53] - 2026-10-27

### Added

- Persist a privacy-safe player activity history for skill levels, quests, recipe unlocks, regions, first-pickup materials, and deaths, with silent initial baselines, restart-safe duplicate suppression, and paginated public access.

### Changed

- Make Overall the default Skills highscore view, ranking players by the sum of all recorded skill levels with total experience as the tie-breaker.
- Redesign the player Overview as responsive Skills and Recent activity cards, including compact skill tiles, live timeline updates, exact timestamps, and in-card history pagination.

### Fixed

- Verify large server binaries through Pterodactyl's signed download endpoint when its file editor refuses to return them, preventing incremental Update / repair Zanik operations from failing after upload.

## [0.2.52] - 2026-10-27

### Changed

- Ship the updated website and server payload through Zanik Manager 0.2.52.
- Track each player's current online session and show a live-updating online duration on their player page, resetting the timer when they disconnect and reconnect.
- Simplify the global navigation by making the Zanik brand the sole home link and renaming Kills to Highscores, then add Combat and Skills highscore tabs with per-enemy and per-skill player rankings.
- Hide the player page's complete Manage navigation group unless the authenticated administrator can read Storage or Gravestones, including an explicit CSS guarantee that hidden sidebar controls cannot be displayed.

## [0.2.51] - 2026-10-27

### Changed

- Prevent an older Zanik Manager from attempting a known newer Zanik server update; require the Manager update first while still offering an explicit repair of the currently installed payload when it matches the older Manager.
- Redesign player details as a focused sidebar workspace that shows one section at a time, and add the same compact Zanik navigation header at the absolute top of every website page, including map, maintenance, and administration views.
- Redesign kill highscores around an overall player leaderboard with a searchable sidebar of every recorded enemy, allowing direct per-enemy player rankings without leaving the page.

## [0.2.50] - 2026-10-26

### Changed

- Rotate successful server-side asset deltas through one bounded `assets/previous` rollback tree instead of accumulating request-specific pre-delta directories.
- Make Zanik Manager reconcile Update / repair Zanik at file level: reuse verified unchanged server files, upload missing or changed files, retire files removed from the packaged payload, and avoid restarting a fully current server.

## [0.2.49] - 2026-10-26

### Fixed

- Normalize Zanik Manager's Windows CRLF removal lists before server-side asset-delta validation, so remove-only and mixed deltas delete the intended paths instead of rolling back with a file-set mismatch.
- Include the server helper's explicit rejection reason in Manager errors so future delta failures identify the failed validation stage immediately.

## [0.2.48] - 2026-10-26

- Normalize Windows executable extensions inside the asset wrapper so packaged Python runs synchronously with a reliable exit code even when Zanik Manager inherits a broken `PATHEXT` from its launcher.
- Refuse slow full-bundle uploads when a running server has a valid incremental base but an older launcher payload; identify the required server repair immediately and show the Manager version plus asset recipe in the window title.
- Reduce a tested one-icon Windows asset refresh to about 52 seconds for extraction/bundling and about 83 seconds through atomic activation, reusing a hash-validated private tree and rebuilding only the affected output group.
- Upload only changed asset members and activate them during one verified stop/start cycle, with complete server-side checksums, exact file-set validation, rollback, and no Python dependency in the game container.
- Avoid rescanning every retained catalog export when an extraction recipe only adds explicit texture targets, and remove redundant multipart generation, post-build extraction, and cache copies from Manager-driven updates.
- Exercise one-asset additions with temporary objective-arrow and clipboard extraction fixtures, then retire both fixtures in recipe 11 so the release validates a remove-only delta without shipping test artwork.
- Avoid fully parsing every retained catalog export for explicit texture removals when a fast exact-name scan proves the retired texture is not referenced; mixed add/remove updates share the same optimized path and still fall back safely for possible references.
- Restore native compatibility with Dragonwilds dedicated-server build `26161880`, including independently validated read-only, resource, teleport, storage, and gravestone paths.
- Retry one bounded SteamCMD validation pass inside guarded replace-executable game updates when the initial delta pass marks the managed launcher pathname for a full executable download.
- Run a quiet quick Doctor scan when Manager starts or the active server changes, persist the latest completed result per profile for immediate reuse, and refresh it after server-changing operations.
- Merge the active server's dedicated-game update result into Doctor so a current build is shown explicitly in green as up to date instead of appearing unchecked.
- Report server-payload and website-asset freshness separately from operational health in Doctor, so a working older installation remains Healthy while clearly identifying available updates and incremental asset refreshes.
- Add route-aware public nodestone tooltips with authoritative coordinates and authenticated admin map teleporting through Dragonwilds' native switchable-teleporter named-location pathway, guarded by independent compatibility and game-thread performance gates.
- Add public lodestone hover tooltips to the world map showing authoritative X/Y/Z coordinates. Dragonwilds does not persist historical placement ownership, so Zanik deliberately does not guess or introduce incomplete forward-only attribution.
- Replace the Dowdun Reach nodestone's generic fragment-crystal marker with detailed Zanik-authored top-down structure artwork, retain its full-resolution transparent master, and ship a crisp 256×256 map derivative with a revised browser cache key.
- Render the new nodestone marker at 12×12 pixels on the world map so its detailed artwork does not obscure nearby map information.
- Replace the single-line Manager progress popup with a stable two-level modal showing overall stage, active subtask, elapsed time, and available item counts without flooding Activity.
- Reuse validated generated output groups during incremental extraction, so a texture-only change such as the nodestone marker rebuilds only fixed map artwork while retaining byte-identical catalogs and unrelated images.
- Record per-group generator/input contracts and output digests in extraction state and asset manifests while continuing to validate the complete assembled bundle.
- Disable every Configuration-tab editor and action while settings are loading or saving, including automatic loads after changing the active server, and re-enable only the controls valid for the completed result.

## [0.2.47] - 2026-10-19

- Extract the fixed Dowdun Reach nodestone marker from its authoritative fragment-crystal navigation texture instead of emitting a blank fallback square, and revise the map URL so browsers refresh the corrected image.
- Retry Windows mapping launch through the discovered Steam executable when a Steam client update or restart silently loses the initial `steam://` game-launch request, while retaining bounded failure and exact loader restoration.
- Fix **Resume extraction** before mapping so it repeats loader-safety preflight and remembers that an existing UE4SS installation must be preserved and restored.
- Recover safely when a delayed Steam launch restores the user-owned UE4SS loader but leaves the mapping journal at `running`, allowing only known runtime log/state changes while rejecting operational loader drift.

### Changed

- Persist each server profile's read-only Files metadata index across profile switches and Zanik Manager restarts instead of expiring it after five minutes.
- Reindex Files only after a Zanik-changing server operation or an explicit **Refresh**; Manager-only updates do not invalidate remote metadata.
- Show when the Files index was last updated and enlarge its Explorer navigation controls.

## [0.2.46] - 2026-10-19

### Changed

- Give Zanik Manager's read-only Files browser familiar Explorer-style navigation buttons and native file and folder icons.
- Display recursively calculated sizes for indexed folders as well as individual files.
- Add a **Show raw server paths** toggle for switching between friendly Zanik area names and exact remote directories.
- Support mouse Back and Forward side buttons while navigating the Files tab.

## [0.2.45] - 2026-10-19

### Added

- Add Human-readable and Raw diagnostics views to Zanik Manager's Doctor, backed by one authoritative diagnostic result.
- Add a metadata-only Files tab with Explorer-style navigation across the selected server's Zanik installation, persistent data, backups, recovery data, release uploads, incoming assets, and verified managed launcher.
- Show per-area storage totals and a grand total while a bounded background index is built and cached for five minutes.

### Changed

- Present Doctor findings as clear installation, launcher, game-update, configuration, asset, backup, and local-storage sections with written status and suggested actions.
- Keep Files navigation read-only and exclude Dragonwilds saves, panel backups, unrelated files, symlinks, and the preserved official executable.

## [0.2.44] - 2026-10-19

### Added

- Add a Doctor **Storage and backups** inventory with explicit review and cleanup of recognized superseded Zanik recovery data on the selected server.
- Publish bounded backup-retention health through diagnostics and `/api/update-status` without exposing backup contents or secrets.

### Changed

- Keep one verified recovery point for each Zanik payload, Dragonwilds update, configuration, and uninstall backup family while protecting unresolved operations.
- Keep local Zanik Manager updates, validated bundles, incremental extraction caches, staging, and operation journals under explicit bounded retention rules.
- Consolidate replacement-mode Dragonwilds updates into one backup directory containing one prior official executable.

### Fixed

- Prevent repeated Manager repairs, configuration saves, game updates, CLI updates, and successful transaction journals from accumulating unbounded recovery copies.
- Avoid creating an empty server backup for a first-time Zanik installation.

## [0.2.43] - 2026-10-19

### Added

- Add a confirmed, installation-mode-aware **Update Dragonwilds server** workflow to Zanik Manager.
- Serve a safe maintenance website for unsupported Dragonwilds executables while leaving gameplay online and loading no Zanik hooks, scanners, dispatchers, or persistence workers.
- Publish reviewed Linux executable hashes in release metadata so Manager and the maintenance service can identify a compatible stable release.

### Changed

- Require replacement-mode installations to set and verify the Pterodactyl `AUTO_UPDATE` variable as `0`; wrapper installations retain their normal automatic-update preference.
- Explain the installation-mode tradeoffs and exact Pterodactyl Client API permissions in Manager and the public documentation.

### Fixed

- Prevent Pterodactyl Steam updates from silently overwriting a replacement-mode launcher by using a journaled one-shot updater that restores the launcher and verifies the game save tree was unchanged.

## [0.2.42] - 2026-10-17

### Fixed

- Restore read-only native compatibility with Dragonwilds dedicated-server build `25991736`, including validated Unreal globals, resource lifecycle tracking, storage display, and the bounded recipe/quest query dispatcher.
- Keep storage, gravestone, teleport, and unfinished automatic-compost mutations independently fail-closed on the new build until their complete native paths are separately revalidated.

### Changed

- Record the guarded game-update procedure and feature-specific compatibility evidence so Zanik Manager can safely distribute the October 17 dedicated-server compatibility update.

## [0.2.41] - 2026-10-17

### Fixed

- Force web-map clients to fetch the corrected lodestone marker instead of reusing the previously cached building-piece artwork under the same asset URL.
- Zanik Manager will identify this release as a server-payload update; existing extracted assets remain valid and do not need to be regenerated.

## [0.2.40] - 2026-10-17

### Added

- Make Zanik Manager upload only added and changed website asset files during compatible deployments, with an explicit removal list for retired files.
- Apply asset deltas through a trusted server-side helper that clones the active tree locally, proves the base and target manifests, validates the complete candidate, and atomically activates it.

### Changed

- Skip website asset uploads and server restarts entirely when the selected local bundle already matches the active server manifest.
- Retain full-bundle deployment as a compatibility fallback for missing, invalid, offline, or older installations that do not support atomic deltas.

### Fixed

- Avoid re-uploading thousands of unchanged website files after a targeted incremental extraction.

## [0.2.39] - 2026-10-17

### Changed

- Make Zanik Manager's retained Windows asset refreshes structurally incremental: unchanged catalog selectors, texture targets, and the web font now make no UnrealAssetScout calls.
- Export only newly added catalog selectors and texture targets, remove only retired cached outputs, and then regenerate and validate the complete atomic website bundle.
- Retain a versioned extraction-recipe selector history so caches created by earlier Managers can be upgraded without repeating unchanged broad scans.

### Fixed

- Stop an unchanged-client asset refresh from running the full catalog, texture, and font discovery passes merely because the operator requested an incremental rebuild.
- Remove empty retired texture batches without invalidating the remaining verified incremental cache.

## [0.2.38] - 2026-10-17

### Added

- Show website-asset compatibility as a separate status on the Zanik Manager Servers tab, including explicit guidance to update Manager and then refresh assets when a newer release changes the extraction contract.
- Publish the extraction recipe, reviewed compatibility profile, and recipe hash in release and Manager payload metadata so future Managers can distinguish Manager-only, server-payload, and asset-refresh updates.

### Changed

- Re-evaluate active asset compatibility after server selection, release update checks, and successful asset activation. Asset-only releases no longer imply that the Zanik server payload needs reinstalling.

## [0.2.37] - 2026-10-17

### Changed

- Left-align Zanik Manager's Changelog version headings and reduce the indentation of expanded release notes.

### Fixed

- Extract the authored `T_LodestoneMapIcon` texture for world-map lodestone markers instead of the similarly named building-piece icon. Extraction recipe 6 makes existing bundles eligible for a targeted incremental refresh.

## [0.2.36] - 2026-10-17

### Fixed

- Make Zanik Manager check the validated local bundle cache before starting a manual or incremental asset extraction. When the game and extraction contract are unchanged, Manager now selects the current bundle without launching Dragonwilds or UnrealAssetScout; an explicit troubleshooting rebuild remains available.

## [0.2.35] - 2026-10-17

### Changed

- Restyle Zanik Manager's Changelog sections as clean, borderless disclosure rows with compact text carets, subtle dividers, and indented release notes.

## [0.2.34] - 2026-10-17

### Fixed

- Retry Zanik Manager update-staging cleanup while the native updater completes its startup handshake, preventing a first-launch race from retaining otherwise recognized historical versions.

## [0.2.33] - 2026-10-17

### Added

- Add an explicit **Clear incremental cache** action that preserves validated bundles and server assets while warning that the next extraction will take longer.

### Fixed

- Zanik Manager now removes recognized download and extraction staging after a successful self-update instead of retaining every previous version under LocalAppData.
- Remove duplicate full ZIPs, temporary multipart uploads, generated web trees, private audit output, and extraction logs after a bundle is safely cached.
- Preserve only the raw JSON, textures, font, mapping, checkpoints, current bundle, and previous bundle needed for fast incremental extraction and rollback.

## [0.2.32] - 2026-10-17

### Added

- Add a Changelog tab to Zanik Manager with one collapsible section per included release and the newest release expanded by default.
- Add local timestamps to every message and technical error recorded in the Activity tab.

### Changed

- Bundle `CHANGELOG.md` with the portable Manager and hide release notes newer than the running Manager version.

## [0.2.31] - 2026-10-17

### Added

- Tell Zanik Manager users before and during asset setup that extraction can take several minutes.

### Fixed

- Stamp generated asset ZIPs and Pterodactyl upload parts with their real generation time instead of the ZIP-format 1980 epoch.

## [0.2.30] - 2026-10-17

### Fixed

- Run Zanik Manager-owned PowerShell and asset helper processes without a visible console window while preserving captured progress in Activity.

## [0.2.29] - 2026-10-16

### Added

- Zanik Manager now retains a private local UnrealAssetScout cache so later game and extraction-recipe updates export only changed, added, or removed targeted packages.
- Regenerate and fully validate a complete atomic server bundle after each incremental update.

### Fixed

- Require locally cached and remotely active bundles to match the Manager's exact extraction-recipe SHA-256, recipe version, and reviewed-profile contract before reuse.

## [0.2.28] - 2026-10-16

### Fixed

- Let Zanik Manager configuration descriptions use the complete available width and wrap only when the window requires it.
- Prevent the guided configuration view from creating a horizontal scrollbar.
- Use compact controls for the website port, public URL, and administrator cookie name while keeping their descriptions full-width.

## [0.2.27] - 2026-10-16

### Fixed

- Keep Zanik Manager toggle descriptions close to their checkboxes instead of separating them with elastic whitespace.
- Reserve the full wrapped height of guided configuration descriptions so the website-port and public-URL guidance is no longer clipped by following rows.

## [0.2.26] - 2026-10-16

### Changed

- Wrap every guided Zanik Manager configuration description to the available window width.
- Align continued boolean-description lines beneath the beginning of the description instead of beneath the checkbox.
- Show wrapped descriptions beneath numeric and text configuration fields instead of limiting that guidance to hover tooltips.

## [0.2.25] - 2026-10-16

### Changed

- Move the Zanik Manager server-payload compatibility line above the Pterodactyl panel details.
- Place **Open panel** and **Open website** directly after **Update / repair Zanik** and before recovery actions.
- Keep status labels color-coded while rendering their hover-tooltip text in white for consistent contrast, including game-update status tooltips.

## [0.2.24] - 2026-10-16

### Changed

- Color the Zanik server-payload compatibility line green when current and amber when an update is available, matching Zanik Manager's update indicators.
- Explain server-payload compatibility and required update actions in hover tooltips, including why an older Zanik release number may still be fully current.
- Place **Open panel** immediately before **Open website** on the Servers tab.

## [0.2.23] - 2026-10-16

### Added

- Show the configured public website URL and dedicated website port in the selected server's Zanik Manager information.
- Add an **Open website** action for configured public URLs.
- Add an **Edit servers** dialog for renaming, reordering, and removing local Manager profiles without modifying their Pterodactyl servers.

### Changed

- Combine asynchronous installation and configuration results into one stable server summary instead of allowing the last completed check to overwrite other information.

## [0.2.22] - 2026-10-16

### Added

- Track a deterministic operational server-payload contract independently from the Zanik Manager release version.
- Show whether the installed Zanik payload is current with the running Manager, requires an embedded update, or requires updating Manager first.

### Changed

- Display the installed Zanik version and installation mode on separate lines in the server summary.
- Keep **Update / repair Zanik** available for intentional same-contract repairs without implying that every Manager update requires a server reinstall.
- Publish verified server-payload contract metadata in installation, Manager payload, and release manifests.

## [0.2.21] - 2026-10-16

### Added

- Remember the last selected server and restore it when Zanik Manager starts.
- Validate preserved website assets against the packaged extraction recipe, reviewed compatibility profile, manifest coverage, and a bounded critical-file subset after server maintenance.

### Changed

- Separate the full **Install Zanik** workflow from **Update / repair Zanik**, which reuses the existing installation mode and preserves configuration, data, sessions, and compatible assets.
- Enable installation and maintenance actions only after Manager determines whether the selected server already has Zanik installed.
- After update or repair, offer website configuration or asset extraction only when the preserved configuration or assets actually require attention.

## [0.2.20] - 2026-10-16

### Fixed

- Archive an older failed Zanik Manager transaction when a newer operation of the same type succeeds for that server, preventing obsolete install failures from showing a recovery warning forever.
- Keep genuinely interrupted operations visible when they stopped in a critical in-progress state or have not been superseded by a later success.

## [0.2.19] - 2026-10-15

### Added

- Add the `ZANIK_ENABLED` master configuration switch, which starts the untouched official server without loading Zanik while preserving all installed files and persistent data.

### Fixed

- Make Zanik Manager game-build checks work before Zanik is installed by comparing the remote Steam app manifest with public dedicated-server metadata; results also report whether Zanik is installed or disabled.
- Treat missing configuration on an unmodded server as a normal state and automatically load configuration whenever the active server changes.
- Poll Manager and active-server updates every ten minutes while retaining quiet status-bar reporting and manual checks.

## [0.2.18] - 2026-10-15

### Fixed

- Accept a richer deterministic UnrealAssetScout raw export when a newly generated mapping resolves at least the reviewed package coverage; exact generated catalog counts and structural checks still fail closed on meaningful drift.
- Let Zanik Manager resume a retained JSON-only extraction by exporting only its remaining artwork and font inputs instead of repeating mapping generation or targeted catalog export.
- Update reviewed quest landmark and actor identities to the current cooked world data so all 230 quest relationships and 695 map markers validate against a fresh full export.

## [0.2.17] - 2026-10-15

### Fixed

- Launch the external Zanik Manager updater from its LocalAppData directory so Windows does not keep the portable installation directory locked during the transactional rename.
- Have the native updater independently leave the portable directory, retry transient rename locks, and record the precise failed operation and Windows error code in its status journal.

## [0.2.16] - 2026-10-15

### Fixed

- Restore native compatibility with Dragonwilds dedicated-server build 25811348 and record the corresponding development-server performance validation.
- Decode the updated cooked quest-objective schema so player quest cards regain their objective mini-maps and the world map regains all quest-step markers.
- Require reviewed nested quest-objective, step, and marker coverage during asset validation so an empty catalog cannot be published as compatible after a future schema change.
- Classify the Large Compost Bucket and Ultra Compost Bin as Farming entries in player recipe collections.
- Package the corrected quest extraction and validation logic in both Zanik Manager and the standalone Windows asset tool.

## [0.2.15] - 2026-10-15

### Added

- Add quiet Zanik Manager and active-game-server update indicators with separate manual checks and six-hour background refreshes.
- Validate stable Manager releases from GitHub and provide a transactional, rollback-capable **Update and relaunch** workflow.
- Add a bounded read-only launcher command that compares the installed Linux dedicated-server build with SteamCMD without installing an update.
- Include cached dedicated-server update health in `/api/update-status` and Doctor output.

### Changed

- Rename the server payload action to **Update Zanik server** and document the distinction between Manager, Zanik server payload, and Dragonwilds updates.

## [0.2.14] - 2026-10-14

### Added

- Have Zanik Manager offer to upload and atomically activate a newly extracted asset bundle on the explicitly selected Assets-tab server.
- Show each cached bundle's local validation timestamp alongside its game build and manifest fingerprint.
- Add concise hover help to Manager actions and guided-workflow buttons.

### Fixed

- Automatically load the selected startup server's configuration when Manager opens, while preventing a late response from being displayed or saved against another profile.
- After asset activation restarts a replacement-mode server, verify that Steam did not replace Zanik's compatibility launcher with the official executable. If it did, keep the activated assets and offer a pinned, data-preserving launcher repair.
- Keep explicitly pinned Manager workflows bound to their intended server when another profile is selected while the operation is in progress.

## [0.2.13] - 2026-10-14

### Fixed

- Stop treating arbitrary Unreal component properties named `Icon` as web textures; only authored texture packages and the reviewed embedded build-UI thumbnail locations are targeted.
- Correctly ignore the updated world level's ambience-controller billboard component, which previously created an impossible request to export `L_World` as a PNG.
- Validate coverage per requested texture package instead of requiring the total number of emitted PNGs to equal the number of packages; Unreal packages may legitimately emit additional textures.
- Allow Zanik Manager to resume the verified 3,113-PNG retained workspace from 0.2.12 directly into catalog generation without reopening Dragonwilds or repeating UnrealAssetScout exports.

### Changed

- Review the five building pieces added by the current client—Farming and Fishing skill tomes in flat and standing variants, plus the Ultra Compost Bin—and update building compatibility to 827 pieces, 844 references, and 827 authored icons.

## [0.2.12] - 2026-10-14

### Fixed

- Detect when Steam updated Dragonwilds after a resumable mapping or extraction was saved, before Zanik Manager starts the resume operation.
- Offer to safely discard only the stale Zanik workspace and immediately restart the guided extraction instead of failing inside PowerShell.
- Exclude cached asset bundles from guided reuse when their source executable does not match the currently installed client.

## [0.2.11] - 2026-10-14

### Fixed

- Keep the Zanik Manager Windows extractor runtime version in lockstep with extraction recipe version 5, preventing the packaged 0.2.10 tool from rejecting its own recipe immediately after mapping generation.
- Reuse the verified mapping when resuming this failure, without reopening Dragonwilds, while accurately reporting that UnrealAssetScout still needs to perform the catalog and artwork exports.
- Add a release-gating regression check that fails whenever the pipeline and extraction recipe versions are not bumped together.

## [0.2.10] - 2026-10-14

### Fixed

- Restore the seven missing web-map resource icons for Barrel Cactus, Bunny Cactus, Corpse Cotton, Desert Weed, Fibrous Pipe Cactus, Irit, and Salvage Metal using reviewed harvested-item identities.
- Extract explicit item artwork by full cooked package path so Fang Arrow and Poisoned Fang Arrow receive their authored recipe-card icon even though its texture does not use the `T_Icon_*` naming convention.
- Reject missing required resource artwork before bundling instead of silently publishing generated placeholders, and invalidate older incomplete asset caches with extraction recipe version 5.
- Package the corrected recipe in Zanik Manager and the standalone Windows asset tool so newly extracted bundles cannot reuse the affected older cache.

## [0.2.9] - 2026-10-13

### Fixed

- Make Zanik Manager restart a running Pterodactyl server after atomically activating a website asset bundle so native recipe and quest tracking load their runtime catalogs immediately.
- Install the bounded native query dispatcher when either default-on read-only player tracker is enabled, without enabling any mutation feature.
- Report recipe and quest dispatcher compatibility independently and fail closed when their query dispatcher is unavailable.
- Keep recipe-catalog object discovery and compatibility retries on the worker loop instead of allowing a full Unreal object scan on the game thread during startup.
- Clarify that self-hosted and manual Pterodactyl installations must restart Zanik after first asset activation or an asset update.

## [0.2.8] - 2026-10-13

### Fixed

- Publish Zanik Manager and both asset-tool archives to CurseForge as independent normal files instead of unsupported additional files attached to the server ZIP.
- Preserve partial-upload recovery for each CurseForge file while supplying the supported Dragonwilds game version on every independent upload.

## [0.2.7] - 2026-10-13

### Fixed

- Read extraction journals written by Windows PowerShell 5.1 with a UTF-8 byte-order mark and write future operational JSON as UTF-8 without a BOM.
- Allow Zanik Manager to recover completed, manifest-verified UnrealAssetScout exports when an interrupted journal remains at an earlier stage, avoiding another game launch or extraction pass.
- Reset only partial generated output during resume while preserving verified mappings, catalogs, textures, fonts, and recovery evidence.
- Automatically resume verified retained work from guided post-install asset setup instead of incorrectly attempting a new extraction.
- Read deeply nested Windows client exports through extended-length paths, and fail with the affected filename instead of silently omitting an unreadable JSON record or image.
- Remove owned extraction workspaces through extended-length paths so **Discard generated work** can clean deeply nested cooked exports.

## [0.2.6] - 2026-10-13

### Added

- Extract all 822 building icons from the client’s authored build-interface assets, including embedded `GeneratedIcons` and the Wintumber procedural thumbnail, without Blender or model rendering.
- Preserve validated extraction checkpoints and expose **Resume extraction** and **Discard generated work** actions in Zanik Manager.
- Record building-artwork and recipe-route coverage in generated asset manifests and diagnostics.

### Fixed

- Include the base and plugin progression tables needed to recover explicit recipe unlock providers.
- Replace unsupported “Available from the start” claims with the reviewed **Unlock trigger not yet identified** state and fail closed on provider drift.
- Pass pinned tool versions through a file instead of fragile inline PowerShell JSON.
- Move temporary-work cleanup into a bounded, ownership-checked Python operation so filesystem races become deferred warnings after valid bundles are produced.

## [0.2.5] - 2026-10-13

### Added

- Automatically mirror each new validated stable release from the authoritative GitLab pipeline to the public GitHub repository with retry-safe asset digest checks.
- Add a complete first-class self-hosted Linux installation, upgrade, diagnostics, and Windows-to-Linux asset-transfer workflow alongside Zanik Manager.
- Offer an optional post-install website setup step in Zanik Manager for the separately allocated TCP port and public URL before guided asset extraction begins.

### Changed

- Require source branches and annotated release tags to be pushed to GitLab first and then to the public GitHub mirror.
- Mark automatic compost equipment as incomplete and keep `FEATURE_QOL_AUTO_COMPOST` disabled until its native server integration and validation are complete.
- Clarify throughout the installation guides that Zanik's website port is separate from the Dragonwilds game port and must be opened or allocated by the operator.

## [0.2.4] - 2026-10-13

### Added

- Offer a guided website-asset setup immediately after a successful server installation when the target has no healthy active asset manifest.
- Let the guided workflow validate and reuse a compatible cached bundle or extract, upload, atomically activate, and verify a new bundle for the just-installed server.
- Add an explicit target-server selector and final target confirmation to manual asset uploads.
- Add machine-readable mapping preflight and persistent recovery data under `%LOCALAPPDATA%\Zanik Manager\mapping-recovery\`.

### Fixed

- Safely preserve, verify, temporarily remove, and exactly restore an existing user-managed UE4SS/proxy-loader installation during Manager-driven mapping generation.
- Detect interrupted mapping work and fail closed if either the recovery backup, temporary mapper, game executable, or restoration target changes unexpectedly.
- Offer a graceful **Close game and continue** action when Dragonwilds is running; the Manager never force-terminates the client.
- Make reviewed recipe-history seeding optional so the self-contained Windows extractor builds a complete current catalog without a source checkout, generated metadata, or pre-existing web tree.

## [0.2.3] - 2026-10-13

### Fixed

- Treat a Pterodactyl Wings `500` for a provably absent parent directory as a normal missing path, allowing Zanik Manager first installs to advance from staging to activation instead of retrying the probe as a node outage.

## [0.2.2] - 2026-10-12

### Fixed

- Show the remote-HTTP credential warning only when a user actually attempts an unencrypted connection, instead of displaying an acknowledgement checkbox for HTTPS panels.
- Invalidate discovered servers when the panel URL or API key changes so stale connection results cannot be saved.
- Fall back to Pterodactyl's signed file download when its normal contents endpoint reports a transient node-side error, including while loading configuration.
- Keep internal tracebacks out of error dialogs while retaining redacted technical details in the Activity tab.
- Show application-modal Zanik Manager stage and progress feedback for installation, diagnostics, configuration, extraction, and asset activation so long operations cannot overlap.
- Refuse asset extraction while Dragonwilds is already running, with guidance that the Manager will briefly launch and close the client to generate mappings.

## [0.2.1] - 2026-10-12

### Fixed

- Composite the extracted transparent world-map landmass over Zanik's ocean background instead of preserving transparent white texels as visible JPEG gaps.
- Resize generated world maps to the website's required 4096-by-4096 canvas and reject bundles with unexpected map dimensions.
- Version the corrected extraction recipe so Zanik Manager does not reuse an older affected bundle.
- Select the clean `Tag_Skill` artwork for player-page skill cards instead of the visually different glowing skill-tree node textures.
- Accept structurally valid recipe catalogs whose exact count matches the reviewed asset profile, rather than rejecting new game builds with a stale native count.
- Preserve matching saved player recipe unlocks across reviewed catalog removals and mark new recipes unknown until the character is scanned again.
- Seed newly extracted bundles with reviewed recipe catalog history so saved player snapshots remain migratable.

### Changed

- Use archive integrity, ZIP CRCs, and critical-file sampling for normal Pterodactyl asset activation.
- Make Deep Doctor hash the complete asset tree on the server and download one aggregate report, retaining per-file API downloads only as a compatibility fallback.

## [0.2.0] - 2026-10-12

### Added

- Zanik Manager, a portable Windows GUI for managing one or more Pterodactyl servers without Python, SSH, or manual file copying.
- Windows Credential Manager storage for panel API keys, explicit remote-HTTP warnings, redacted activity logs, and reviewable support bundles.
- Journaled install, repair, update, uninstall, configuration, Doctor, and asset-activation workflows with verified staging, backups, rollback records, and interrupted-operation recovery.
- Integrated licensed-client asset extraction, a two-version validated bundle cache, and direct upload and activation from the manager.
- A shared configuration schema and release payload manifest to keep GUI and command-line behavior aligned.

### Distribution

- The recommended Windows download is an all-in-one manager containing the matching server payload and asset extractor.
- Standalone Linux server and Windows/Linux asset-tool archives remain available for advanced and command-line installations.
- The initial portable manager is unsigned and may display a Windows SmartScreen warning. Release checksums remain published, and CI supports optional protected-variable signing.

### Known limitations

- Pterodactyl is the only GUI hosting provider in this release. Unknown eggs may require a guided startup-command change for wrapper mode.
- The native server loader remains Linux x86-64 only. The GUI and asset extractor run on Windows x86-64.

## [0.1.2] - 2026-10-12

### Added

- A self-contained Windows client asset tool with pinned Python, UnrealAssetScout, and UE4SS components and their license notices.
- Safe local mapping generation with collision refusal, recovery journaling, graceful client shutdown, and an offline `.usmap` override.
- Targeted catalog and artwork generation, reviewed drift profiles, complete bundle manifests, and full web-asset reference validation.
- A conventional asset ZIP plus checksum-indexed Pterodactyl parts below 90 MiB, with hash-identical atomic installation paths.

### Changed

- Linux dedicated-server containers are now explicitly inventory-only; complete web bundles are built from a licensed Windows client.
- Recipe, building, quest, NPC, resource, item, plan, map, font, and icon generation no longer depends on developer-machine paths or the third-party save-editor dataset.
- Reviewed quest relationships use stable game actor identities where generated opaque IDs were not portable between generators.

## [0.1.1] - 2026-10-12

### Fixed

- Safely migrate development servers that use Zanik's legacy Pterodactyl executable-replacement launcher without overwriting the preserved official ELF.
- Report enabled features as compatible or incompatible from their live subsystem diagnostics, while retaining an explicit disabled state for gated features.
- Preserve the `zanik-admin <public-character-id>` Pterodactyl console login proxy in the canonical launcher.

### Changed

- Expanded development-server and asset-initialization validation for the post-0.1.0 packaging layout.
- Reduced NPC scanner and live-refresh slices to a 400-microsecond budget, capped each pass at 128 objects, and exposed slow-slice counters in diagnostics.

## [0.1.0] - 2026-10-12

### Added

- Linux x86-64 server-side player, world, recipe, quest, resource, NPC, map, and administrative web features.
- Recommended non-destructive `zanik-server` wrapper installation and an explicitly acknowledged Pterodactyl executable-replacement compatibility mode.
- Strict configuration and independent feature gates: read-only capabilities default on, while mutations, teleports, recipe administration, and gameplay-changing QoL behavior default off.
- Five-minute single-use console login claims, character allowlisting, CSRF protection, rate limiting, hashed sessions, and redacted audit records.
- Server-first asset initialization with a licensed Windows-client fallback and asset-free web behavior.
- Installer, updater, uninstaller, diagnostics, compatibility analysis, and validated Linux/Windows release bundles.

### Known limitations

- The server loader supports Linux x86-64 only. Windows support is limited to building asset bundles; a Windows server loader is deferred.
- HTTP is intentionally supported for this release. Operators should use a trusted network or reverse proxy because HTTP traffic and session cookies can be intercepted.
- Game-derived assets are not distributed and must be generated from a licensed dedicated server or client installation.
- CurseForge installation is manual because Zanik is a native dedicated-server mod rather than a client-managed UE4SS package.
