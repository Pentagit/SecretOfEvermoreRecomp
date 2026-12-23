# What the running game knows of the descriptions

The room descriptions ([shape-language.md](shape-language.md)) reach the mod as one table, `src/soe_maps3d_tiles.inc`: **per 16x16
graphic, what it is, how it stands and how high.** So a fire pit is a low ring wherever the game draws it, a bush is no tree, and a guard is
a person, without the mod knowing any room.

Why by graphic and not by room: rooms share drawings. One described room helps every room that uses its tiles, and the table names no
place and holds no picture: a graphic is only a hash of its dots (`M3dGraphicHash`), looked up among the tiles the running game has in video memory.

## An entry

| Field | Meaning |
|---|---|
| hash | FNV-1a over the graphic's dots, without palette and flips |
| what it is | the class: ground, canopy, fixture, decoration, creature |
| how it stands | `kStays` it is ground, the general rule gives its height; `kStands` upright; `kLies` flat on the floor; `kHangs` over our heads; `kWater` a surface |
| foot | rows from the tile's top to where the whole thing meets the ground |
| height | how high the whole thing is. A row stands at `foot - row`, at most this high |
| shines | a light that is painted once and never changes: embers, a hearth |

## What follows from it in the game (`Known` in `src/soe_maps3d_world.c`)

- A described tile beats the guess, for class and for height.
- The floor goes on under a thing, although the thing blocks the way. Without that a pit in front of a hut melted into the hut's wall,
  and all of it stood 40 px high.
- The ground is never higher than the thing that stands on it, or it would hide it.
- In a described room a thing stands on its own foot, not on the usual one of its tile. A crown is one piece, BG2's leaves included.
- **In a described room depth decides who hides whom**, not the game's layers: things stand elsewhere in the picture there. Flat (`2d`) keeps
  the game's rule.
- **Two sheets, torn where they must be.** The upper sheet is not stretched over a jump of more than 24 px; it hung between a wall's top
  and the floor like cloth.
- What goes on under a described roof (a trunk, a wall) never comes through it, however high it is said to be.
- **Painted shadows** (`shade`) give way to the real ones while light is on. 762 cells are swapped; 95 more have no clean twin in their room and stay.
- A see-through layer (palace floor, the arena's shade) is mixed as the game mixes it: added, halved or taken away.
- What is described as an animal is no fire, however red it is and however it moves (the market's hens glowed).
- A fire's light starts above its own rim and passes over it.

## Making it

`node tools/renderer/rooms/tiles.mts --from <everscript>` reads every `out/renderer/rooms/<room>/things.json` on this machine and writes the
table; then build. A graphic used for different things in different places (less than 65 % agreement by dots) is left out: there the
general rule decides. Where a room's shapes say what stands there (`"rest": "form"` in its `things.json`: the bushes of the
street `0x31`), a tile no thing covers says nothing about ground; else those bushes would unmake the forest's trees. **The table is made from the descriptions of one machine: run it where all of them are**, or entries get lost.

A drawing of one colour is water in one room and the void in another. If any description calls it water, the table says `kWaterBeside`:
the game takes it for water where it touches known water, and knows nothing about it elsewhere.

2026-12-23: 2814 graphics from 36 rooms, 195 left out.
