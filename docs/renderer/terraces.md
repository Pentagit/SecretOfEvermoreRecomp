# Terraces: floors on different heights without stairs

Some rooms show cliffs, ramps and plateaus, and the game has no stairs there that would say how high each floor lies ([world.md §2](world.md)). The general rule then
puts every floor on one height and lets rocks swell into hills. For such rooms a person writes down the few facts the picture tells the eye, and
`src/soe_maps3d_terrace.c` does the rest. So far: the village `0x25`, the jungle's edge `0x5B`, the canyon `0x59`, the river `0x07`, the temple on its hill `0x69`,
and by colour (below) the volcano `0x3B` and Magmar's cave `0x3F`.

## The lines

In `src/soe_maps3d_rough.inc`, in room pixels:

| Line | Says |
|---|---|
| `kRoughCliff` | the room has terraces, and its cliffs are this tall |
| `kRoughLevel` | the floor at this point lies this high |
| `kRoughRamp`, `kRoughRampEast`, `kRoughRampWest` | this rectangle climbs so many pixels to the north, east or west |
| `kRoughLow` with 0 | rubble that blocks the way and is no cliff |
| `kRoughFlat` with a height | here everything is ground, on both layers: a river's stony bank, a bridge drawn on it. `kRoughLow` lets BG1 stand up, and stones buckled |
| `kRoughPost` with a row | what BG1 draws here stands upright on that row, whatever lies behind: a post before leaves, a rope between two posts. What is wider than tall throws no shadow |
| `kRoughGrass` | how many kinds of cells are grass one can cut (any room, with or without terraces) |

## What follows from them

1. **Floors.** Each level spreads from its point over everything one can walk to, and through ramps, which are entered only at their ends.
2. **Rims.** Where BG1 hides whoever walks there, a higher floor's edge hangs over a lower one: the spreading stops, and the ground below belongs to the lower
   floor. The collision word tells: bit 12 (a character is drawn before BG1) is off, or bit 6 (open to who comes from another plane) is on.
3. **Cliffs.** The wall stands upright on the floor south of it, up to the height of the cliffs; its top goes on level. Sideways it is steep.
4. **Rocks on their own** are as tall as the cliffs. Their tops are often painted on both layers, so BG2's copy rises with BG1's.
5. **Plants** (found by their greens) are no rock: they stand on the lower floor or slope gently between two.
   The floor hidden behind a rock's rim does not hold the rock down: once it did, and pillars sagged in the middle and shaded themselves with a dark band.
6. **Unpainted sides.** The game never drew a plateau's side or back, and with depth one sees them. They get the paint of the room's largest rock front,
   mirrored (`FindFace`, `SetAside`, `FaceSides`, as in the volcano). Before, they showed the floor's paint, stretched and dark: slabs that read as holes.
   A room without such a front (`0x25`, all earth and leaves) keeps the darkened floor.
7. **What nobody reaches is rock.** Tops of rocks are often painted like walked ground. A patch that is not joined to real floor (`OnlyReached`), and weeds
   in the middle of a slope, take the height of the rock round them; counted as floors they were pits.
8. **A gap under a rim** without a line of its own lies one cliff above the next floor south of it. Is it really floor, it needs a `kRoughLevel`.
9. **Far from every floor** a rock is as high as the nearest rock whose height is known, and one cliff above a floor that goes on behind its rim.

## By colour: the volcano

In a volcano nearly everything blocks the way: lava, its hardened crust, pipes, walls. Walking says little there, but each material has a palette of its
own. A line whose last number `colours` is set (bit 0: palette 0) speaks only of cells painted with these palettes:

| Line | Says |
|---|---|
| `kRoughLow` with 0 | this is level ground: lava, crust, pipes |
| `kRoughRock` | this is the top of a rock, as high as the cliffs; ramps and `kRoughLevel` rectangles say where it is not |
| `kRoughTall` | walls of these colours may go up so far: the wall at the back |
| `kRoughThing` | this stands upright by itself, its foot in the row the number names: Magmar |
| `kRoughPipe` | pipes one walks on: round, their middle so high over the ground, which goes on below them |
| `kRoughFoot` | the part of a `Thing` in this rectangle has its foot in this row; what lies between two such parts bends from one to the other: Magmar's legs |
| `kRoughRampNorthWest`, `kRoughRampNorthEast` | a path that climbs from the rectangle's opposite corner to the north-western or north-eastern one |
| `kRoughPlane` | who is on this collision plane walks so high, whatever rock lies over them; on a ramp only where the tile is open to both planes |
| `kRoughShade` | what BG1 paints in this one colour is a shadow on the ground. It is left out while the light throws its own |
| `kRoughRock` with a number | what is raised is only so thick: gutters, not walls. The ground goes on below (`Below`) |
| `kRoughDip` | a pipe that crosses under another: it sinks by so much from both ends towards the middle, where the other one runs level |
| `kRoughLow` with more than 0, in a room without cliffs | a pit with upright edges, so deep: the lava pools of `0x3C`, full to 4 pixels below the rim |

| `kRoughPit` | a pit so deep whose northern wall is painted, in any room: BG2 has the wall and the floor in these colours, BG1 the rim over them. The wall stands on the rim's line, column by column (`WallDepth`); its western and eastern sides get the same paint (`PitWalls`). Whether a side is needed is asked where the ground lies above that piece of floor, one pit's depth further north in the drawing: asked in the same row, diagonal rims grew spikes |
| `kRoughCut` | a hole someone dug: an outline turned by 45 degrees between its northern and its southern corner, so deep, with walls of 90° (`M3dDug`). `0x2F` |
| `kRoughEdge` | a piece of the rim of a ravine, from west to east. South of it the wall falls one pixel per row into the dark, at most so deep; on our side of the dark the ground is level again (`M3dRavine`). `0x4F` |
| `kRoughGap` | the same where the depth is painted nearly black and no colour tells its end: rectangles from north to south, each going on from what lies north of it. The wall falls at most so deep; 0 is a ledge down there (`M3dGaps`). `0x24` `0x29` `0x2D` |

All other colours are wall: upright from the ground south of it, up to the rock above it. `M3dPaints` reads the colours, `M3dPaintSheets` makes the heights.
Such a room has edges of 90°: its sheets are cut where neighbours differ by more than 10 pixels, the rock gets dark sides (`Sides`), and the ground goes
on behind it (`Under`), or one would look past its edge into nothing. `node tools/renderer/rooms/facts.mts <room>` lists a room's palettes.

What is round is painted round, so the paint gives the form of pipes and things: dark is their edge, the brightest line their middle (`Round`).
Walls that run north and south show the front of the largest wall in the room, mirrored (`FindFace`, `FaceSides`): the game never shows them.

**Tunnels.** The game keeps a plane for everyone (+$18 of the entity, bits 4 and 5), and a tile open to both planes leaves it as it was: that is how a bridge
and the tunnel below share a place. In the swamp `0x65` the wooden walkways are plane 1 and the grass below plane 2, long ladders included. In `0x3B` plane 1 is the rock's top and plane 2 the crust, so the Boy is drawn under the rock or on it (`M3dWorldLevelOn`), and a
lamp he carries through a tunnel lights nothing above it (`M3dLight.roof`). The black mouths belong to the wall they are painted on, not to the floor (`M3dPaints`):
black tiles of BG1, or walkable ground between two walls where a character is drawn behind BG1. As floor they were black shafts between brown fronts.

A front painted too short for its rock is filled up with rock to the ground (`FaceSides`).

**A side follows the painted rim** (`Rim`, 2026-12-25). The artists drew a slope in steps of a few dots, and the net has a knot every four: each step's side stood behind the rim like the tooth of a
saw, brown against the lava. Now a side runs along the last dots that are painted rock (`solid`, 16 bits a node), row by row across the nodes and evened out over ten rows each way; where the rim ends it stays
where it is. In a room told by colour nothing of the rock is an animal, whatever other room's tile it shares (`Creatures`): the corner of a plateau had been cut out as an upright card, and lava shone through the slit.

## Bare rock

`src/soe_maps3d_stone.c`, for `0x59` and `0x67`: grey rock on both layers, where neither walking nor a wall's colour of its own tells the plateau from its front. The
line `kRoughStone` names the palettes of rock and of ground. Then the light decides:

1. **Tops and fronts.** What is as light as the rock one walks on is a top, clearly darker rock is a front. Single dark nodes are cracks, tiny islands loose stones.
2. **Fronts** stand on the ground south of them, one cliff tall, or as tall as the highest floor beside them. Without a top north of it a front is only a rim.
3. **Tops** get their level from `kRoughLevel` points; the part one walks on and the part one cannot reach are filled apart.
4. **Every side is upright** and shows rock. No floor flows from one level to the next but over a ramp (`Parted`).

A new room of this kind needs one line for the rock and a point for each level. Look at its [height map](../3d/heights/README.md) first.

## Grass one can cut

It blocks the way until it is cut, and so it became a hill. It is ground: only its leaves rise, up to 4 pixels. The cells are known by their place in the
room's list of cell kinds, where those of the grass come first. Rooms: `0x05` `0x07` `0x36` `0x38` `0x41` `0x5B` `0x69`.

## A new room

1. Look at the whole room (`tools/renderer/rooms/rooms.mts look`), decide which grounds are one floor and how tall the cliffs are in tiles.
2. Write the lines, build, and look with the grid on ([maps3d.md](../mods/maps3d.md)): a floor of the wrong height shows as a slope or a dark wall.
3. A floor that swallows its neighbour has a gap in its rim: put a ramp there, or name the neighbour's level.
4. A path that winds up a hill: add up the painted walls, 48 rows are one cliff. `0x69` has 0, 48, 96 and 144 for its path and 192 to 384 for the temple; where
   two steps meet in one wall it is painted twice as tall. Name every stretch of the path, not only the first.

## Taken for rock, and is none

- A rock's top is painted on both layers in the same palette. Earth under dark leaves is no such top (`M3dTerraceRims`).
- The game's painted shade (`Shade`) has an edge of the two colours before its own. The near edge belongs to the metal, its wall begins there;
  the far edge is shade (`M3dPaints`).
- Ground that goes on behind something raised (`Under`) ends where the ground is painted again, or one row is stretched over it as ribs.

## Known faults

- `0x59`: thin slivers at slanting edges; a wedge at the eastern rim, 640,840. `0x67`: a black sliver at 1200 to 1216,0 to 60.
- `0x25`: narrow dark strips beside two palms, where the ground drops next to a ramp.
- `0x07`: a thin dark hook on the sand at 390,390 and short ones at the bank; the rope sags a little beside the tuft at 345,48.
- `0x69`: a dark upright board where the ramp in the east begins, at 620,690.
- `0x67` is in [giants.md](giants.md).
