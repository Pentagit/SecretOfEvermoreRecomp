# Terraces: floors on different heights without stairs

Some rooms show cliffs, ramps and plateaus, and the game has no stairs there that would say how high each floor lies ([world.md §2](world.md)). The general rule then
puts every floor on one height and lets rocks swell into hills. For such rooms a person writes down the few facts the picture tells the eye, and
`src/soe_maps3d_terrace.c` does the rest. So far: the village `0x25`, the jungle's edge `0x5B`, the canyon `0x59`.

## The lines

In `src/soe_maps3d_rough.inc`, in room pixels:

| Line | Says |
|---|---|
| `kRoughCliff` | the room has terraces, and its cliffs are this tall |
| `kRoughLevel` | the floor at this point lies this high |
| `kRoughRamp`, `kRoughRampEast`, `kRoughRampWest` | this rectangle climbs so many pixels to the north, east or west |
| `kRoughLow` with 0 | rubble that blocks the way and is no cliff |
| `kRoughGrass` | how many kinds of cells are grass one can cut (any room, with or without terraces) |

## What follows from them

1. **Floors.** Each level spreads from its point over everything one can walk to, and through ramps, which are entered only at their ends.
2. **Rims.** Where BG1 hides whoever walks there, a higher floor's edge hangs over a lower one: the spreading stops, and the ground below belongs to the lower
   floor. The collision word tells: bit 12 (a character is drawn before BG1) is off, or bit 6 (open to who comes from another plane) is on.
3. **Cliffs.** The wall stands upright on the floor south of it, up to the height of the cliffs; its top goes on level. Sideways it is steep.
4. **Rocks on their own** are as tall as the cliffs. Their tops are often painted on both layers, so BG2's copy rises with BG1's.
5. **Plants** (found by their greens) are no rock: they stand on the lower floor or slope gently between two.
6. **Unpainted sides.** The game never drew a plateau's side or back. With depth one sees a little of it: the floor's paint there, darkened.

## Grass one can cut

It blocks the way until it is cut, and so it became a hill. It is ground: only its leaves rise, up to 4 pixels. The cells are known by their place in the
room's list of cell kinds, where those of the grass come first. Rooms: `0x05` `0x07` `0x36` `0x38` `0x41` `0x5B` `0x69`.

## A new room

1. Look at the whole room (`tools/renderer/rooms/rooms.mts look`), decide which grounds are one floor and how tall the cliffs are in tiles.
2. Write the lines, build, and look with the grid on ([maps3d.md](../mods/maps3d.md)): a floor of the wrong height shows as a slope or a dark wall.
3. A floor that swallows its neighbour has a gap in its rim: put a ramp there, or name the neighbour's level.

## Known faults

- `0x59`: a small black wedge west of (330,760), a dark strip on a few rock faces, and stones stretched on slopes in the north.
- `0x25`: narrow dark strips beside two palms, where the ground drops next to a ramp.
- `0x67` and `0x69` have cliffs too and no lines yet.
