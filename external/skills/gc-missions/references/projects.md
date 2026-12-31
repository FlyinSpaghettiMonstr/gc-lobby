# GC Reforger projects

## GC project directory

Choose the owner by what changes. Verify the checkout's origin, working tree and branch, then read its instructions and README. Keep Lobby's Dev identity. Prefer active source, resolved resources and live evidence over conflicting examples. Use the development targets below even when GitHub defaults to `master`. Reforger checkouts normally sit beside `gc-lobby` in `~/Documents/My Games/ArmaReforgerWorkbench/addons/`. Split cross-project changes by owner and test the handoff.

| Project on GitHub | Target | Owns |
| --- | --- | --- |
| [GC Website 2](https://github.com/burn0ut7/GC-Website-2) | `main` directly | Current website, pages, APIs, database, worker, accounts, events, mission catalogue, server integration and offline map extractor. |
| [GC Lobby](https://github.com/burn0ut7/gc-lobby) | `main` directly | Game mode, roles, briefing, match and AAR. Also GC Tools, Workbench authoring plugins, installers, mission launcher and this skill. |
| [GC Missions](https://github.com/Global-Conflicts-ArmA/gc-reforger-missions) | `dev` | Scenario worlds, layers, headers, catalogues, one-off prefabs, loadouts, data and scripts. |
| [GC Units](https://github.com/Global-Conflicts-ArmA/gc-reforger-units) | `dev` | Reusable factions, groups, characters, vehicles, equipment and loadouts. |
| [GC Core](https://github.com/Global-Conflicts-ArmA/gc-reforger-core) | `dev` | Shared configuration and integrations. Changes to third-party behavior or UI, even when specific to Lobby matches. See [modpack compatibility](submission.md#modpack-compatibility) for shared behavior. |
| [GC Workshop](https://github.com/burn0ut7/gc-reforger-workshop) | `dev` | Collection dependency declarations only. Scripts, assets and gameplay settings belong with their owners. |
| [GC Training](https://github.com/Global-Conflicts-ArmA/gc-reforger-training) | `master` | Standalone Reforger training resources and scenarios. |
| [GC Suppression](https://github.com/burn0ut7/GC-Suppression) | `dev` → `main` | Suppression mechanics, ammunition response and visual effects. Core owns GC-specific integration. |

**Website changes.** Use GC Website 2 at `~/Documents/VS/GC-Website-2` for Reforger site features, mission data and replays. Work from that checkout on `main`. Follow its `AGENTS.md` for implementation, testing and delivery. Skip mod sync, Workbench and mission submission for site-only work. Keep website, Lobby and Reforger MCP implementations separate.

**Example.** A mission card's layout belongs to Website 2. An incorrect value in the saved mission header belongs to Missions. A bug generating that field belongs to Lobby's authoring tools.

## Standalone Reforger addons

Check contribution rules before choosing a base.

| Project on GitHub | Default | Scope |
| --- | --- | --- |
| [gc-line-of-sight](https://github.com/Global-Conflicts-ArmA/gc-line-of-sight) | `master` | Line-of-sight tool. |
| [gc-splints](https://github.com/Global-Conflicts-ArmA/gc-splints) | `master` | Splint addon. |
| [gc-facepaint](https://github.com/Global-Conflicts-ArmA/gc-facepaint) | `master` | Face paint addon. |
| [gc-advance-and-secure](https://github.com/Global-Conflicts-ArmA/gc-advance-and-secure) | `master` | Advance and Secure game mode. |

## Finding another checkout

- Contributor forks can have different branches. For example, a fork of GC Units may default to `master` while the PR targets the organization's `dev`. Check both remotes.
- For private Reforger projects, consult the local `gc-reforger-missions/external/gc-projects-private.md` when available. Keep private details out of published files.
- If a project is missing or has moved, check the signed-in [GC organization](https://github.com/orgs/Global-Conflicts-ArmA/repositories) and [maintainer repositories](https://github.com/burn0ut7?tab=repositories). Verify the scope, upstream and branch before editing.
