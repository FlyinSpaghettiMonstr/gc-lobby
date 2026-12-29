# After action report

An optional ending for missions decided by points. When the mission ends, every player sees a full-screen report for 15 seconds with the verdict and, for both sides, the objectives, points, personnel and losses. The debrief then opens. Its **After Action Report** entry shows the report again.

## When to use it

- **Add it only when the mission maker asks for it or accepts your offer.** Never add it while editing, porting, fixing or reviewing a mission for another reason. A mission without the component keeps its normal ending and debrief.
- Offer it once, in one sentence, when a new mission has two sides whose success comes in degrees, such as a raid with several targets. Co-op against AI works too, because the AI is a side.
- Skip the offer when one condition decides everything, when there are more than two sides or when an admin normally ends the mission. An admin ending shows no report.

## Check the Lobby version

The report needs a GC Lobby that has `scripts/Game/Results/GC_ScoredResultsComponent.c`. Check the checkout or addon that Workbench loads, and the published Lobby that the server uses. If the file is missing, update Lobby. If it is not published yet, tell the mission maker that the mission has to wait for that release. Do not copy the scripts into Missions.

## Ask first

The report cannot work out what the mission is about. Reuse what the design already states and ask for the rest in one message. Offer a filled-in proposal that the mission maker can correct. Do not invent objectives or points without showing them.

1. **Sides.** Which two factions? The first is the left column.
2. **Objectives.** What does each side get points for? One to six per side.
3. **Points.** What is each one worth? Use the same total for both sides, normally 1000.
4. **Scoring.** Does half the work earn half the points (Percentage), or does only success count (Absolute)?
5. **Who counts.** Which AI groups belong to each side's numbers? Leave out reinforcements that keep arriving unless the mission maker wants them.
6. **Ending.** What ends the mission?
7. **Time.** Is there a time limit to show? Is anything worth extra points when it is done in time? If so, how many minutes, and do those points need another objective? Ask with the examples under [Time](#time): "extract in time" counts for getting back even if everything else failed, "capture the hill in time" is worth nothing without the hill.

## Set it up

1. Select the world's `GC_LobbyGameMode` and add `GC_ScoredResultsComponent`. Keep one per mission, in the mission world. Never add it to a shared prefab.
2. Add exactly two `GC_ScoredSide` entries to `m_aSides`. Set `m_sFaction` and `m_aObjectives` on each.
3. Give every group, vehicle, object and area you refer to a unique world name. Enter the names exactly.
4. Restrict the AI that counts with `m_aGroups`. Empty means every AI soldier of the faction. Players of the faction always count.
5. End the mission with `GC_EndMissionWithResultsAction`. `m_sReason` is one sentence about how it ended. Leave the winner out, because the points decide.

| Objective | Points for | Main settings |
| --- | --- | --- |
| `GC_EntityObjective` | Named vehicles or objects destroyed, or still there | `m_aEntities`, `m_bProtect` |
| `GC_PersonnelObjective` | Share of a side killed or survived | `m_iWho` (0 enemy, 1 own), `m_iCount` (0 killed, 1 survived) |
| `GC_CharacterObjective` | One man killed or kept alive | `m_sGroup`, `m_sPrefab` (empty: group leader), `m_bProtect` |
| `GC_AreaObjective` | More living men in the area than the other side when the mission ends | `m_sArea` |
| `GC_FlagObjective` | Mission flags set, or not set | `m_aFlags`, `m_bPrevent` |
| `GC_TimeObjective` | Being done in time, with other objectives or the whole task | `m_aObjectives` (titles), `m_aFlags`, `m_iMinutes` |

All of them have `m_sTitle` (under about 30 characters) and `m_iPoints`. All except the time objective use `m_iScoring` (0 Percentage, 1 Absolute with `m_iNeededPercent`). Use a flag objective for everything else, such as delivered cargo or an area held for ten minutes. Let normal events set the flag.

An objective usually appears on both sides with its own title: one side destroys the truck, the other keeps it. Set `m_sSuccessText` and `m_sFailureText` to match, such as Kept and Lost.

```text
GC_ScoredResultsComponent "{NEW-GUID}" {
 m_aSides {
  GC_ScoredSide "{NEW-GUID}" {
   m_sFaction "US"
   m_aObjectives {
    GC_EntityObjective "{NEW-GUID}" {
     m_sTitle "Destroy the trucks"
     m_iPoints 600
     m_aEntities {
      "Truck1"
      "Truck2"
     }
    }
    GC_PersonnelObjective "{NEW-GUID}" {
     m_sTitle "Stay alive"
     m_iPoints 400
     m_iWho 1
     m_iCount 1
    }
   }
  }
  GC_ScoredSide "{NEW-GUID}" {
   m_sFaction "USSR"
   m_aObjectives {
    GC_EntityObjective "{NEW-GUID}" {
     m_sTitle "Keep the trucks"
     m_iPoints 600
     m_aEntities {
      "Truck1"
      "Truck2"
     }
     m_bProtect 1
    }
    GC_PersonnelObjective "{NEW-GUID}" {
     m_sTitle "Destroy the raiders"
     m_iPoints 400
    }
   }
   m_aGroups {
    "BaseGarrison"
   }
  }
 }
}
```

Verdict leads, side names, the vehicle list and the display time have working defaults. See Lobby's `external/development/lobby2/authoring/AfterActionReport.md` for them.

## Time

The report always shows how long the mission took. Add the rest only if the mission maker wants it.

- **Show a limit.** `m_iTimeLimit` on the component is in minutes from Match start. The report then says "The mission took 52 of 90 minutes." It scores nothing and **does not end the mission**. To end it on time, add an event with a `GC_TimerCondition` of the same length in seconds and its own `GC_EndMissionWithResultsAction`.
- **Give points for being in time.** Add a `GC_TimeObjective` to the side with its own points and `m_iMinutes`. Zero uses `m_iTimeLimit`.

Tying the time to another objective is optional. Do not decide it yourself, ask the mission maker which one they want for each time objective:

| Example | `m_aObjectives` | `m_aFlags` | Time points |
| --- | --- | --- | --- |
| Extract in time | empty | `back_at_camp` | For being back in time, even if every other objective failed |
| Capture the hill in time | title of the hill objective | empty | Only if the hill was captured in time |
| Destroy and extract in time | title of what has to be destroyed | `back_at_camp` | Only if it is destroyed and they are back in time |

At least one of the two lists needs an entry. For a flag, declare it in `m_aMissionFlags`. In the event that detects the extraction, put a `GC_FlagAction` for it before the `GC_EndMissionWithResultsAction`. Never set it on the paths for time running out or casualties.

The report shows "52 min (limit 60)" in green when it was in time and in red when it was too late, or "Not done".

- Everything in `m_aObjectives` and `m_aFlags` has to be done. The last one stops the clock, not the end of the mission.
- A Percentage objective is completed at its `m_iNeededPercent`, 100 by default. Ask whether 100 is realistic before tying a time to a garrison.
- Objectives for keeping something (`m_bProtect`, `m_bPrevent`, Survived) are only settled at the end and are rejected.

```text
GC_TimeObjective "{NEW-GUID}" {
 m_sTitle "Extract in time"
 m_iPoints 100
 m_aFlags {
  "back_at_camp"
 }
 m_iMinutes 60
}
```

## End the mission with it

Use the action on **every** path that should show the report: success, defeat and time limit. Its countdown is the display time, so do not add another ending delay. A path that still uses `GC_EndMissionAction` ends normally without a report. Mission scripts on the server can call `GC_ScoredResultsComponent.GetInstance().EndMission(manager, reason)`. Check for null first.

## Test it

1. Start Play and read the log for `GC | Results |`. An error at Match start names a missing or wrong setting, and the mission then has no report. A total other than 1000 is only a warning.
2. Reach at least one ending with a mixed result. Compare every row and both totals with what really happened. Names that nothing in the world has are reported now, not at the start.
3. Check that the report stays for the set time and the debrief entry opens it again.
4. With a time objective, finish once in time and once too late, and once not at all. Shorten the time for the test and restore it.
5. Repeat on the [Dedicated Server Tool pass](verification.md#dedicated-server-tool-pass) with the player in a slot. A spectator is not counted.

## Common mistakes

- **No report at the end.** The path uses the normal ending, an admin ended it, or the log rejected the settings.
- **0 points for a target that was destroyed.** The world name is misspelled. The log names it.
- **The garrison never reaches 100% killed.** Reinforcements count too. List the starting groups in `m_aGroups`. `m_sOthersName` shows the rest without points.
- **Both sides get points for the same event.** The defending side lacks `m_bProtect`, `m_bPrevent` or the Survived setting.
- **A side has 0 personnel.** Nobody took a slot there and no AI counts. It gets nothing for staying alive, and its enemy gets nothing for killing it.
- **"Not done" although most of it was done.** The tied objective needs 100 percent. Lower its `m_iNeededPercent`.
- **The log rejects the time objective.** A title in `m_aObjectives` differs from the objective's `m_sTitle`, or that objective is for keeping something.
- **"Not done" although the side extracted.** The flag is not set, or it is set by an action after the ending instead of before it.
- **The reason names a winner.** The points can say otherwise.
