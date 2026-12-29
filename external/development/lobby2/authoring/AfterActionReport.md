# After action report

An optional ending for missions that are decided by points. When the mission ends, every player sees a full-screen report for 15 seconds: the verdict, what each side achieved, its points and its losses. Then the debrief opens. The entry **After Action Report** in the debrief's list shows the same report again.

A mission without the component has no screen and no entry.

## Before you start

The report cannot guess what the mission is about. **Decide these first, or ask the person who designs the mission:**

1. The two sides, by faction key.
2. For each side, 1 to 6 objectives and what each one is worth. Give both sides the same total, normally 1000.
3. For each objective, whether partial success gives partial points (Percentage) or only success counts (Absolute).
4. Which AI groups belong to each side's count. Reinforcements that keep arriving should usually stay out of it.
5. What ends the mission.

## Set it up

1. Select the `GC_LobbyGameMode` in the world and add **GC_ScoredResultsComponent** (category GC Lobby/Mission).
2. Add exactly two entries to **Sides**. The first is the left column. Set **Faction** and add its **Objectives**.
3. Name the entities the objectives use. AI groups, vehicles, objects and areas are found by their world name.
4. In the manager's **Mission Events**, use **End Mission With Results Action** wherever the mission should end. **Reason** is one sentence about how it ended. Do not name a winner: the points decide.
5. Play the mission once and read the log. Lines starting with `GC | Results |` name anything that is missing.

## Objectives

Every objective has a **Title** (keep it under about 30 characters), **Points** and **Scoring**. With Absolute, **Needed Percent** says how much has to be done.

| Type | Gives points for | Settings |
| --- | --- | --- |
| `GC_EntityObjective` | Named vehicles or objects that are destroyed, or still there | Entities, Protect |
| `GC_PersonnelObjective` | The share of a side's men killed or survived | Who (the enemy's or this side's own), Count (killed or survived) |
| `GC_CharacterObjective` | One man killed or kept alive | Group, Prefab (empty: the group's leader), Protect |
| `GC_AreaObjective` | Having more living men in an area when the mission ends | Area |
| `GC_FlagObjective` | Mission flags that are set, or not set | Flags, Prevent |

Use a flag objective for anything else. Mission events or a mission script set the flag. Examples are a planted bomb, delivered cargo, or an area held for ten minutes.

An objective usually appears on both sides: one side destroys the truck, the other protects it. Add it to each side with its own title.

## Who counts

- Players of the faction always count, dead or alive.
- With **Groups** empty, every AI soldier of the faction counts. With names, only the men of those groups do. **Others Name** adds a line for the rest, who give no points.
- A man stays with the group he was first seen in.
- A side nobody fought for gets no points for staying alive, and its enemy gets none for killing it.
- **Total personnel** is everyone counted. **Men OK** are alive and unhurt, **Wounded** are alive and hurt, **Killed** are dead. The last three add up to the first.
- **Vehicles** lists vehicles under Vehicles lost. It gives no points.

## Verdict

The side with more points wins. The lead decides how clearly.

| Lead | Verdict | Setting |
| --- | --- | --- |
| Up to 75 | Draw | Draw Lead |
| Below 250 | Minor victory | |
| From 250 | Tactical victory | Tactical Lead |
| From 450 | Major victory | Major Lead |
| From 700 | Total victory | Total Lead |

**Victory Name** is the word in the verdict, such as CANADIAN. **Show Seconds** changes the 15 seconds.

## Example: raid on a base

| Militia | Points | Garrison | Points |
| --- | --- | --- | --- |
| Destroy the garrison: Personnel, enemy, killed | 300 | Keep the garrison alive: Personnel, own, survived | 300 |
| Destroy the LAVs: Entity, 2 names, Percentage | 250 | Keep the LAVs: Entity, 2 names, Protect | 250 |
| Destroy the fuel truck: Entity | 150 | Keep the fuel truck: Entity, Protect | 150 |
| Kill the base commander: Character | 150 | Destroy the militia: Personnel, enemy, killed | 300 |
| Stay alive: Personnel, own, survived | 150 | | |

The garrison lists its own AI groups under Groups and sets Others Name to "Reinforcements, no points".

## When something is wrong

- Missing sides, factions or objectives, or a name that is not filled in: the log has an error that names the problem. The mission still ends, without the report.
- A total other than 1000: a warning. The report works.
- A name that nothing in the world has: an error when the results are counted. That name gives no points.
- An admin who ends the mission, or cancels the ending, gets the normal debrief without a report.

## For scripts

`GC_ScoredResultsComponent.GetInstance()` returns the component or null. On the server, `EndMission(manager, reason)` does the same as the action. A new objective type extends `GC_ScoredObjective` and overrides `Measure`.
