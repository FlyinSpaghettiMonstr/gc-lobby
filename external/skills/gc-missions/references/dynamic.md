# Dynamic missions

Keep the place, roles and central dilemma recognizable. Choose the smallest change that makes a different plan attractive. Players should get better at reading the situation on replay. Let them earn that advantage.

## Give players a reason to adapt

- **Briefing.** Offer a real trade. A ridge landing gives early observation but leaves a long carry back with the casualty. A valley landing shortens extraction but commits the aircraft before scouts can see the village. Explain the costs. Leave room for a third plan.
- **COOP.** Vary what veterans could otherwise memorize. In a smuggling mission, crew different posts along each route within a fixed budget. Let scouts spot a barrier before the last turn. Drivers can wait, split the convoy or risk the long road. If every road gets the same fight, remove a post.
- **TVT.** Let the opponent supply uncertainty first. A garrison can hold the relay or quietly move toward the boats. Pursuers can watch the shore or rush the transmitter. Give both sides time to read movement and respond. A random extraction change after commitment would erase that contest.
- **COTVT.** Leave the important choice with human leaders. A patrol can report a sighting. Let the defending commander decide whether to commit the reserve. Avoid revealing every intruder automatically.

For inspiration, compare GC's older Barn Busters (cache sites) and Grouse Hunt (pilot rescue with variable intel placement) with Black Lantern (six possible HVT buildings), Wrong Side of the Border (manned posts) and Chalk Line (chosen LZ). On Station can vary entire calls because answering calls as a Kiowa crew is the premise. Borrow only what fits.

## Briefing parameters

Give each choice a useful default if nobody touches it. Use a short selection with plain consequences. Keep ordinary tactical orders on the map or radio. Add a control when the game must do something different.

- **Commander.** Use a faction-owned `GC_LobbySelectionParameterDefinition` before the lock. Hide sensitive choices from opponents. Match its stable option key with `GC_ParameterCondition`. Check that the actual insertion, private markers and orders agree.
- **Admin.** Use a pre-match admin-only setting for shared conditions or rules. Give it a globally unique key, no faction and effect NONE. Read it on the server with `GC_ReadAdminParameter` via a [mission script](logic.md) when needed. The faction condition cannot read admin settings. Tell affected players the selected rules before planning.

Resolve the final choice once, including unchanged defaults. Avoid spawning assets on each edit. Keep private rolls out of public messages and markers. Brief the possible range if the outcome is still unknown.

## Time and weather

Default to random daylight and varied compatible weather. Work back from the latest extraction using the map, date, acceleration and setup. Preserve a defining dawn, night or storm by varying within it or fixing only what matters. Offer admin **Night** when both sides can navigate, identify targets, fly and complete tasks with their actual equipment. Check illumination, sensors and [optics asymmetry](balance.md). Into the Dust couples evening with equipment changes.

- For daylight use a bounded, non-wrapping `m_bRandomStartingDaytimeRange` on `SCR_TimeAndWeatherHandlerComponent`. Hours and minutes roll separately. Unrestricted `m_bRandomStartingDaytime` includes night. Use `m_bRandomStartingWeather` only if every map preset works. Check header overrides and subsequent weather progression.
- Where combinations matter, select one authored time/weather pair from the allowed set for the chosen mode. A one-shot `GC_RandomEventGroup` whose child events each run a `GC_WeatherAction` can apply these pairs. Check preset names against the world. Avoid competing start rolls or a surprise change after planning. Keep a playable fallback.

## Scripted events

- **Search.** Pick one eligible site once with `m_iPickCount 1`. Give each child a flag and a discoverable clue. Require its flag AND its local search condition. Converge on one recovery flag and [ending](logic.md). Allow time for a wrong lead. Keep mandatory picks immediate and certain. Handle no eligible site or a failed spawn.
- **Reaction.** On a witnessed breach, latch an alarm and divert an existing patrol with `GC_AssignWaypointsAction`. Let players hear the response and bypass or intercept it. Use a reported position. An event delay (`m_fDelay`) rechecks conditions, so latch persistent consequences before the player leaves. Keep a [fixed sentry](content.md#static-ai-sentries) at its post.

## Review the extremes

Trace the fastest rush, worst legal combination and a failed trigger. Check both attendance limits, alternate routes, information leaks, idle roles, peak concurrent AI and reachable endings. Pair dependent choices or remove bad combinations. Follow the [event-driven rule](../SKILL.md#mission-checks). Reuse the [normal test pass](../SKILL.md#when-to-test) for one natural run and isolate only unresolved risks. Record gaps. After play, ask which clue changed a decision and what veterans would repeat blindly.
