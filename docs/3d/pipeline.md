# The pipeline: three agents and a tool

```text
 look ──▶ map-separator ──▶ things.json ──▶ map-modeller ──▶ shape.json ──▶ build ──▶ map-3d-judge ──▶ verdict.json
          what is loose,      (plate)        structure,        checks,       from the picture alone      pass, or a list
          what is painted                    walls, levels     pictures                                  for one more round
```

## Why these three

| Agent (`.agents/agents/`) | Job | Why on its own |
|---|---|---|
| `map-separator` | things, characters painted as background, the plate behind them | works on layers and tiles; can be checked without any 3D |
| `map-modeller` | structure and heights | needs the clean plate: a crate in front of a wall hides where the wall ends |
| `map-3d-judge` | scores a room, names each fault with its place | whoever built a model sees what they meant, not what is there. It gets no reasons, only pictures |

What a machine can do is no agent's work: finding repeated drawings, cutting out dots, filling, heights, the checks.

## The tool

```
node tools/renderer/rooms/rooms.mts look  <room ...> --from <everscript>   # pictures with rulers, list of BG1 pieces, things known from other rooms
node tools/renderer/rooms/rooms.mts build <room ...> --from <everscript>   # model, machine faults, review pictures
node tools/renderer/rooms/rooms.mts status                                 # every room's state
node tools/renderer/rooms/rooms.mts archive <topic> [room ...]             # keep the review pictures, dated and numbered
```

`<everscript>` is an everscript-vscode checkout with a build. Several rooms run at once, at most four. A room takes 1 to 10 seconds.
Everything lands in `out/renderer/rooms/<room>/`, which git ignores: pictures hold the game's art, and whether the descriptions
(traced from its maps) may be published is the owner's decision ([progress.md](progress.md)).

| File | From | Holds |
|---|---|---|
| `look-<part>.png` | look | picture, collision with levels and piece names, BG2 alone, BG1 alone. Parts are at most 40 x 30 cells |
| `things.json`, `shape.json` | agents | the description ([shape-language.md](shape-language.md)) |
| `check.json`, `library.json` | build | machine faults; the things with their tiles, offered to later rooms |
| `model-<part>.png` | build | picture, plate, things alone; heights with numbers, the model from both sides |
| `player.png` | build | the fullest screen through the player's camera, from the west and the east |
| `verdict.json` | judge | scores, faults, pass |

## When a room is done

The judge gives 0 to 5 for each; a room passes with **no score below 3 and an average of 4 or more**.

| Score | Question |
|---|---|
| `structure` | Do floors, walls and openings stand where the picture shows them? |
| `heights` | Do levels fit the drawn faces and stairs, without steps where one walks? |
| `things` | Is everything loose cut out, whole, on its feet, in a fitting form? |
| `plate` | Is the room without its things free of holes, stains and leftovers? |
| `sprites` | Do painted characters stand as cards? 5 when there are none |

A room that fails goes back once with the judge's list, twice at most. After that its faults stay in the verdict and the room is listed as open.

## Running it for many rooms

- One agent per step and batch: 3 to 5 small rooms, or one large one (more than 8 parts). A fresh agent for judging, always.
- Rooms that share drawings in order, so later ones start with known things: `look` prints them ready to paste.
- To go on after a break: `status`, then the first missing file of each room. Nothing else holds state.
- After each batch: `archive`, a contact sheet for the owner, the numbers into [progress.md](progress.md).
