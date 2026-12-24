# How a room is written down

Two files per room, both in **picture pixels** (the rulers of the `look` pictures): x to the right, y down. Heights are pixels too; 16 is a
tile, the Boy is about 32 tall. Rectangles are `[x, y, width, height]`. Why heights are enough: [analysis.md](analysis.md) §1.

## things.json: what is what

```json
{ "room": "00",
  "things": [
    { "id": "crate-a", "what": "wooden crate", "class": "decoration", "at": [48, 64, 32, 33], "layers": "12", "form": "box", "deep": 12, "behind": [96, 64], "repeat": true },
    { "id": "keeper", "what": "innkeeper behind the counter", "class": "sprite", "at": [64, 104, 20, 22], "layers": "1", "form": "card", "foot": 132 },
    { "id": "edge", "what": "rim of the floor, on BG1 to round it", "class": "ground", "at": [0, 160, 352, 16], "layers": "1" }
  ],
  "fills": [ { "to": [48, 96, 32, 16], "from": [96, 96] } ],
  "notes": [] }
```

| Field | Meaning |
|---|---|
| `class` | `canopy`, `ground`, `fixture`, `decoration`, `sprite`: [classes.md](classes.md). An entry of class `ground` changes nothing, it only says that its BG1 dots were looked at; it needs no `form` |
| `at` or `poly` | where it is: a rectangle, or an outline `[[x,y],...]` when something else is in the rectangle. On BG1 be generous over plain floor: only its dots are taken. On BG2 draw tight: there everything inside counts, the floor too |
| `layers` | whose dots: `"1"` BG1, `"2"` BG2, `"12"` both. From BG2 only dots that differ from the plate are taken, so **first fill the floor behind it**. With that floor named, `"2"` and `"12"` also keep the dots another thing on BG1 covers |
| `cut: "all"` | take every BG2 dot inside, for a thing whose colours are the floor's |
| `not` | rectangles inside that belong to something else |
| `like` | a rectangle as sample: only cells whose graphic occurs in it are taken. With a large `at`, for water or leaves |
| `moving: true` | only cells whose graphics change: water, flames |
| `behind` | upper left corner of clean ground, put behind the thing and all its copies. A multiple of 16 away |
| `form` | see below |
| `foot` | the row where it touches the ground, exclusive (last row + 1). Default: its lowest dot. Set it when the feet are hidden |
| `base` | height of the ground under its foot. Default: the plate's height there, so leave it out for what stands on a floor. Needed for what stands on something: a jar on a 16 high table has 16 |
| `repeat` | `true`: everywhere the same tiles occur in this room. `[[dx,dy],...]`: at these offsets. A mirrored copy is another thing |
| `glow` | gives light: flame, lamp, display |
| `shade: true` | a painted shadow (class `ground`): where real light is on, the game draws the same floor without it, if the room has that floor tile clean somewhere, or the same graphic in the room's usual, brighter colours. BG2 only |
| `sure` | 0 to 1, only when below 0.7 |

| Form | Shape | For |
|---|---|---|
| `card` | upright and flat, on its foot | characters, plants, gates, signs, anything uncertain |
| `box` | front face, then a level top of `deep` rows | crates, tables, beds, altars |
| `round` | upright, curved to the sides | jars, barrels, trunks, statues, gourds |
| `flat` | lies on the ground | rugs, shadows, straw, lily pads |
| `water` | level surface, its bed `deep` (default 16) below it | rivers, moats, sea; lava with `glow`, which the game then lets lie and shine instead of rippling. A waterfall is a `card` with `cut: "all"` |
| `hang` | level, `up` (default 44) above the ground | tree cover, awnings, arches and beams one walks beneath |

`fills` copies pieces of the plate, in order, before anything is cut out: `to` a rectangle, `from` the upper left corner of the clean
source. Keep the distance a multiple of 16, or the pattern breaks. With `"by": [w, h]`
a clean patch of that size is repeated over `to`. Holes without a fill get the nearest similar floor.

## shape.json: what stays

```json
{ "room": "00",
  "shapes": [
    { "id": "floor", "kind": "floor", "at": [0, 0, 352, 576], "h": 0 },
    { "id": "back", "kind": "wall", "foot": [[48, 128], [304, 128]], "base": 0, "height": 96 },
    { "id": "left", "kind": "ramp", "at": [16, 0, 32, 576], "a": [48, 0, 0], "b": [16, 0, 96] } ],
  "things": [], "notes": [] }
```

**Later shapes overwrite earlier ones**, so go from large to small. What no shape covers keeps a first guess (floor levels from stairs).

| Kind | Fields | Heights |
|---|---|---|
| `floor`, `liquid` | `h` | level. Water that is a thing of form `water` needs its surface's height here |
| `wall` | `foot` (a line of points, left to right, as **rows of the picture**: with `base` 48 the foot is drawn 48 rows above its place on the ground), `base`, `height`; `poly` or `at` cuts it to an outline | from `base` at the foot, one per row up to `height`. A curved foot makes a round tower |
| `ramp` | `a` and `b`, each `[x, y, height]` | from `a` to `b` in a straight line, level across it. Stairs, slopes, roofs, side walls drawn at an angle |
| `bank` | `height`, `base` | rises from the nearest walkable dot, one per dot, up to `height`: undergrowth, rocks around a clearing |
| `dome`, `cone` | `peak` `[x, y]`, `top`, `base` | highest at the peak, `base` at the outline: straw roofs, tents, hills |
| `void` | – | nothing there: the black around a room |

More fields, for the game (the model pictures of the tools ignore them):

| Field | On | Meaning |
|---|---|---|
| `lift: true` | wall, floor or ramp painted on BG2 | it goes onto the upper sheet, and the floor goes on behind and under it. For every roof, house front, rim and southern wall someone can walk behind |
| `deep` | wall | the wall is the front of a block this deep: the game adds its sides from the front's own dots |
| `ridge` | wall with `deep` | the block's height in the middle of its depth, for a house under a roof |
| `lid: true` | wall with `deep` | the block has a level top |
| `thick` | floor, in a room with `planes` | a slab in the air this thick: its back ends there |
| `sides` | ramp with `at`, in a room with `planes` | the height of its two upright side faces, for stairs that stand free |
| `stand: true` | floor, ramp | somebody stands at this height: where a scene puts one and nobody can walk (the arena's gatehouses), and on every raised way of a room with `planes`, or the Boy walks far below it |

`layers` `"1"` or `"2"` limits a shape to what that layer draws. Said for one layer alone it also beats what a
tile's own entry says (a gate's repeated bars, a torch on a wall).

`panels` in this file are flat pieces cut out along their outline, each on one plane ([panels.md](../renderer/panels.md)). They keep straight edges where the net of 4 px
makes steps: buttresses, statues in several parts, a tree's crown before its trunk.

| Field | Meaning |
|---|---|
| `id`, `layers` | name; the layers whose dots it takes: `"1"`, `"2"` or `"12"` |
| `at` or `poly` | the outline in the drawing; `repeat` puts copies elsewhere |
| `foot`, `base` | upright: the row it stands on and the height there |
| `a`, `b` | instead: two points `[x, y, h]`, the plane leans from one to the other |
| `bow` | pixels it bends towards the viewer in the middle, like a cushion |
| `round` | instead: an upright column, its middle this much nearer; `foot` is that of its sides |

`"planes": true` beside `"room"` makes every raised (`lift`) wall, ramp and floor an exact flat piece with a back, for temples and mazes of blocks
([panels.md](../renderer/panels.md), *Rooms of exact pieces*).

`clean` in this file names ground nobody sees in the game and 3D does: `{ "to": [x,y,w,h], "from": [x,y] }` paints those cells of BG2 like others (the carpet of `0x0F` is painted too long under its pillars). With
`"behind": true` it is the ground behind lifted walls, all of it like the one cell `from`: black where a castle's wall has nothing behind it.

**A room over a dark depth** (bridges, stairs between pillars, cabins on legs) has its own recipe, with the order of the shapes: [panels.md](../renderer/panels.md), *Bridges and platforms over a dark depth*.
Large repeated rooms are written by a small program that puts out `shape.json`; 1024 raised pieces a room is the limit.

`things` in this file replace things of the same `id`, or add some: for a height the modeller knows better.

## Rules of thumb

- **Read a height off the art:** count the rows of the upright face. A ledge with a face of 40 rows lies 40 above the floor at its foot.
- **A wall of 40 between floors** has its foot at the lower one and ends where the upper floor begins, with the upper floor at `h` = lower + 40.
- **Straight stairs** climb about half a dot per row, or what the wall beside them says. The wall wins.
- **Floors that connect without stairs lie level.** A step where one can walk is reported as a fault.
- **A side wall** running up the picture is drawn 16 to 48 wide: a `ramp` from its foot line to its top edge.
- **A walled place is two outlines** (the owner's rule): the inner one is the floor, the outer one the walls' top edge; the sides lean from one to
  the other, the back wall stands on the inner outline and fills everything up to its top. Never cut a wall off lower than it is drawn.
- **A diagonal beam in a corner or along a side wall is a buttress**, a slab square to that wall: its small foot lies on the floor, the light beam is its
  sloping top, the dark triangle below it its face. Describe both as `panels`, not as `ramp` and `wall`: their slanted edges came out as steps.
- **A gate** stands flush in its wall: a `wall` on layers `"1"` with the wall's foot line, frame included. What one sees between the bars is the ground
  behind: a `floor` on layers `"2"` over the opening.
- **An opening** (door, gate, arch) shows what lies behind: `floor` at the floor's height inside the wall, laid after the wall.
- **Water** usually lies below its rim: a `liquid` at minus the rows of the rim's face, and a `wall` for the face (`base` the water, `height` its rows).
  In the game such water has no ripples from people on the rim and mirrors them deeper down.
- **A podium, a pillar's base, a gatehouse** is a block: a `wall` over its front rows with `deep` = the rows of its top and `lid`, and a `floor` on
  layers `"1"` over the top at that height. The statue is a thing with `foot` where it meets the top and `base` = the podium's height.
- **A house one can walk behind:** its front a `wall` with `lift`, `deep` and `ridge`, its roof a `ramp` with `lift`. Without it whoever stands behind the
  house was drawn on its roof.
- **The southern wall of a room** has `lift` too: the floor then ends behind it and not on top of it.
- **An opening in a side wall** needs its two cheeks: a narrow `ramp` or `wall` on each side, and the passage's `floor` between them, or the wall bulges into it.
- **A round pit or well** is a cylinder: a `wall` whose `foot` follows the lower half of the ellipse, a level ring as its top, and a second
  curved `wall` for the inside. Take both curves from one ellipse; points read off one by one give bulges.
- **A shore gets no description.** Only tiles that are wholly water are a thing of form `water`. The game finds the shore dot by dot, and the slope
  that BG1 shows under the surface, by itself ([water.md](../renderer/water.md)); a shore tile named `water` becomes a whole square of it.
- **A bridge** on BG1 over it: a `floor` on layers `"1"` at the height one walks on, laid after the water.
