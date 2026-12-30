# Units, loadouts and world content

## Build a playable roster

List each side's groups, actual player roles, crews, transport seats and optional slots. At low turnout, can both sides still pursue the objective if an optional crew or specialist goes unfilled? At full turnout, check that each group has a job. Adjust assets, timings or slots where one side loses meaningful choices. Preserve distinctive assets when a smaller adjustment works.

1. Inspect `gc-reforger-units/Prefabs/Groups/<side>/` and follow each parent and effective `m_aUnitPrefabSlots` into `Prefabs/Characters/Factions/`, local overrides and provider resources. Check faction registration via the effective manager, including Units' `Prefabs/MP/Managers/Factions/FactionManager_Editor.et`. Folder names and BLUFOR/OPFOR labels do not guarantee a native key. Use one verified key consistently for groups, briefings, zones, events, AI relations and outcomes.
2. Set `SCR_AIGroup.m_bPlayable` on the placed group. It controls the group members. Keep AI-only groups non-playable. Legacy `_P` groups may already be playable. A standalone `_P` character creates no slot. Avoid parallel AI/player prefab families for new units. For a small inherited roster example inspect `Prefabs/Groups/CIV/Generic/P/Group_CIV_Generic_P.et`. It supplies three member references and explicit zero indices.
3. Under **GC Lobby**, set `m_sGC_Description` for the group's function. `m_sGC_ManualCallsign` changes the label. The string fields `m_iGC_CallsignCompany`, `m_iGC_CallsignPlatoon` and `m_iGC_CallsignSquad` influence ordering. Blank allows assignment, zero is a real index. Check native faction tables and live ordering. See Lobby `scripts/Game/modded/Entities/SCR_AIGroup_M.c`. Drop `PS_GroupCallsignAssigner` and old playable wrappers.
4. Give characters meaningful native editable-character UI names and role descriptions. Prefer existing localization keys where they resolve. Check inherited role, appearance, inventory, medical supplies, communications and required mission items on the spawned character. A medic must be usable without GM fixes. Items that do not fit are left out without an error, so compare the spawned inventory with the authored list after adding or moving gear. Units README flags broken legacy US desert parent chains. Treat deprecated and low-rated variants as leads to verify, not ready defaults.
5. Use the [wiki's unit usage table](https://github.com/Global-Conflicts-ArmA/gc-reforger-missions/wiki/Unit-Usage) for era and style. For example, compare UK 1983 and 1989 or Canadian 1987 and 1993 families before selecting a group. Check actual availability and dependencies. Planned reworks in the table may never have shipped.

## Squad vehicle previews

When building, updating or reviewing a roster, match each playable squad or section to the vehicles allocated to it in the orders or transport plan. Every allocated vehicle should appear on that group's **squad header in Lobby slotting**. Leave shared pools, scenery and AI-only assets out. Proximity alone does not establish an assignment.

- Select the exact `.et` variant once per allocated vehicle. For two identical trucks and a jeep, add the truck twice and the jeep once. Slotting shows one truck icon with ×2 and one jeep icon.
- On the placed `SCR_AIGroup`, check **GC Lobby → GC Vehicle Previews** (`m_aGC_VehiclePreviews`). When empty, Lobby resolves named vehicles from **Group Vehicles** (`m_aStaticVehicles`). If those already match the allocation, leave the preview list empty.
- Otherwise, enter the complete allocation in **GC Vehicle Previews**, including any vehicles that already appeared through **Group Vehicles**. An explicit list replaces the entire fallback. No vehicle names, parenting or AI assignments are needed for explicit previews.
- Place or spawn the actual vehicles separately. Previews only inform players. They do not create, reserve or crew vehicles. Keep the list in sync when the allocation changes.

## Customize only where needed

- **Reuse first.** Check GC Units' `Configs/Factions/`, groups and inherited roles for the era, organization and equipment needed. Extend a suitable family with missing reusable roles before starting a new one.
- **Shared GC Units content.** For a new faction, register its config in Units and build complete, placeable groups from common bases and role-specific children. Offer a crewless variant where AI vehicles are separate. Verify shared units work without the originating mission and existing consumers remain unaffected. See [submission](submission.md).
- **Shared loadouts** default to `GlobalConflictsUnitsDev` under `Prefabs/Characters/Factions/<side>/<faction>/<team>/<name>.et`. Keep shared variants beside the parent. Let the tool reuse or version gear in its team subfolders. Preserve existing GUIDs and legacy `Prefabs/Loadouts` paths.
- **One-off variants.** Inherit locally and change only what the scenario needs. For example, share the squad in Units and keep the variant carrying mission intel in the world. **Save to → World** writes loadouts and gear under `<world path without .ent>/Loadouts/<branch>/` in the saved world's owning addon. Follow the tool's resolved path.
- When testing a new prefab GUID live, restart Play before loading it. Recheck the spawned character, roster and required providers. Never override the mission's faction manager to register shared content.
- For comms inspect Units `Prefabs/Items/Equipment/Radios/` and `scripts/Game/Components/Gadgets/GC_SCR_RadioComponent_M.c`. Check `m_bTuneToSquadFrequency` on the actual inherited radio. Verify squad and command communication, affiliation and channel separation on peers. Do not infer auto-tuning or channel count from advertised range. Match Comsig to what players actually receive.

## Static AI sentries

Use `GC_StaticSentryComponent` when a guard must stay at a specific window, inside a guard shack or on a tower platform. Use **Defend** when the group can move around the area.

1. Place an individual `SCR_ChimeraCharacter` on the intended floor and set its initial facing. Check that the character can see through the opening and has room to turn.
2. On that character instance, enable **Enable AI** on `ChimeraAIControlComponent` (`EnableAI 1`). Add `GC_StaticSentryComponent` from **GC Lobby → Mission** to the same character. Repeat for each fixed post. Leave the shared prefab and group unchanged.
3. Keep the standard AI behavior tree. No waypoint is required. In GC Lobby the server locks movement while AI controls the character. Native AI still detects threats, turns and fires. The lock releases when AI is disabled or a player takes control.
4. For live placement checks, inspect the guard's position before and during contact. Confirm it can turn and return fire through the opening, then reacquire a target after losing sight of it. If the sill or railing blocks the view, adjust the placement and retest.

For trenches, bunkers and sandbags, add **Settings** on the component. Each option is off by default: fire from the post without the usual run to cover, duck, walk back when moved away, watch a sector, and let go while the group has a waypoint.

For characters spawned by a script, call `GC_StaticSentryPost.Hold(character, settings)` on the server once the character stands at its post. Keep the result while the post is needed and call `Stop()` at mission end. Do not write a mission-local sentry.

For a saved example, search for `GC_StaticSentryComponent` in `gc-reforger-missions/worlds/Til/OwlsPrey/OwlsPrey_Layers/ai.layer`.

## Placement and optional features

- **Formation.** Inspect `AIFormationComponent.DefaultFormation` and terrain clearance from the first member outward. Arland uses File. Check valid keys on the active provider. Inspect the entire footprint for clipping, collisions, setup enrollment, AO and vehicle seats after deployment.
- **AI groups.** Use Patrol with Cycle for a moving group, Defend for an area guard, or Wait followed by Move for a timed change. For a fixed post, use a [static AI sentry](#static-ai-sentries). Inspect actual waypoint completion, radius and priority. For event-driven changes, `GC_AssignWaypointsAction` requires the exact group name and ordered waypoint entity names. A missing waypoint can leave orders unchanged. Watch the group complete its route and react in live play. Check navigation, crew, delayed activations and server load. If a mission has civilians, list `CIV` in `m_aFriendlyFactionsIds` of each armed faction in the placed faction manager, and those factions under `CIV`. Do not change relations from script.
- **Vehicle labels.** Use only supported variants. Edit the existing `RHS_GroupMaterialController` texture indices and randomization for deterministic numbers. Avoid duplicate controllers. Where appropriate align labels with the faction's callsign convention and check them on a remote client. Ignore the wiki's PS index instructions.
- **Storage.** For finite items inspect a plain editable storage prefab's inventory, actions, replication and sound. Use `SCR_UniversalInventoryStorageComponent` multi-slots with `InventoryStorageSlot`, item prefab and quantity. Inspect existing vehicle storage first. Use a configured arsenal only for deliberate category access with the intended supply policy. Verify capacity, limits and replicated removal.
- **Support.** Inspect available support-station prefabs, service components, range and supply costs. Verify each promised service with the actual vehicles on a client. Extra provider components need explicit dependency coverage. Treat wiki recipes for optional mods as version-specific.
- **Terrain cleanup.** Prefer avoiding conflicts through placement. For required removal, inspect current Lobby actions and the selected provider's actual radius and exclusions. Props around a removed building, such as crates and flower boxes, can be separate objects without a prefab name and stay floating in the air. Check bounding boxes, nested objects, protected landmarks, connected clients and navigation after removal. The historical zone deleter has reported vehicle-parenting failures. Keep vehicles out of its child hierarchy.
