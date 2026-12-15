# Broodkin Quests - the two wars (2026-12-15)

Red against black Solen, Terathans against Ophidians. Four envoys give sixteen quests, and every side has its own standing with
each player. Quest ids 200-207 and 210-217. Design page: the Broodkin designer, section "Wars, envoys and standing".

## Placing them

Nothing is spawned by itself. Staff place the four envoys in Shandalaar with `.createnpc`, and at least three Terathan nests in and
around Terathan Keep with `.create terathannest` (quest 213 needs three different ones).

| Template | Who | Side | Why them |
|---|---|---|---|
| `envoyredsolen` | the Envoy of the Red Queen | Red Hive | UO: an ambitious queen asks players to kill her rivals so she can become Matriarch |
| `envoyblacksolen` | the Envoy of the Black Queen | Black Hive | the same, for the other hive |
| `ophidiandelphi` | the Ophidian Delphi | Ophidians | official UO envoy of the Bane Chosen event, who hisses every S |
| `naturalist` | the Naturalist | Terathans | official UO scholar who admires the Terathans; they do not speak |

## Quests

### The Envoy of the Red Queen

| Id | Quest | Objective | Standing needed | Standing | Gold | Again after |
|---|---|---|---|---|---|---|
| 200 | Shadows in the Tunnels | 10 x Kill Black Solen Infiltrators | -300 | +60 | 1500 | 4 hours |
| 201 | Food for the Brood | Bring 40 Executioner's Caps | -300 | +40 | 750 | 4 hours |
| 202 | A Quiet Nursery | 15 x Smash eggs in the black hive | 300 | +80 | 3000 | 20 hours |
| 203 | One Queen Too Many | 1 x Kill the Black Solen Queen | 1000 | +100 | 20000 | once |

### The Envoy of the Black Queen

| Id | Quest | Objective | Standing needed | Standing | Gold | Again after |
|---|---|---|---|---|---|---|
| 204 | Rust in the Walls | 10 x Kill Red Solen Infiltrators | -300 | +60 | 1500 | 4 hours |
| 205 | Stone for the Hive | Bring 200 iron ore | -300 | +40 | 750 | 4 hours |
| 206 | Let the Dead Rest | 15 x Destroy Solen Husks | 300 | +80 | 3000 | 20 hours |
| 207 | One Queen Too Few | 1 x Kill the Red Solen Queen | 1000 | +100 | 20000 | once |

### The Ophidian Delphi

| Id | Quest | Objective | Standing needed | Standing | Gold | Again after |
|---|---|---|---|---|---|---|
| 210 | The Siege of the Keep | 15 x Kill Terathan Warriors | -300 | +60 | 1500 | 4 hours |
| 211 | A Secret Project | Bring the arms of a Terathan Avenger | -300 | +60 | 2000 | 4 hours |
| 212 | Break the Siege | 1 x Kill the Terathan Broodlord | 300 | +90 | 8000 | 20 hours |
| 215 | The Mother of the Keep | 1 x Kill the Terathan Matriarch | 1000 | +100 | 20000 | once |

### The Naturalist

| Id | Quest | Objective | Standing needed | Standing | Gold | Again after |
|---|---|---|---|---|---|---|
| 214 | An Unfair Fight | 10 x Kill Ophidian Warriors; 1 x Kill an Ophidian Knight-Errant | -300 | +60 | 2000 | 4 hours |
| 213 | Field Notes | 3 x Study Terathan nests undisturbed | -300 | +50 | 1000 | 4 hours |
| 216 | What the Void Took | 20 x Kill void-touched Terathans | 300 | +80 | 3000 | 20 hours |
| 217 | The Last Shape | 1 x Kill the Insect Lord | 1000 | +100 | 20000 | once |

A quest takes half of its standing from the rival side. Killing void-touched Terathans never costs standing with the Terathans.

## Standing

Minus 1000 to 1000 per side, CProp `FeudStanding` on the player (`include/queststanding.inc`).

- Below -300: the envoy refuses to talk.
- 300: the third quest. Kills alone stop at 299 (1 a kill, 5 from tier 5, 50 from tier 8).
- 700: a friend. Everything on that side leaves the player alone, bosses included (`FeudFriend`, `scripts/ai/main/feud.inc`),
  until the player strikes one of them: then the whole side is hostile for two minutes. Never a friend of both rivals.
- 1000: the last quest and the title "Champion of ...", kept in CProp `FeudTitles` for the Skill Title Master.

Players see it with `.standing` or by saying "standing" to an envoy.

## Staff helpers

- `.questmap 200` lists these quests with a Go button to each envoy. One that isn't placed shows its `.createnpc` command, and quest
  213 also shows where a nest is, or how to create one.
- `.queststate 200` shows a player's progress on them and their four standings, and can reset a quest.
- `.questkill <template or event> [times]` counts kills or events for your own quests: `.questkill blacksolenavenger 10`,
  `.questkill egg_redsolen 15`, `.questkill terathannest 3`.
- `.setstanding <side> <number>` sets a player's standing: `.setstanding redsolen 700`.

## Where things are

| Part | File |
|---|---|
| Quest definitions | `config/quests.cfg` |
| Objectives by monster or event, kill credit | `include/questtemplatekill.inc` |
| Standing and titles | `include/queststanding.inc` |
| Envoy AI | `ai/broodkinenvoy.src` |
| Nests (quest 213), the Avenger's arms (quest 211) | `neststudy.src`, `config/itemdesc.cfg` |
| `.standing` | `textcmd/player/standing.src` |
| Who starts the kill credit | `pkg/opt/broodkin/brooddeath.src`, from `scripts/misc/death.src` |
| The monsters' abilities | `pkg/opt/broodkin`, `scripts/ai/combat/broodabilities.inc` |
