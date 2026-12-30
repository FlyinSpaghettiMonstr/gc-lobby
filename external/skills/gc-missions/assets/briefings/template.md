# GC briefing template

Write one short public Summary, then six tabs **from each side's point of view**. The example below is fictional. Replace every name, asset, time, rule, marker and frequency with verified mission facts. Use the [Lobby authoring guide](../../references/lobby.md#standard-gc-briefings) for fields and visibility.

## Start with the problem

Before drafting, name what changed, who noticed and why someone must act now. Find one detail in the actual world that makes the story believable. A missed ferry, an empty fuel bowser or a silent relay can do more than a page of campaign history.

For each side, sort the facts privately. Do this for **the map and the words together**.

| What can they know? | How to present it |
| --- | --- |
| Orders, own start, issued assets, known landmarks | Be precise. Give players the information needed to act. |
| A report that might be stale | Say who saw what, where in general and how recently. Keep estimates uncertain. |
| A serious threat they could reasonably anticipate | Warn about the capability and its implications. Preserve uncertainty about position, timing and intent. |
| Hidden deployment, ambush, trigger, reinforcement route, actual random pick | Leave it out of text, titles, links and markers. Reveal only what play establishes, to the side that learned it. |

Never manufacture a sighting to justify telling players a secret. If a devastating surprise leaves no reasonable way to respond, flag it to the designer. Consider an observable clue or a change to the scenario.

## Copy this outline

Use the left column as the tab title once. Write the body in short blocks with a blank line between ideas. Lead with what matters. Aim for one or two sentences per block. Use short labels for distinct subjects and a list for assets, nets or rules. Omit empty sections and unused tabs. Never pad with “None” or repeat the title. If a block combines a report, an order and a rule, split it across their tabs.

| Tab | Body prompts |
| --- | --- |
| Summary · before slotting | What is at stake? What kind of operation will players join? One or two sentences safe for everyone. |
| 1 · Situation | **Now** — What just changed? **Ground** — What terrain, light or weather changes the decision? |
| 2 · Enemy Forces | **Reported** — What was observed? **Threat** — What can hurt us? **Unknown** — What still needs reconnaissance? |
| 3 · Friendly Forces | **Start** — Where does our force assemble? **Strength** — Who is available? **Support** — What transport, medical or supply limits affect the plan? |
| 4 · Mission | **Order** — Who must do what, where, by when and why? **Intent** — What end state matters? Include mandatory coordination. Leave routes and tactics to the commander. |
| 5 · Comsig | **Command** — Verified leader or succession when relevant. Never infer command from slot order. **Nets** — Callsign, purpose and actual frequency with units, one net per line. |
| 6 · Mission Notes | **Setup** — Duration and when the clock starts. **Result** — What wins, loses or draws? Mention only rules players need, including special interactions. Protect hidden event logic. |

## Worked example · The Last Crossing

### Summary

The river has taken the road bridge. At first light two forces converge on the last working ferry in the valley.

### Situation

**0510 · East bank**

Last night the ferryman left his boat tied to the west bank. At dawn he found the mooring rope cut. From the brickworks we can still see the cable moving.

**Ground**

The river is in flood. The cut through the reeds is the only place on this bank where trucks can reach the water.

### Enemy Forces

**Last report**

At 0440 the ferryman reported infantry unloading from two trucks on the west bank. Mist closed in before he could count the men.

**Threat**

One truck carried a heavy machine gun. Our vehicles have no armour.

**Unconfirmed**

We have no report of how many troops crossed during the night.

### Friendly Forces

River Platoon assembles at the **brickworks**.

- Two rifle sections and a platoon medic.
- One unarmoured truck per section.
- The medic carries our only reserve medical supplies.

### Mission

River Platoon will seize the **east landing** and hold it for five uninterrupted minutes before the 40-minute deadline.

**Intent**

Secure a crossing for the engineers. They can replace the ferry once they have access to the water.

### Comsig

River 6 commands. River 1 takes over if contact is lost.

- River 6 · Platoon net · 41.0 MHz
- River 1 · First section · 43.0 MHz
- River 2 · Second section · 45.0 MHz

### Mission Notes

- **Setup** — Three minutes. The 40-minute clock starts on release.
- **Capture** — Keep at least one soldier on the landing with no opposing troops present. A contested or empty landing resets the five minutes.
- **Result** — Complete the hold before time expires to win. Otherwise the defenders win.

## Same crossing, different knowledge

Draft the opposing brief independently. These are examples of how three entries change for the defenders.

- **Situation** — “Our last engineer crew brought the ferry across at dawn. The crew are running the cable to clear a snag before the next trip.”
- **Enemy Forces** — “A patrol heard diesel engines inland before first light. We have no visual contact. The flooded road has cut our telephone line to the village.”
- **Mission** — “Deny the east landing to the opposing force for 40 minutes. Break any attempt to hold it for five continuous minutes.”

The defenders know why the ferry moved. They have no reason to know River Platoon's assembly point, strength or approach. The attackers can see the cable but do not know who is working it. Keep this distinction on the map too.

## Map and links for this example

| Named marker | Who sees it | Why it earns a place |
| --- | --- | --- |
| `River_Start` · Brickworks | River only | Own assembly point |
| `Ferry_Start` · Boathouse | Defenders only | Own assembly point |
| `East_Landing` · East landing | Both assigned sides | Both know the same fixed objective |

Each side sees two marks. Unassigned viewers see none of these. This is an example, not a quota. A known objective can have a precise point. For a search, show the reported area and keep the actual target hidden. If the spawn moves, show the confirmed friendly start or assembly area.

Replace the first sentence of **Friendly Forces** and **Mission** with these respective Lobby content fragments. The location itself is the link. Keep the rest of each page in separate rich-text blocks.

```html
<p>River Platoon assembles at the <marker name="River_Start">brickworks</marker>.</p>
```

```html
<p>River Platoon will seize the <marker name="East_Landing">east landing</marker> and hold it for five uninterrupted minutes before the 40-minute deadline.</p>
```

Leave incidental landmarks, later mentions and intelligence estimates as plain text. No marker directory, suggested routes, enemy spawn pins or icons for every asset. The labels and bullets above illustrate the reading order. Use Lobby rich text in the editor, never literal Markdown.

## Read it as a player

1. Can I find my start, objective, deadline and most dangerous credible threat in one skim?
2. Can I make two different plans? What do I still need to find out?
3. Does every visible mark answer a question this side reasonably has? Remove any that add clutter or solve the search.
4. Switch sides and check the unassigned view. Test links, map clutter, audience changes and wrapping on the actual clients. Check hidden information stays hidden until earned.
