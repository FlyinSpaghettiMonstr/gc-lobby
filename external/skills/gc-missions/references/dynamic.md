# Dynamic missions

Keep the place, roles and central dilemma recognizable. Choose the smallest change that makes a different plan attractive. Players should get better at reading the situation on replay. Let them earn that advantage.

## Give players a reason to adapt

- **Briefing.** Offer a real trade. A ridge landing gives early observation but leaves a long carry back with the casualty. A valley landing shortens extraction but commits the aircraft before scouts can see the village. Explain the costs. Leave room for a third plan.
- **COOP.** Vary what veterans could otherwise memorize. In a smuggling mission, crew different posts along each route within a fixed budget. Let scouts spot a barrier before the last turn. Drivers can wait, split the convoy or risk the long road. If every road gets the same fight, remove a post.
- **TVT.** Let the opponent supply uncertainty first. Give both commanders a credible alternative to last round's opening. Allow time to read movement and respond. A random extraction change after commitment would erase that contest.
- **COTVT.** Leave the important choice with human leaders. A patrol can report a sighting. Let the defending commander decide whether to commit the reserve. Avoid revealing every intruder automatically.

## Scripted events

- **Search.** Pick one eligible site once with `m_iPickCount 1`. Give each child a flag and a discoverable clue. Require its flag AND its local search condition. Converge on one recovery flag and [ending](logic.md). Allow time for a wrong lead. Keep mandatory picks immediate and certain. Handle no eligible site or a failed spawn.
- **Reaction.** On a witnessed breach, latch an alarm and divert an existing patrol with `GC_AssignWaypointsAction`. Let players hear the response and bypass or intercept it. Use a reported position. An event delay (`m_fDelay`) rechecks conditions, so latch persistent consequences before the player leaves. Keep a [fixed sentry](content.md#static-ai-sentries) at its post.

## Review the extremes

Trace the fastest rush, worst legal combination and a failed trigger. Check both attendance limits, alternate routes, information leaks, idle roles, peak concurrent AI and reachable endings. Pair dependent choices or remove bad combinations. Follow the [event-driven rule](../SKILL.md#mission-checks). Reuse the [normal test pass](../SKILL.md#when-to-test) for one natural run and isolate only unresolved risks. Record gaps. After play, ask which clue changed a decision and what veterans would repeat blindly.
