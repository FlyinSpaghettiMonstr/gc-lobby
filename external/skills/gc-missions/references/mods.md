# Select, load and preview mission mods

## Sync active branches

Compare the active contributor branch to its canonical target. Update that branch in place. Check all five for mission milestones, only relevant checkouts for standalone mod work. Recompare locally after switching branches or resolving blockers.

From the GC Lobby root run `& ./external/skills/gc-missions/scripts/check_mods.ps1`. It checks the five [Dev checkouts](standards.md#project-and-review) against their [canonical targets](projects.md#gc-project-directory), even with a fork or no tracking branch. Use `-Only Units,Missions` to narrow scope. Verify actual mounts and check nonstandard paths directly with Git. Exit 0 means current, 2 means behind and 1 means at least one check failed. Read all rows.

- **Timing.** The helper caches the fetched tip per checkout and target for 8 hours and always compares the current HEAD. Use `-Final` before final export and testing, and again at submission if over an hour has passed. Use `-Fresh` on request or known upstream movement. A failed fetch leaves that mod unverified. Retry at the next checkpoint or once connectivity returns.
- **Protect work.** Before integrating, confirm the branch and HEAD still match. Stop that update for overlapping or unsaved edits, concurrent writes, an unfinished Git operation, a detached or unexpected branch, diverged shared branches, suspected squashes or conflicts. Never auto-switch, stash, reset, rebase, discard edits or push as part of sync. Group blockers with the branch, target, missing count if known and next action. Ask before resolving conflicts or squashes. Continue independent work.
- **Act on the result.** The helper only checks. For each row with missing commits and zero ahead, run `git merge --ff-only --no-squash --no-autostash --no-overwrite-ignore <tip>` in that checkout. For a clean personal branch with both counts positive, preflight `git merge-tree --write-tree HEAD <tip>`. If clean, merge the tip into that branch with `git merge --no-edit --no-squash --no-autostash --no-overwrite-ignore <tip>`. Preserve local commits and branch tracking.
- **Verify.** Require `git merge-base --is-ancestor <tip> HEAD` to succeed on the working branch. Reload affected content before testing. Repeat affected export and verification if inputs changed. Flag unresolved dependencies before relying on test results.

## Addon approval

Choose content for the gameplay, setting and atmosphere the mission maker wants. Consider mods from the outset. A single vehicle that makes an assault memorable can justify a large pack. For a minor prop with equally good alternatives, favor the smaller [actual download](#measure-what-players-would-add). Keep the better experience when quality differs.

1. Verify the current official player-facing GC Workshop collection and its explicit entries by GUID and version. Exclude the base game itself. Installed content, Dev manifests, other collections, previous missions and server availability do not establish membership. Treat unverified or transitive-only entries as requiring approval. Read-only research and diff inspection may proceed.
2. **Before downloading, mounting for the mission, authoring, porting, testing or retaining an unlisted requirement for submission**, ask the user in chat. Name each addon, GUID, what it adds to play, indirect requirements and estimated additional download or unknowns. Mention comparable in-pack options if any. Group requests when useful.

   > [Addon and GUID] is outside the official GC Workshop core pack. It gives players [benefit]. Everyone joining [mission] needs it and its dependencies. The estimated extra download is [size or unknown], depending on what's installed. Do you approve [named addons] for this mission?

3. Wait for explicit chat approval covering the mission and named addons. Silence, a feature request, a PR description or prior use elsewhere is insufficient. Continue independent work with official content. If declined, substitute approved content or omit the feature. Recheck after every dependency change and ask only for newly uncovered requirements. Hold incoming PRs with unresolved extras.
4. Record the approved scope in the PR without copying private chat. Compare **explicit membership** for permission separately from **full dependency coverage** for transfer size. A covered indirect dependency may add zero bytes. A different comparison pack cannot waive approval. Shared collection changes need separate review.

## Dependency isolation

1. Inspect the exact candidate diff, including every script module, shared configuration and startup path. Trace external symbols to base game or the declared GC Missions dependency chain. Check inheritance, modded classes, signatures, fields, casts, component lookups, constants and methods added by optional mods. For example, a direct reference to `GMS_FreeFallComponent` in a mission-only callback breaks compilation everywhere without its provider. Check for eager resource loads too.
2. Keep optional resources in the scenario and its runtime metadata. Prefer supported baseline APIs. Verify any dynamic lookup and calls with the provider present and absent. Avoid assumptions about addon order or manual defines. If direct types are unavoidable, redesign the interaction within the mission first. Do not routinely propose per-mission compatibility addons. Only consider one for a specific modpack or an exceptional mission under the [Mod scope](scope.md#mod-scope) approval process. Never expand the shared pack to hide a compile failure.
3. For final proof of script, manifest or shared startup changes, use Reforger MCP to verify the mounted GUIDs on a baseline with GC Missions and its declared dependency chain, excluding mission extras. Compile the candidate and load an unrelated baseline scenario. Inspect fresh script and resource diagnostics against the unchanged baseline. A metadata scan, clean Git merge or successful full-pack test alone cannot establish isolation.
4. Exercise affected integrations with declared extras during the mission's dedicated pass. Record the revision, loaded sets, control scenario, diagnostics and mission result in the review or submission. Recheck affected results after changes. For batch merges verify the combined candidate too. Hold any candidate with missing evidence, unresolved symbols or new baseline failures and continue independent reviews.

## Load the correct content

Apply [addon approval](#addon-approval) before loading extra content. Keep the full Workshop collection out of the server baseline.

1. Identify the intended player pack, actual server baseline and target game build. Record the exact Workshop GUID, provider version and dependency chain for each candidate. Check availability for the intended clients and dedicated server. Distinguish a published pack from a local Dev proposal. Compare by GUID, since titles can collide.
2. Follow `$reforger` to check Workbench identity. Use `workbench_project_context` with `scope=available` to find installed providers and `scope=loaded` to confirm the mounted ones. Page the results. Check project roots, source vs Workshop copies, conflicting release/Dev IDs, duplicate resource overrides and version drift. An installed or indexed resource may be inactive. Confirm that the terrain's addon is mounted before pressing Play. Play without it crashed Workbench.
3. Start from the appropriate GC authoring project. If additional providers are needed, ensure they're installed in configured addon directories. Use `workbench_open_project` with the absolute project path and `addons` containing the needed extra IDs/GUIDs. This is a startup operation. If Workbench is running, preserve the project, worlds, authored work, settings and other required addons through the normal Reforger restart workflow. Verify actual mounted sources and clean compilation before placement. Restore the original context afterward. Do not add optional content to shared `addon.gproj` files just to make it available.
4. Author and save real references. For example, after placing an addon aircraft, inspect the saved layer, inherited prefab and required resources. Run Create Mission Data or Refresh metadata only. Verify the scanner traces that placement to its provider and dependencies. A provider can already be covered indirectly. Loading an addon for exploration alone does not make it a mission requirement.
5. Check runtime-only selections, optional variants and scripted spawns. Declare missing dynamic requirements under `m_GC_Catalog.m_aRequiredAddonIds`, refresh and verify again. Remove unused declarations when replacing an asset. Do not hand-copy the loaded editor mod list into `m_aRuntimeAddonIds`. Follow [verification](verification.md) for header and runtime checks.

## Measure what players would add

Use the current player-facing collection GUID and version agreed for the session, including its transitive dependencies. A cached Workshop manifest represents its installed revision only. Confirm currency before presenting a definitive comparison. A local Dev pack may already include proposed mods. A separate pack installed by some users does not make its mods part of the main pack.

Compare two costs. The full mission set counts each scanned non-stock GUID once, including indirect and in-pack providers. Extra downloads cover only requirements outside the player's complete pack. Keep server-only baseline requirements separate and disclose overlap. Both estimates use installed Workshop versions. Actual transfers depend on cache and version.

Use `dependencyEvidence.references` and `requiredBy` to understand what a large package contributes. If you adopt an alternative, rescan the affected dependencies and verify its behavior during the relevant pass. Count only dependencies that actually disappear, since another loadout or scripted variant may still need them.

From the Workbench addons directory, pass the existing [scoped scanner report](verification.md#two-separate-saved-file-checks) to [preview_mods.py](../scripts/preview_mods.py). Recompute the preview when comparison inputs change. Rescan only for changed or uncertain scanner inputs, missing evidence or a rejected stale report. This example uses the locally installed GC Workshop collection. Replace it with the intended comparison pack as needed.

```powershell
$mission = 'Missions/Perfk/RaceDayRuha.conf'
$report = '<exact report.json path from the scoped check>'
$pack = "$HOME/Documents/My Games/ArmaReforger/addons/GlobalConflictsWorkshop_6B8E05204D634FA9/addon.gproj"
python -B "gc-lobby/external/skills/gc-missions/scripts/preview_mods.py" "gc-reforger-missions/$mission" --report $report --pack $pack
```

Use the same `--workshop` directory for both commands. The preview follows pack manifests and matches `ServerData.json` to the installed version's `meta` package size. Exit 1 flags invalid or stale inputs. Exit 2 flags incomplete pack coverage or unknown extra sizes. Check full-set unknowns separately. Resolve ambiguous IDs, source-only dependencies and version changes before making definitive claims.

Report all extras, the deduplicated additional total and any unknowns. Explain what players gain from unusually large requirements.

## Server checks and PR preview

- Use the same dedicated pass for the candidate header with the intended server baseline and mission dependencies only. Inspect the launch receipt, verified mounted GUIDs, missing resources, script errors, startup and performance versus a known working setup. Exercise the extra assets, including their delayed or conditional uses, on dedicated authority and remote clients. Check join, JIP, replication near the asset and end-of-mission behavior. For download or join risks test a client missing the extras in an isolated profile without deleting the user's cache.
- If a mod causes crashes, join failures, broken gameplay, repeated errors or unacceptable performance, isolate the provider, replace or remove it and repeat the scan and tests. A successful metadata scan says nothing about server stability. Disclose incomplete testing and never claim a safe launch without evidence.
- **Before submission** show the user the Markdown comparison plus tested versions, what each extra enables, download impact, actual server/client results and the distribution recommendation. Verify prior chat approval covers every unlisted addon. The preview cannot substitute for approval. Do not ask twice for unchanged approvals. Redact local paths and sensitive data. Include the same information under **Extra mission mods** in the [mission PR description](submission.md). Include verified Workshop links when available. If none are extra, say so and identify the baseline. If comparison is incomplete, state the gaps explicitly. Verify the posted body after submission or update.
- Recommend **main pack** for broadly reusable content, **separate Workshop pack** for themed or occasional sets, or **Seeder mission** for pre-session downloads. Name any existing pack that already covers the extras. Ensure the proposed collection includes the necessary dependencies for Workshop updates, or verify the Seeder actually requests them and a new client can obtain them. A mission PR does not itself publish a collection or schedule a Seeder. Do not change shared packs or deploy anything solely to create the preview.
