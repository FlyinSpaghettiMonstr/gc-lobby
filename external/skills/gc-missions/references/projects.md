# GC projects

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

See the tables below for standalone addons, community services, earlier websites, Arma 3, forks and private project lookup. For work outside mission authoring, follow the owning project's workflow. Apply only the relevant sections below.

**Website changes.** Default to GC Website 2 at `~/Documents/VS/GC-Website-2` unless the request names an earlier site. Work from that checkout on `main`. Follow its `AGENTS.md` for implementation, testing and delivery. Skip mod sync, Workbench and mission submission for site-only work. Keep website, Lobby and Reforger MCP implementations separate.

**Example.** A mission card's layout belongs to Website 2. An incorrect value in the saved mission header belongs to Missions. A bug generating that field belongs to Lobby's authoring tools.

## Other GC projects

The remaining tables list GitHub default branches. Check contribution rules before choosing a base. Archived projects are reference material.

## Standalone Reforger addons

| Project on GitHub | Default | Scope |
| --- | --- | --- |
| [gc-line-of-sight](https://github.com/Global-Conflicts-ArmA/gc-line-of-sight) | `master` | Line-of-sight tool. |
| [gc-splints](https://github.com/Global-Conflicts-ArmA/gc-splints) | `master` | Splint addon. |
| [gc-facepaint](https://github.com/Global-Conflicts-ArmA/gc-facepaint) | `master` | Face paint addon. |
| [gc-advance-and-secure](https://github.com/Global-Conflicts-ArmA/gc-advance-and-secure) | `master` | Advance and Secure game mode. |

## Community services and earlier applications

| Project on GitHub | Default | Scope |
| --- | --- | --- |
| [discord-bot](https://github.com/Global-Conflicts-ArmA/discord-bot) | `master` | Community Discord bot and commands. |
| [global-conflicts-website](https://github.com/Global-Conflicts-ArmA/global-conflicts-website) | `main` | Original Next.js site. Use for requests specific to that site or migration research. |
| [global-conflicts-site](https://github.com/Global-Conflicts-ArmA/global-conflicts-site) | `master` | Archived MEAN stack site. |
| [Global-Conflicts-Launcher](https://github.com/Global-Conflicts-ArmA/Global-Conflicts-Launcher) | `master` | Earlier Electron launcher. The Reforger mission launcher lives in GC Lobby. |
| [OCAP2-WEB](https://github.com/Global-Conflicts-ArmA/OCAP2-WEB) | `main` | OCAP playback web server fork. Current GC website replay work belongs in Website 2. |

## Arma 3 and related projects

| Project on GitHub | Default | Scope |
| --- | --- | --- |
| [Olsen-Framework-Arma-3](https://github.com/Global-Conflicts-ArmA/Olsen-Framework-Arma-3) | `master` | Olsen mission framework. |
| [MMFW](https://github.com/Global-Conflicts-ArmA/MMFW) | `master` | Mission Maker Framework addon based on Olsen. |
| [clientAddons](https://github.com/Global-Conflicts-ArmA/clientAddons) | `master` | Client-side GC addons. |
| [serverAddons](https://github.com/Global-Conflicts-ArmA/serverAddons) | `master` | Server-side GC addons. |
| [gc_websitefunctions_client](https://github.com/Global-Conflicts-ArmA/gc_websitefunctions_client) | `master` | Client addon for website integration. |
| [gc_website_functions](https://github.com/Global-Conflicts-ArmA/gc_website_functions) | `master` | Game addon and Python integration with the earlier website. |
| [gc_adminMessages](https://github.com/Global-Conflicts-ArmA/gc_adminMessages) | `main` | GC fork of Gruppe Adler admin messages. |
| [ACE3](https://github.com/Global-Conflicts-ArmA/ACE3) | `master` | Realism mod fork. |
| [cTab](https://github.com/Global-Conflicts-ArmA/cTab) | `master` | Commander's tablet, tracking and messaging fork. |
| [A3-Antistasi](https://github.com/Global-Conflicts-ArmA/A3-Antistasi) | `master` | Antistasi Community scenario fork. |
| [action-release-with-hemtt](https://github.com/Global-Conflicts-ArmA/action-release-with-hemtt) | `master` | GitHub Action fork for building and releasing Arma 3 mods. |

## Other community projects

| Project on GitHub | Default | Scope |
| --- | --- | --- |
| [Enigmatica6](https://github.com/Global-Conflicts-ArmA/Enigmatica6) | `master` | Minecraft modpack fork. |

## Finding another checkout

- Contributor forks can have different branches. For example, a fork of GC Units may default to `master` while the PR targets the organization's `dev`. Check both remotes.
- For private projects, consult the local `gc-reforger-missions/external/gc-projects-private.md` when available. Keep private details out of published files.
- If a project is missing or has moved, check the signed-in [GC organization](https://github.com/orgs/Global-Conflicts-ArmA/repositories) and [maintainer repositories](https://github.com/burn0ut7?tab=repositories). Verify the scope, upstream and branch before editing.
