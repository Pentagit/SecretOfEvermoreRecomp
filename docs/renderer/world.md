# Any room in 3D

How the mod [3D maps](../mods/maps3d.md) gives a shape to a room nobody made a profile for (`src/soe_maps3d_world.c`). The two
hand-made huts keep their own models ([README.md](README.md)). Light: [light.md](light.md).

## The rule

The game stores no heights. It stores what one can walk on, and that is enough for a believable guess:

| What the room says | Shape |
|---|---|
| One can stand here (collision, to the pixel) | ground, height 0 |
| Blocked, drawn on BG2 | rises 1 px per px away from the nearest walkable place, up to 40 px |
| BG1 over blocked ground | stands on the southern foot of that ground, up to 72 px; a taller roof stays at 72 |
| BG1 with priority over walkable ground | hangs 44 px up: a canopy, an arch, a bridge's near rail |
| A connected patch of 6 or more cells whose tiles keep changing, or that glows like lava | a flat liquid, even though one cannot walk there |
| BG1 scrolls at another speed than BG2 (the jungle `0x38`: 1.25 times) | one flat sheet at canopy height, moved by the difference |

Both layers are sheets of the picture, lifted. A lifted pixel moves along the line of sight, so through the game's own
projection every room must give the game's picture back, whatever the heights are. That is the test: `SOE_MAPS3D_DEPTH=flat`.

Ground under BG1 was often never painted. Where a lifted roof slides off such ground, a dark copy of the roof fills the hole.

A room stays the game's flat picture when less than 2 % of it is walkable, when BG1 or BG2 is off, and in Mode 7.

## Known faults

- Heights are a guess: a pit rises like a wall, a table is a block, stairs are a ramp.
- Past the room's edge there is nothing: near the border a black wedge shows at the side.
- Slopes are made of 4 px squares and look faceted where light grazes them.
- `0x52` (the volcano's top) stayed 2D in the one try; not looked into.
- Seen in 18 of the 127 rooms, by eye, on still pictures. Nobody has played through with it.

To look at rooms: `node tools/renderer/shots.mts --rom <rom>` starts the game from checkpoints of a movie and writes the
game's picture beside the mod's to `out/renderer/shots/`.
