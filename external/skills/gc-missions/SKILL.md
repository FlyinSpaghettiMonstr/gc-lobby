---
name: gc-missions
description: Find the right Global Conflicts GitHub project and branch, make GC Website 2 changes, sync GC mods on contributor branches, or work on GC Lobby, Tools, Core, Units, Missions, Workshop and other GC projects. Design, build, port, test, independently review and submit Arma Reforger missions and PRs. Check mission scope and performance before push. Use $reforger for generic modding.
---

# GC Missions

## GC project directory

Choose the owner by what changes. Verify the checkout's origin, working tree and branch, then read its instructions and README. Keep Lobby's Dev identity. Prefer active source, resolved resources and live evidence over conflicting examples. Use the development targets below even when GitHub defaults to `master`. Reforger checkouts normally sit beside `gc-lobby` in `~/Documents/My Games/ArmaReforgerWorkbench/addons/`. Split cross-project changes by owner and test the handoff.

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

## Mission routing

Pick the task first. Read only the linked sections needed for the change. Revisit the route if the task changes.

| Request | Start here |
| --- | --- |
| Review my mission, check performance or scope, assess one or many PRs | [Mission review](references/review.md). Read-only by default. Inspect without syncing or launching tests unless requested. Assess merge readiness from evidence and report gaps. |
| Develop a concept or plan a new mission | [Design](references/design.md), then a [terrain map and short plan](references/concept.md) for the selected idea. Skip the map for quick brainstorming or routine edits. |
| Build, port, edit or fix | Default to [iteration](#when-to-test). Open only the [topic guides](#mission-guides) for the change. Apply [scope rules](references/scope.md) to assets, dependencies and custom behavior. |
| Test a behavior or export a header | Use the [focused check](#when-to-test) or [export steps](references/verification.md#save-and-register) requested. |
| Finalize a build, push or submit | [Finalize](#when-to-test), [review](references/review.md), then [submit](references/submission.md#route-and-submit) only when authorized. Hold on blockers and include the AI verdict. |

## When to test

This decides **when** to verify missions. Topic guides and $reforger describe **how**. Their Play, export and capture steps apply only when selected here. Completing a request, saving or reviewing a diff does not finalize a mission.

- **Iterate by default.** Inspect changed data and references. Batch edits. Use a targeted saved-file check for uncertain wiring or one compile check per coherent script change. Skip automatic exports, broad scans, editor launches and gameplay tests.
- **Focus when needed.** For a requested test, meaningful behavior change or unresolved runtime risk, identify the question and the observation that settles it. Use the cheapest adequate check, reuse a running session and stop when answered. Expand only for linked risks or broad integration changes. Capture only necessary views and relevant log lines.
- **Finalize** for a requested finished playable build, push or submission. Verify [mission data](references/verification.md#save-and-register) and cover the [dedicated pass](references/verification.md#dedicated-server-tool-pass) once across all applicable checks.

**Reuse by impact.** Compare the tested inputs with the candidate. Keep evidence for unchanged behavior, including across commits. Refresh generated data only if its inputs changed or are uncertain. Retest affected paths and dependents. At finalization repeat the full pass only for missing or unreliable baseline evidence or broad impact. Honor explicit test requests. Record what was reused, newly checked or still unknown. Never claim a rerun that did not happen.

## Reforger mission workflow

**[Sync the active mod branches](references/mods.md#sync-active-branches)** before substantive build milestones. Skip routine edits. Check Core, Units, Missions, Workshop and Lobby. For standalone mod work, check only the relevant checkouts. Compare the actual contributor branch with the canonical target above and integrate safe updates into that branch. Updating a separate local `dev` leaves the contributor behind.

Reuse successful fetches across chats for 8 hours. Recompare locally after a branch switch or resolved blocker. Refresh when stale at the next milestone or [final verification](references/mods.md#sync-active-branches). Skip read-only questions. Honor explicit sync requests immediately.

Keep Workbench and World Editor at full native resolution throughout launch, Play, Reload and capture. Preserve the monitor, maximized state, window bounds, dock layout and UI scale. For MCP screenshots use `maxDimension=3840` and verify that output dimensions match the source. If the source exceeds the capture limit, report it and leave the editor unchanged. Only change resolution when Gray explicitly requests it.

Use **$reforger** for source research, scripting, Workbench and live verification. Use Reforger MCP directly. Never use Computer Use or desktop-control substitutes. Preserve existing work and respect the requested scope.

**Local files.** Keep all non-Reforger mission work (notes, documents, references, drafts, scratch scripts, screenshots, logs and reports) under one local folder, `gc-reforger-missions/external/`. Use per-mission subfolders as useful. Before writing, ensure the Missions root `.gitignore` contains `/external/`, verify with `git check-ignore` and create the folder if absent. Never use Lobby's tracked `external/` for these files. Keep required game assets, metadata and catalogues in their native locations.

**Test cleanup.** Track the exact paths of temporary files and test addons you create for the current change. When testing ends or pauses without a concrete follow-up, remove only those items. Keep useful regression tests and intentional history. Check contents, references and active use first. Preserve anything pre-existing, shared, in use, changed by others or of uncertain ownership. Never sweep the Workbench addons folder.

## Mission checks

The mission maker can explicitly override any of this skill's mission choices or checks in chat. Apply the exception to that mission, note the tradeoff and mark skipped checks untested. Repository requirements and permission to publish remain separate.

- **Choose for the player experience.** Seek out mods that make the mission more engaging and distinctive. Use [download size and dependencies](references/mods.md#measure-what-players-would-add) to break ties between equally good options. Get [chat approval](references/mods.md#addon-approval) for addons outside the official GC list.
- **Justify custom behavior.** Prefer existing GC settings, events and actions. When they cannot express a scenario rule, [subclass `GC_MissionScript`](references/logic.md#extension-boundary) in Missions and select it explicitly in that mission. This is a supported Lobby extension point. Review what the script changes, [test its cost and cleanup](references/verification.md#prove-the-actual-mission) and keep it [isolated](references/scope.md#mission-isolation).

> You are forbidden from doing unnecessary work. You should not be doing frame based or repeat timing work unless absolutely necessary. You need to use an event-driven system.

Keep behavior local to the selected mission. No shared patches, existing prefab overrides or optional compile-time requirements. Follow the [scope rules and narrow exceptions](references/scope.md).

## Creator folders

Put new GC Missions content under the creator's name. Use their existing spelling and capitalization as the first folder after the required resource or script module root, before the mission name. Confirm the creator if unclear.

- Use `worlds/<Author>/<Name>/<Name>.ent`, `Missions/<Author>/<Name>.conf` and `Scripts/Game/<Author>/<Name>/*.c`.
- Keep one-off prefabs under `worlds/<Author>/<Name>/Prefabs/`. Use **Save to → World** for mission-only loadouts and their gear. Keep generated companions with their resources.
- Apply the creator rule to configs, previews and other mission assets. Shared GC Units content follows its faction and unit folders. Preserve existing paths and identities unless a migration is requested.

## Mission guides

| Task | Guide |
| --- | --- |
| Design, build or port | [GC standards](references/standards.md). For new concepts or gameplay changes start with [player decisions](references/design.md). |
| Tune forces, optics, assets or time | [Balance and pacing](references/balance.md). Read the relevant mode and shared checks. |
| World, AO, setup or map | [Lobby and worlds](references/lobby.md) |
| Radio presets, platoon nets or radio wheel | [Group radio presets](references/lobby.md#group-radio-presets) |
| Write or revise briefings | [Flexible outline](assets/briefings/template.md) and the closest example. For implementation see [Lobby fields](references/lobby.md#standard-gc-briefings). |
| Plan markers, check fog of war or debug links | [Audience](references/lobby.md#audience-and-verification), [map and live checks](references/lobby.md#marker-links-and-live-checks) |
| Factions, units, slots, loadouts, vehicles or AI | [Units and placement](references/content.md). Show each squad's [allocated vehicle prefabs and quantities](references/content.md#squad-vehicle-previews) on its slotting header. |
| Replayability, commander/admin choices, random time and weather, events or AI reactions | [Dynamic missions](references/dynamic.md) |
| Conditions, timers, objectives or outcomes | [Mission logic](references/logic.md) |
| Dependencies, download size or Workshop preview | [Mods](references/mods.md) |
| Port or reconcile examples | [Sources and migration](references/sources.md) |
| Final gameplay pass | [Dedicated verification](references/verification.md#dedicated-server-tool-pass) |
| Propose a shared mod change | [Submission](references/submission.md) |

Check the applicable standards before delivery. Publishing, merging and deployment require separate authorization.
