# GC briefing template

Write for a squad leader with one minute before orders. Give unassigned players a spoiler-free Summary. Brief each side independently. Both examples are fictional. Use verified mission facts and [Lobby fields](../../references/lobby.md#standard-gc-briefings).

## Start with the problem

Use the unit's voice and terminology for the period. For regular forces, give higher command's purpose and the local task it creates. For irregulars, explain the immediate stakes in their own terms. Preserve the author's voice. Let the circumstances carry the story. Skip invented witnesses, dramatic hooks and campaign history that changes no decision.

For each side, sort the facts privately. Do this for **the map and the words together**.

| What can they know? | How to present it |
| --- | --- |
| Orders, own start, issued assets, known landmarks | Be precise. Give players the information needed to act. |
| Enemy strength and disposition | Give a defensible estimate, key equipment and last known area when available. Distinguish observations from estimates. Name the uncertainty that matters. |
| A serious threat they could reasonably anticipate | Warn about the capability and its implications. Preserve uncertainty about position, timing and intent. |
| Hidden deployment, ambush, trigger, reinforcement route, actual random pick | Leave it out of text, titles, links and markers. Reveal only what play establishes, to the side that learned it. |

If a devastating surprise leaves no reasonable response, flag it to the designer. Never invent intelligence to disclose it.

## Copy this outline

Choose the fewest useful tabs. The six topics below are prompts. Merge short force reports under **Forces** or into **Situation**. Keep **Mission** easy to find. Give each fact one home. Drop empty headings and repeated orders.

Lead with the decision. Use one or two sentences per idea, with space between blocks. List equipment, nets and rules when easier to scan. Use labels only when they help. Choose one example. Bold places represent proposed map links.

| Tab | Body prompts |
| --- | --- |
| Summary · before slotting | What is at stake? What kind of operation will players join? One or two sentences safe for everyone. |
| 1 · Situation | **Context** — What is the larger effort and why are we needed now? **Ground** — What terrain, light or weather changes the decision? |
| 2 · Enemy Forces | **Reported** — What was observed? **Threat** — What can hurt us? **Unknown** — What still needs reconnaissance? |
| 3 · Friendly Forces | **Start** — Where does our force assemble? **Strength** — Who is available? **Support** — What transport, medical or supply limits affect the plan? |
| 4 · Mission | **Order** — Who must do what, where, by when and why? **Intent** — What end state matters? Include mandatory coordination. Leave routes and tactics to the commander. |
| 5 · Comsig | **Command** — Verified leader or succession when relevant. Never infer command from slot order. **Nets** — Callsign, purpose and actual frequency with units, one net per line. |
| 6 · Mission Notes | **Setup** — Duration and when the clock starts. **Result** — What wins, loses or draws? Mention only rules players need, including special interactions. Protect hidden event logic. |

## Second Shift · Compact orders

### Summary

Two forces contest the last rail junction connecting the valley to the coast.

### Situation

**14 June 1985 · 0540**

2nd Battalion withdrew across the river overnight. Its wounded are aboard a hospital train at North Junction.

Battalion needs the points under friendly control until the train clears the station.

### Forces

**Enemy**

- Estimated strength — one mechanized infantry platoon.
- Patrols last saw tracked carriers north of the river at dawn. No crossing has been confirmed.

**Friendly**

1st Platoon assembles at the **railway cottages** with two rifle sections and an anti-tank team. The team has two rounds left.

### Mission

Defend the **North Junction signal box** for 25 minutes to cover the evacuation.

### Mission Notes

- **Setup** — Three minutes before the defence clock starts.
- **Capture** — The enemy wins by holding the box uncontested for three consecutive minutes. An empty or contested box resets the count.
- **Timeout** — We win if the enemy has not completed the capture.

## The Last Crossing · Full orders

### Summary

The river has taken the road bridge. At first light two forces converge on the last working ferry in the valley.

### Situation

**0510 · East bank**

The ferry has left the west bank. From the brickworks we can see the cable moving through the mist.

**Ground**

The river is in flood. The cut through the reeds is the only place on this bank where trucks can reach the water.

### Enemy Forces

**Last report**

At 0440 the ferryman reported infantry unloading from two trucks on the west bank. Mist closed in before he could count the men.

**Threat**

One truck carried a heavy machine gun. We don't know how many troops crossed overnight.

### Friendly Forces

River Platoon assembles at the **brickworks**.

- Two rifle sections and a platoon medic.
- One unarmoured truck per section.
- The medic carries our only reserve medical supplies.

### Mission

River Platoon has 40 minutes to seize the **east landing** and hold it for five uninterrupted minutes.

**Intent**

Secure a crossing for the engineers. They can replace the ferry once they have access to the water.

### Comsig

River 6 commands. River 1 takes over if contact is lost.

- River 6 · Platoon net · 41.0 MHz
- River 1 · First section · 43.0 MHz
- River 2 · Second section · 45.0 MHz

### Mission Notes

- **Setup** — Three minutes. The mission clock starts on release.
- **Capture** — Keep at least one soldier on the landing with no opposing troops present. A contested or empty landing resets the five minutes.
- **Timeout** — The defenders win if our hold is incomplete.

## Same crossing, different knowledge

Draft the opposing brief independently. These are examples of how three entries change for the defenders.

- **Situation** — “Our last engineer crew brought the ferry across at dawn. The crew are running the cable to clear a snag before the next trip.”
- **Enemy Forces** — “A patrol heard diesel engines inland before first light. We have no visual contact. The village phone line is down.”
- **Mission** — “Deny the east landing to the opposing force for 40 minutes. Break any attempt to hold it for five continuous minutes.”

Only the defenders know why the cable is moving. Only River knows its assembly point. Preserve both facts on the map.

## Map and links for this example

| Named marker | Who sees it | Why it earns a place |
| --- | --- | --- |
| `River_Start` · Brickworks | River only | Own assembly point |
| `Ferry_Start` · Boathouse | Defenders only | Own assembly point |
| `East_Landing` · East landing | Both assigned sides | Both know the same fixed objective |

Each side sees two marks here. Unassigned viewers see none. For a search, mark the reported area. Keep the target hidden.

Link the place in the order itself. Use one interactive paragraph per page, shown here for **Friendly Forces** and **Mission**.

```html
<p>River Platoon assembles at the <marker name="River_Start">brickworks</marker>.</p>
```

```html
<p>River Platoon has 40 minutes to seize the <marker name="East_Landing">east landing</marker> and hold it for five uninterrupted minutes.</p>
```

Leave later mentions in plain text. Use Lobby rich text in the editor, never literal Markdown.

## Read it as a player

1. Can I find my start, objective, deadline and most dangerous credible threat in one skim?
2. Can I make two different plans? What do I still need to find out?
3. Does every visible mark answer a question this side reasonably has? Remove any that add clutter or solve the search.
4. Compare both sides and the unassigned view for leaks. During [live checks](../../references/lobby.md#marker-links-and-live-checks), verify links, clutter and wrapping.
