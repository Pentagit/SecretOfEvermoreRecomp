# The pipeline: three agents and a tool

```text
 look ──▶ map-separator ──▶ things.json ──▶ build ──▶ map-3d-judge ──▶ verdict.json ──▶ map-modeller ──▶ shape.json ──▶ build, judge
          the five classes   one picture per class      pass, or one more round          heights of what is ground
```

## Why these three

| Agent (`.agents/agents/`) | Job | Why on its own |
|---|---|---|
| `map-separator` | [the five classes](classes.md), and the ground behind each thing | works on layers and tiles; can be judged without any 3D, and is worth having alone |
| `map-modeller` | structure and heights | needs the clean plate: a crate in front of a wall hides where the wall ends |
| `map-3d-judge` | scores a room, names each fault with its place | whoever built a model sees what they meant, not what is there. It gets no reasons, only pictures |

What a machine can do is no agent's work: finding repeated drawings, cutting out dots, filling, heights, the checks.

## The tool

```
node tools/renderer/rooms/rooms.mts look  <room ...> --from <everscript>   # pictures with rulers, list of BG1 pieces, things known from other rooms
node tools/renderer/rooms/rooms.mts build <room ...> --from <everscript>   # model, machine faults, review pictures
node tools/renderer/rooms/rooms.mts zoom  <room> <x,y,w,h> --from <everscript>  # one place, magnified: picture, things, ground, both layers
node tools/renderer/rooms/tiles.mts --from <everscript>                    # all descriptions into the game's table (tiles.md)
node tools/renderer/rooms/shapes.mts --from <everscript>                    # all shape.json, with the feet of the rooms' things, into the game's table of described rooms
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
| `layer-<class>.png` | build | the separation: the room's five classes as pictures, transparent elsewhere; a thing on BG2 includes what BG1 hides of it |
| `classes-<part>.png` | build | the same to look at: the picture, coloured by class, ground alone, the rest |
| `model-<part>.png` | build | (with a shape) picture, plate, things alone; heights with numbers, the model from both sides |
| `player.png` | build | the fullest screen through the player's camera, from the west and the east |
| `verdict.json` | judge | scores, faults, pass |

## When a room is done

The judge gives 0 to 5 for each. After the separation only the first three count, with a shape all five; it passes with **no score below 3 and an average of 4 or more**.

| Score | Question |
|---|---|
| `classes` | Is everything in the right class, every painted character found, nothing taken for canopy or ground because of its layer? |
| `things` | Is each thing cut out whole, both its halves, without ground or neighbours, on its feet? |
| `plate` | Is the ground alone free of holes, stains, shadows and leftovers? |
| `structure` | Do floors, walls and openings stand where the picture shows them? |
| `heights` | Do levels fit the drawn faces and stairs, without steps where one walks? |

A room that fails goes back once with the judge's list, twice at most. After that its faults stay in the verdict and the room is listed as open.

## Running it for many rooms

- One agent per step and batch: 3 to 5 small rooms, or one large one (more than 8 parts). A fresh agent for judging, always.
- Rooms that share drawings in order, so later ones start with known things: `look` prints them ready to paste.
- To go on after a break: `status`, then the first missing file of each room. Nothing else holds state.
- After each batch: `archive`, a contact sheet for the owner, the rows into [progress.md](progress.md).
- Step by step, with the tables and the look in the game: the skill `rooms-3d`.
