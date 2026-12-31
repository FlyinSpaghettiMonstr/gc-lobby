# World, map and briefing

## World setup

Save a terrain child subscene into Missions Dev. Check the active addon, unlocked mission layer and resource origin before placing entities. Check [addon approval](mods.md#addon-approval) for additional providers.

Follow `scripts/WorkbenchGame/GC_MissionTemplatePlugin.c` (**GC → Spawn GC Lobby Game Mode**) or its equivalent via Reforger MCP. The plugin can start New World and does not save. Place one `{A79C4E0A43DEB821}Prefabs/MP/Modes/GC_LobbyGameMode.et` with a terrain-matched `SCR_AIWorld` alongside it. Verify navigation on the selected terrain. The plugin maps Eden, Arland and Cain explicitly and discovers other candidates.

The mode inherits `GameMode_Lobby.et` and bundles perception, faction manager, chat and radio. Avoid duplicates. The plugin disables bundled perception on the instance if the terrain supplies it. Check the [faction manager](#faction-manager) for side or alliance changes.

Keep systems in `default.layer`. Organize other layers by side or purpose. Give referenced entities unique names. Set [starting conditions](#time-and-weather) via `SCR_TimeAndWeatherHandlerComponent` or a coordinated mission event. The cloud preview is editor-only. Save, reload, inspect the diff and remove test/demo content.

## Faction manager

In World Editor expand the placed GC Lobby mode, then its inherited `SCR_FactionManager` and **Factions**. Use that single instance. Resolve `FactionManager_Lobby.et` through `FactionManager_Editor.et` with the actual mounted providers. Saving a loadout assigns affiliation but does not register a faction.

- **Existing faction.** Match the effective `FactionKey`, even when the folder or display name differs. Reuse the entry. For this scenario change only needed fields on the placed instance, such as alliances or the [common radio net](#group-radio-presets). Leave correct inherited settings alone.
- **Mission-only faction.** When a distinct identity is needed just here, create a child faction config with a new GUID and unique key under the mission. Add it to this instance's Factions list, preserving inherited entries. Public Enemies does this for Federal Agents and Mobsters. Different kit alone needs only a [local loadout](content.md#customize-only-where-needed).
- **Reusable faction.** Define its config in GC Units and register it once in Units' `Prefabs/MP/Managers/Factions/FactionManager_Editor.et`. Keep mission assets, alliances and net choices out of shared defaults. Check existing consumers and avoid registering the same key again locally.

Inspect `m_aFriendlyFactionsIds` in both directions. For friendly civilians include CIV on each relevant side and those keys on CIV. Check inherited allies before appending or replacing lists. Chalk Line shows reciprocal additions. Configure relations in data, never by mission script.

Check the saved diff for unintended shared edits. Each used key should resolve to exactly one manager entry. Match it across group and character affiliations, briefings, markers, zones and outcomes. Check playable slots separately. At the [appropriate pass](../SKILL.md#when-to-test) confirm affected slotting, AI reactions and side visibility. Investigate unmatched keys before submission.

## Time and weather

Default to random daylight and varied compatible weather. Work back from the latest extraction using the map, date, acceleration and setup. Preserve a defining dawn, night or storm by varying within it or fixing only what matters. Offer admin **Night** when both sides can navigate, identify targets, fly and complete tasks with their actual equipment. Check illumination, sensors and [optics asymmetry](balance.md). Into the Dust couples evening with equipment changes.

- For daylight use a bounded, non-wrapping `m_bRandomStartingDaytimeRange` on `SCR_TimeAndWeatherHandlerComponent`. Hours and minutes roll separately. Unrestricted `m_bRandomStartingDaytime` includes night. Use `m_bRandomStartingWeather` only if every map preset works. Check header overrides and subsequent weather progression.
- Where combinations matter, select one authored time/weather pair from the allowed set for the chosen mode. A one-shot `GC_RandomEventGroup` whose child events each run a `GC_WeatherAction` can apply these pairs. Check preset names against the world. Avoid competing start rolls or a surprise change after planning. Keep a playable fallback.

## Group radio presets

On the mission instance of the Lobby mode, expand the inherited faction manager. Set the relevant faction's `m_iFactionRadioFrequency` in kHz for the common net. Set each playable group's `m_iGroupRadioFrequency` for its own net. Use distinct, tunable frequencies. The native wheel reads these two sources. Changing a dial alone cannot create a wheel entry. Do not create dummy groups.

In the group's **GC Lobby** category, add one `GC_GroupRadioPreset` to `m_aGC_RadioPresets` per radio prefab and channel. Pick the exact prefab in the loadout, use a channel number starting at 1 and check `m_bFactionNet` for the faction net. Leave it unchecked for the group net. For example, set faction 48000 and squad 49000, then target the handheld on channel 1 for the group and the command radio on channel 1 for the faction. Set up the equipment in the loadout first. Matching uses the exact resource GUID, so check variants, channel count and tuning range.

Lobby applies the preset at slot spawn. It does not issue missing equipment, monitor inventories or reset manual tuning. Leave the list empty for native behavior. Keep scripts that request mission events read-only with respect to radio state. For a mission-specific call, use a `GC_MissionRadioCallComponent` on the mode, validate the caller, faction, powered dial and event state on the server, and call `RequestMissionRadioCall()` on the owning Lobby controller.

For live radio checks, sample a normal and command slot. Check faction keys, starting channels, wheel labels and cycling both ways. Retune manually, wait and confirm the setting holds. Expand to late join, replacement bodies, remote reception or an unconfigured control only for affected behavior. Record results and gaps in the PR.

## Setup and AO

Leave [room to maneuver](design.md#leave-room-to-maneuver) inside the enforced AO. Use closed polygons from `Prefabs/Logic/Mission/`. Inspect the relevant component on the placed instance.

- **SetupZone.et** enrolls eligible players starting inside on first observation in Match. Set `m_aFactionKeys` (empty allows all), `m_fDuration` (1–3600 seconds), safe start and behavior. SOFT uses an outside deadline, HARD returns players and FREEZE prevents movement. Test spawn edges, vehicle occupants and release. Setup consumes Match time. Choose whether the objective clock includes it.
- **AOLimit.et** enforces a continuing XZ boundary. Choose applicable factions, inside or inverted, priority and return or grace behavior. Limits combine. Equal priority favors hard return, then the earliest soft deadline. Check passengers, exemptions and re-entry.
- **Map appearance.** The AO prefab disables its `GC_MapShapeComponent`. On that component set `m_bEnabled 1`, `m_bAutoFrameMap 1`, `m_bFactionColor 0` and `m_LineColor 0 0 0 1`. For Arland-style outside shading enable `m_bFillEnabled` and `m_bInvertFill` with black `m_FillColor` (Arland alpha 0.906). Keep the usable interior clear. Inverting visual fill does not invert enforcement. Check both visibility and enforcement filters.
- Verify framing in lobby, briefing and first in-game map open. All visible opted-in shapes contribute to framing. Later openings preserve player pan and zoom. Check `scripts/Game/Map/GC_MapShapeComponent.c`, `Setup/GC_SetupZoneEntity.c` and `AO/GC_AOLimitEntity.c` under Game.

## Standard GC briefings

Use the [briefing outline](../assets/briefings/template.md) for prose. Take default titles and relative order from `worlds/TemplateMission/TemplateMission_GC_Settings.et`. Keep working layouts. Preserve referenced orders when combining pages. Omit Comsig if nets are unverified or the radio UI already supplies everything needed.

Check orders against the roster, setup and ending logic. Verify which clock includes setup. Follow the [GC guidelines](https://github.com/Global-Conflicts-ArmA/gc-reforger-missions/wiki/Mission-guidelines) for player-facing notes.

Set the title once in `m_sTitle`. Start `m_sContent` with useful text. Break up dense prose using short paragraphs, selective bold labels and one line per asset or net. Use native rich text such as `<p><b>Last report</b><br/>Two trucks crossed at dawn.</p>` outside interactive paragraphs. Check the rendered result. Never repeat the category heading.

### Audience and verification

Author `GC_Briefing` entries on `GC_LobbyManager.m_aBriefings` with `m_sTitle`, `m_sContent` and globally unique `m_iOrder` values (0–32, at most 32 entries total). Use one Summary for unassigned viewers (`LISTED_AND_UNASSIGNED`, no keys). For co-op, give the remaining pages to the playable faction. For TvT, share identical pages only where both sides may see every detail. Give distinct versions separate orders and faction keys, for example 1–5 and 10 for one side, 11–15 and 20 for the other. Preserve existing indices referenced by scripts or actions.

Read the unassigned preview and each side's pages in display order. Can the player identify the task and essential constraints without learning how events will unfold? Verify each claim against the roster, radio settings and actual mission logic. Check the rendered text for invalid tags, unresolved links and placeholders. Only one paragraph per page may contain `<marker>`, `<link>`, `<action>`, `<u>`, `<s>` or `<size>`, and it cannot mix them with other tags such as `<b>`. Remove a broken link if plain text is sufficient.

Check `scripts/Game/Briefing/GC_Briefing.c`. `DEFAULT` without keys includes everyone. With `m_aFactionKeys` it targets listed factions. `LISTED_AND_UNASSIGNED` with no keys reaches only unassigned viewers. `ASSIGNED` reaches any assigned faction regardless of list. `HIDDEN` suppresses the entry. `m_eShowAtGameModeState` sets an inclusive phase threshold. `m_bInvertGameModeState` hides from that phase onward.

### Marker links and live checks

- Start with each side's own spawn or assembly area and its known objective points or search areas. Account for existing map symbols before adding markers. Add another only for a distinct navigation or coordination need. Match precision to intelligence. Never reveal an ambush, actual hidden target or enemy start through an icon, label, shape or link.
- Check who sees each mark and when. Every reader of a link must be allowed to see its destination in that phase. Share only information all viewers know. Link a place naturally where the orders first use it if map focus helps. Skip repeat mentions and standalone lists of links. Check unassigned, each faction and relevant later views at normal briefing zoom for clutter and overlap.
- Keep the task and friendly composition readable without a link. If a map link is useful, use the exact entity name and put the interactive text inside a single plain paragraph, for example `<p>Meet at the <marker name="RelayPoint">relay</marker>.</p>`. Escape quotes in serialized resources. A bare marker outside `<p>…</p>` can replace the entire page with “Invalid GC Lobby briefing interaction tag.” Check `scripts/Game/UI/Briefing/GC_BriefingInteractiveRenderer.c` when troubleshooting.
- Use `MapMarker.et` with `GC_BriefingMarkerComponent`. Check imageset quad, label, rotation, color and size. The map draws the icon at the entity's yaw minus 90 degrees, so an upright icon needs `angleY 90`. A marker without angles lies on its side. For private intel enable `m_bRestrictToListedFactions` and `m_bHideWithoutFaction`, populate `m_aFactionKeys` and check phase gating. `GC_MapMarkerVisibilityAction` updates named markers while respecting phase rules.
- Reuse the current project, world and Play session for briefing checks. Compare the visible tabs and text with the saved orders, content and audience. For stale pages, check the loaded addon, inherited pages and runtime updates first. Preserve unsaved work and refresh in place. Reopen the affected world or restart Play only if required to load the changes.
- During live checks inspect affected pages and verify that the category title appears once and the body begins with useful information. Exercise links, check logs for interaction errors and confirm no briefing reveals event times, barrage placement or other surprises. Check unassigned, faction, spectator and late-join views as relevant. State any missing live coverage.

The [first mission guide](https://docs.google.com/document/d/1yRKSkQ0XSYyxI8OqAjnzKEY8OA1gKogqq4VydXl47OY/edit) Part V and [wiki testing guide](https://github.com/Global-Conflicts-ArmA/gc-reforger-missions/wiki/Testing-your-mission) inform these audience checks. Use current GC components in place of legacy PS prefabs.

## Examples to consult

Follow the header's World through layers and prefab parents. `$grp` can hold multiple instances and `+` can extend inherited lists.

- **Lobby** `worlds/examples/arland/Arland_Lobby_Layers/default.layer` shows the mode, nested Arland AI world, six briefing demos, marker links, HARD setup, shaded AO and playable groups. Use current sibling AI placement for new worlds. The objective marker and radius still need logic. Eden's separate managers are an older experiment.
- **Missions** `worlds/TemplateMission/` provides layers and briefing order. If duplicating, follow its READ ME, give settings a fresh identity and retarget the mode. Never edit the shared example.
- `Missions/anteante101/BlackestNight.conf` shows inline metadata, random events and spawns. Verify scheduling and live slots. `Missions/arc/LastBastion.conf` shows a separate catalogue, additive events and announce-only results. Check the actual ending. Compare `Missions/Perfk/RaceDayKunar.conf` and `RaceDayRuha.conf` for different providers on similar missions.
