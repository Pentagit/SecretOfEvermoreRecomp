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
| `sure` | 0 to 1, only when below 0.7 |

| Form | Shape | For |
|---|---|---|
| `card` | upright and flat, on its foot | characters, plants, gates, signs, anything uncertain |
| `box` | front face, then a level top of `deep` rows | crates, tables, beds, altars |
| `round` | upright, curved to the sides | jars, barrels, trunks, statues, gourds |
| `flat` | lies on the ground | rugs, shadows, straw, lily pads |
| `water` | level surface, its bed `deep` (default 16) below it | rivers, moats, sea, lava. A waterfall is a `card` with `cut: "all"` |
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
| `wall` | `foot` (a line of points, left to right), `base`, `height`; `poly` or `at` cuts it to an outline | from `base` at the foot, one per row up to `height`. A curved foot makes a round tower |
| `ramp` | `a` and `b`, each `[x, y, height]` | from `a` to `b` in a straight line, level across it. Stairs, slopes, roofs, side walls drawn at an angle |
| `bank` | `height`, `base` | rises from the nearest walkable dot, one per dot, up to `height`: undergrowth, rocks around a clearing |
| `dome`, `cone` | `peak` `[x, y]`, `top`, `base` | highest at the peak, `base` at the outline: straw roofs, tents, hills |
| `void` | – | nothing there: the black around a room |

`things` in this file replace things of the same `id`, or add some: for a height the modeller knows better.

## Rules of thumb

- **Read a height off the art:** count the rows of the upright face. A ledge with a face of 40 rows lies 40 above the floor at its foot.
- **A wall of 40 between floors** has its foot at the lower one and ends where the upper floor begins, with the upper floor at `h` = lower + 40.
- **Straight stairs** climb about half a dot per row, or what the wall beside them says. The wall wins.
- **Floors that connect without stairs lie level.** A step where one can walk is reported as a fault.
- **A side wall** running up the picture is drawn 16 to 48 wide: a `ramp` from its foot line to its top edge.
- **An opening** (door, gate, arch) shows what lies behind: `floor` at the floor's height inside the wall, laid after the wall.
- **Water** usually lies below its rim: use the face of the rim.
