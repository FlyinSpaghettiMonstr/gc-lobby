---
name: gc-missions
description: Find the right Global Conflicts GitHub project and branch, make GC Website 2 changes, sync GC mods on contributor branches, or work on GC Lobby, Tools, Core, Units, Missions, Workshop and other GC projects. Design, build, port, test, review and submit Arma Reforger missions. Use $reforger for generic modding.
---

# GC Missions

## GC project directory

Choose the owner by what changes. Verify the checkout's origin, working tree and branch, then read its instructions and README. Use the development targets below even when GitHub defaults to `master`. Reforger checkouts normally sit beside `gc-lobby` in `~/Documents/My Games/ArmaReforgerWorkbench/addons/`. Split cross-project changes by owner and test the handoff.

| Project on GitHub | Target | Owns |
| --- | --- | --- |
| [GC Website 2](https://github.com/burn0ut7/GC-Website-2) | `main` directly | Current website, pages, APIs, database, worker, accounts, events, mission catalogue, server integration and offline map extractor. |
| [GC Lobby](https://github.com/burn0ut7/gc-lobby) | `main` directly | Game mode, roles, briefing, match and AAR. Also GC Tools, Workbench authoring plugins, installers, mission launcher and this skill. |
| [GC Missions](https://github.com/Global-Conflicts-ArmA/gc-reforger-missions) | `dev` | Scenario worlds, layers, headers, catalogues, one-off prefabs, loadouts, data and scripts. |
| [GC Units](https://github.com/Global-Conflicts-ArmA/gc-reforger-units) | `dev` | Reusable factions, groups, characters, vehicles, equipment and loadouts. |
| [GC Core](https://github.com/Global-Conflicts-ArmA/gc-reforger-core) | `dev` | Shared configuration and integrations. Changes to third-party behavior or UI, even when specific to Lobby matches. |
| [GC Workshop](https://github.com/burn0ut7/gc-reforger-workshop) | `dev` | Collection dependency declarations only. Scripts, assets and gameplay settings belong with their owners. |
| [GC Training](https://github.com/Global-Conflicts-ArmA/gc-reforger-training) | `master` | Standalone Reforger training resources and scenarios. |
| [GC Suppression](https://github.com/burn0ut7/GC-Suppression) | `dev` → `main` | Suppression mechanics, ammunition response and visual effects. Core owns GC-specific integration. |

See [other GC projects](references/projects.md) for standalone addons, community services, earlier websites, Arma 3, forks and private project lookup. For work outside mission authoring, follow the owning project's workflow. Apply only the relevant sections below.

**Website changes.** Default to GC Website 2 at `~/Documents/VS/GC-Website-2` unless the request names an earlier site. Work from that checkout on `main`. Follow its `AGENTS.md` for implementation, testing and delivery. Skip mod sync, Workbench and mission submission for site-only work. Keep website, Lobby and Reforger MCP implementations separate.

**Example.** A mission card's layout belongs to Website 2. An incorrect value in the saved mission header belongs to Missions. A bug generating that field belongs to Lobby's authoring tools.

## Reforger mission workflow

**[Sync the active mod branches](references/mods.md#sync-active-branches)** before starting or resuming substantive mission work, including existing missions. Check Core, Units, Missions, Workshop and Lobby. For standalone mod work, check only the relevant checkouts. Compare the actual contributor branch with the canonical target above and integrate safe updates into that branch. Updating a separate local `dev` leaves the contributor behind.

Reuse successful fetches across chats for 8 hours. Recompare locally after a branch switch or resolved blocker. Refresh at the next work milestone when stale and [before final verification](references/mods.md#sync-active-branches). Skip routine prompts, commands and read-only questions. Honor explicit sync requests immediately.

Keep Workbench and World Editor at full native resolution throughout launch, Play, Reload and capture. Preserve the monitor, maximized state, window bounds, dock layout and UI scale. For MCP screenshots use `maxDimension=3840` and verify that output dimensions match the source. If the source exceeds the capture limit, report it and leave the editor unchanged. Only change resolution when Gray explicitly requests it.

Use **$reforger** for source research, scripting, Workbench and live verification. Use Reforger MCP directly. Never use Computer Use or desktop-control substitutes. Preserve existing work and respect the requested scope.

**Local files.** Keep all non-Reforger mission work (notes, documents, references, drafts, scratch scripts, screenshots, logs and reports) under one local folder, `gc-reforger-missions/external/`. Use per-mission subfolders as useful. Before writing, ensure the Missions root `.gitignore` contains `/external/`, verify with `git check-ignore` and create the folder if absent. Never use Lobby's tracked `external/` for these files. Keep required game assets, metadata and catalogues in their native locations.

**Test cleanup.** Track the exact paths of temporary files and test addons you create for the current change. When testing ends or pauses without a concrete follow-up, remove only those items. Keep useful regression tests and intentional history. Check contents, references and active use first. Preserve anything pre-existing, shared, in use, changed by others or of uncertain ownership. Never sweep the Workbench addons folder.

## Mission checks

The mission maker can explicitly override any of this skill's mission choices or checks in chat. Apply the exception to that mission, note the tradeoff and mark skipped checks untested. Repository requirements and permission to publish remain separate.

- **Play the mission.** Use one [Dedicated Server Tool pass](references/verification.md#dedicated-server-tool-pass) on the final saved candidate. Check each team's briefing and map, deployment, AO, key events and an ending. Expand where the risk warrants it. Before submission, direct push or PR, require a player in playable `GAME` and resolve major defects.
- **Choose for the player experience.** Seek out mods that make the mission more engaging and distinctive. Use [download size and dependencies](references/mods.md#measure-what-players-would-add) to break ties between equally good options. Get [chat approval](references/mods.md#addon-approval) for addons outside the official GC list.
- **Justify custom behavior.** Prefer existing GC settings, events and actions. When they cannot express a scenario rule, [subclass `GC_MissionScript`](references/logic.md#extension-boundary) in Missions and select it explicitly in that mission. This is a supported Lobby extension point. Review what the script changes, [test its cost and cleanup](references/verification.md#prove-the-actual-mission) and keep it [isolated](#mission-isolation).
- **Review every Missions PR.** [Disclose and check scripts and prefabs](references/submission.md#script-and-prefab-review) before submitting, updating, approving or merging. Missing disclosure, unapproved addons and shared overrides block acceptance.

## Mod scope

Use existing Lobby capabilities for scenario rules. Extend Lobby when the mode itself needs a capability. Recheck [ownership](#gc-project-directory) when scope changes and before delivery.

**Never mod or override an existing prefab in GC Missions.** For a mission-specific variant, inherit from or duplicate the source into a new resource with its own path and GUID. Reference the variant from the mission. Verify the source stays unchanged and still resolves for other consumers.

**Mission input exception.** Reuse existing actions, player bindings and control hints first. For handheld gadgets, check `GadgetActivate` and `GadgetCancel` before assigning mouse buttons. If a mission needs an additional binding, including for a third-party feature, use the single addon-level `Configs/System/chimeraInputCommon.conf` in GC Missions. Reuse equivalent actions across missions. Never create per-mission input config overrides.

Activate controls only for the relevant mission and interaction. Release listeners on exit and verify normal controls and hints in other missions. This exception covers input configuration only. Pack-wide remaps and third-party behavior changes still belong in Core.

**If no scope fits, redesign the feature within the mission first.** For an exceptional case that warrants a separate custom mod, explain why it is needed, any viable in-scope alternative, who must download and load it separately, and what it means for server setup, distribution, updates and maintenance. Always wait for explicit user confirmation of the custom mod and those implications before creating it or making the mission depend on it. A feature request alone is insufficient. Continue independent in-scope work while waiting.

## Mission isolation

**An individual mission owns only its scenario.** Mounting GC Missions, playing another mission on the same terrain or running a different game mode must leave existing behavior unchanged. A mission may use another mod's supported features on its own entities. Changing that mod's behavior, shared defaults or other consumers is outside mission scope, even if the change would help this scenario. Route genuinely shared work to its owner for separate review.

**Shared unit exception.** Search GC Units first and reuse what fits. If a missing faction or unit would serve other mission makers, [build it as modular GC Units content](references/content.md#customize-only-where-needed) and reference it from the mission. Keep one-off variants, loadouts and gear in the mission's world folder. Scenario logic and objectives stay local.

Prefer components placed in the mission world and mission-local resources with unique identities. Keep global overrides, shared class patches, automatic startup work and persistent changes to player or server settings out of missions. The input exception above permits declarations only. Tie effects to the active scenario and release them on exit.

Do not use `modded class` in Missions, including extensions that only add fields, methods or RPCs to Lobby or engine classes. An override of a supported callback on a new mission-owned subclass is permissible only on explicitly opted-in instances. Never depend on another scenario's injected fields, patches or internal static state. A runtime guard or disclosure does not make a shared patch acceptable.

Check what scripts change even without overrides. Author group frequencies and loadouts in data. A scenario may read the selected frequency to trigger an airlift. Do not script radio issuance or retuning across player inventories, change keys, mute or route voice, or replace shared damage, respawn, spectator, faction or phase behavior. Remove unnecessary changes. Route missing mode features to GC Lobby for separate review as opt-in capabilities, third-party patches and pack-wide behavior to Core, and shared equipment to Units.

Apply the [mission isolation checks](references/verification.md#mission-isolation) during design, review and before submission, push or merge. Block changes that leak beyond the scenario or lack evidence for affected shared behavior. Passing dependency checks alone does not establish runtime isolation.

## Optional mission dependencies

GC Missions must compile and load with its declared dependency chain alone. Mission headers can require extra addons for individual scenarios. Every mounted script module compiles before scenario selection, including files under an author's mission folder. A runtime guard, a header entry or membership in a Workshop collection cannot supply a missing compile-time symbol.

Keep scenario logic self-contained in GC Missions. If an optional API would require a compatibility addon, first redesign the interaction using baseline behavior or mission resources. Reserve compatibility addons for a specific modpack or exceptional mission with explicit approval under Mod scope.

During design, authoring, review and **before merging or pushing**, apply the [dependency isolation checks](references/mods.md#dependency-isolation) to script, manifest and shared startup changes. Block submission and merge if the baseline fails or the candidate lacks isolation evidence. Keep optional providers out of the shared manifest.

## Creator folders

Put new GC Missions content under the creator's name. Use their existing spelling and capitalization as the first folder after the required resource or script module root, before the mission name. Confirm the creator if unclear.

- Use `worlds/<Author>/<Name>/<Name>.ent`, `Missions/<Author>/<Name>.conf` and `Scripts/Game/<Author>/<Name>/*.c`.
- Keep one-off prefabs under `worlds/<Author>/<Name>/Prefabs/`. Use **Save to → World** for mission-only loadouts and their gear. Keep generated companions with their resources.
- Apply the creator rule to configs, previews and other mission assets. Shared GC Units content follows its faction and unit folders. Preserve existing paths and identities unless a migration is requested.

## Mission guides

Read all matching sections before acting and revisit the table when scope changes. Keep links current.

| Task | Guide |
| --- | --- |
| Start a design, build, port or review | [GC standards](references/standards.md) |
| World, AO, setup or map | [Lobby and worlds](references/lobby.md) |
| Radio presets, platoon nets or radio wheel | [Group radio presets](references/lobby.md#group-radio-presets) |
| Write or debug briefings | [Page defaults](references/lobby.md#standard-gc-briefings), [live checks](references/lobby.md#marker-links-and-live-checks) |
| Factions, units, slots, loadouts, vehicles or AI | [Units and placement](references/content.md). Show each squad's [allocated vehicle prefabs and quantities](references/content.md#squad-vehicle-previews) on its slotting header. |
| Replayability, random events or AI reactions | [Dynamic missions](references/dynamic.md) |
| Conditions, timers, objectives or outcomes | [Mission logic](references/logic.md) |
| Dependencies, download size or Workshop preview | [Mods](references/mods.md) |
| Port or reconcile examples | [Sources and migration](references/sources.md) |
| Create or refresh mission headers, save, register, test or deliver | [Verification](references/verification.md) |
| Change shared mods or submit a PR | [Submission](references/submission.md) |

## Mission delivery

Keep the Lobby addon's Dev identity. Prefer existing capabilities, active source, resolved resources and live behavior when examples disagree.

**Last authoring step before delivery, push or PR.** For every new or updated mission, use the [Create Mission Data workflow](references/verification.md#save-and-register). Run `mission_data.py choices`, review the create or refresh request with `--dry-run`, then stage it, reload through Reforger MCP and run `finish`. Require native success and verify the saved fields, roster and addon scan against the final mission. Repeat after any mission change.

For a build, deliver a saved playable mission. Check the result against the standards and applicable verification steps. Fix unexplained deviations in scope or flag them in a review. Retest changes and distinguish evidence from untested assumptions.

Require strong evidence for shared changes. Verify the script and prefab inventory and chat approvals, then preview extra addons before submission. Include the preview and every related PR URL in the mission PR body and verify it afterward. Keep publishing, merging and deployment separate from mission creation.
