# Mission boundaries

## Mod scope

Use existing Lobby capabilities for scenario rules. Extend Lobby when the mode itself needs a capability. Recheck [ownership](../SKILL.md#gc-project-directory) when scope changes and before delivery.

**Never mod or override an existing prefab in GC Missions.** For a mission-specific variant, inherit from or duplicate the source into a new resource with its own path and GUID. Reference the variant from the mission. Verify the source stays unchanged and still resolves for other consumers.

**Mission input exception.** Reuse existing actions, player bindings and control hints first. For handheld gadgets, check `GadgetActivate` and `GadgetCancel` before assigning mouse buttons. If a mission needs an additional binding, including for a third-party feature, use the single addon-level `Configs/System/chimeraInputCommon.conf` in GC Missions. Reuse equivalent actions across missions. Never create per-mission input config overrides.

Activate controls only for the relevant mission and interaction. Release listeners on exit and verify normal controls and hints in other missions. This exception covers input configuration only. Pack-wide remaps and third-party behavior changes still belong in Core.

**If no scope fits, redesign the feature within the mission first.** For an exceptional case that warrants a separate custom mod, explain why it is needed, any viable in-scope alternative, who must download and load it separately, and what it means for server setup, distribution, updates and maintenance. Always wait for explicit user confirmation of the custom mod and those implications before creating it or making the mission depend on it. A feature request alone is insufficient. Continue independent in-scope work while waiting.

## Mission isolation

**An individual mission owns only its scenario.** Mounting GC Missions, playing another mission on the same terrain or running a different game mode must leave existing behavior unchanged. A mission may use another mod's supported features on its own entities. Changing that mod's behavior, shared defaults or other consumers is outside mission scope, even if the change would help this scenario. Route genuinely shared work to its owner for separate review.

**Shared unit exception.** Search GC Units first and reuse what fits. If a missing faction or unit would serve other mission makers, [build it as modular GC Units content](content.md#customize-only-where-needed) and reference it from the mission. Keep one-off variants, loadouts and gear in the mission's world folder. Scenario logic and objectives stay local.

Prefer components placed in the mission world and mission-local resources with unique identities. Keep global overrides, shared class patches, automatic startup work and persistent changes to player or server settings out of missions. The input exception above permits declarations only. Tie effects to the active scenario and release them on exit.

Do not use `modded enum` or `modded class` in Missions, including extensions that only add fields, methods or RPCs to Lobby or engine classes. An override of a supported callback on a new mission-owned subclass is permissible only on explicitly opted-in instances. Never depend on another scenario's injected fields, patches or internal static state. A runtime guard or disclosure does not make a shared patch acceptable.

Check what scripts change even without overrides. Author group frequencies and loadouts in data. A scenario may read the selected frequency to trigger an airlift. Do not script radio issuance or retuning across player inventories, change keys, mute or route voice, or replace shared damage, respawn, spectator, faction or phase behavior. Remove unnecessary changes. Route missing mode features to GC Lobby for separate review as opt-in capabilities, third-party patches and pack-wide behavior to Core, and shared equipment to Units.

Apply the [mission isolation checks](verification.md#mission-isolation) during design, review and before submission, push or merge. Block changes that leak beyond the scenario or lack evidence for affected shared behavior. Passing dependency checks alone does not establish runtime isolation.

## Optional mission dependencies

GC Missions must compile and load with its declared dependency chain alone. Mission headers can require extra addons for individual scenarios. Every mounted script module compiles before scenario selection, including files under an author's mission folder. A runtime guard, a header entry or membership in a Workshop collection cannot supply a missing compile-time symbol.

Keep scenario logic self-contained in GC Missions. If an optional API would require a compatibility addon, first redesign the interaction using baseline behavior or mission resources. Reserve compatibility addons for a specific modpack or exceptional mission with explicit approval under Mod scope.

During design, authoring, review and **before merging or pushing**, apply the [dependency isolation checks](mods.md#dependency-isolation) to script, manifest and shared startup changes. Block submission and merge if the baseline fails or the candidate lacks isolation evidence. Keep optional providers out of the shared manifest.
