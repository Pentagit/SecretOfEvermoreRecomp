# Halls: rooms stamped into stone

**Why.** Many rooms of act 2 are cut out of one block of brick (the owner's picture of them): the stone goes up to the ceiling everywhere, only the rooms and passages
are missing, with upright sides and all nearly equally deep. The drawing shows only the walls that face us. The rest is black, and black says
nothing about a height, so the general rule made slopes and lost the hidden passages.

A line `Hall` in `src/soe_maps3d_rough.inc` names the area and the depth. Rooms: `0x24` (64 px), `0x29` and `0x2D` (104 px); the castle of act 3 `0x6E` `0x71` `0x72`, its cellars `0x73`, its houses `0x7D`, the hall with the pit of skulls `0x28` (112 px), the sewer `0x79` and the pipe maze `0x12` (gutters and pipes are floors by `Flat` with colours; nothing that hangs down from the wall lifts them); the station of act 4
`0x00` `0x42` to `0x47` `0x49` (112 px) `0x54` `0x7E`. Since 2026-12-24 also the caves, castles, towers and huts `0x0E` `0x10` `0x14` `0x2E` `0x30` `0x4A` `0x4B` `0x51` `0x5D` `0x5E` `0x5F` `0x60` `0x63` `0x64` `0x6F` `0x74` `0x77` `0x7A`.
One line made these rooms upright that were cloths before. **Not for** `0x07` `0x1A` (described instead: [panels.md](panels.md)) `0x25` `0x33` `0x35` `0x36` `0x59` `0x65` `0x68` `0x6B` `0x75`: there black is an abyss, or the wall is rock under open sky. Code: `src/soe_maps3d_hall.c`.

| Rule | Reason |
|---|---|
| Whatever is no floor and hangs together with at least 64 black nodes is stone, as high as the block | a pillar or an urn in the room is no part of it |
| The edge of the map counts as black | a wall that runs along it has none beside it, and leaned |
| Top and front stand on the same floor, the one before the wall | where the floor behind lies higher, the top jutted out over its own front, and each column got a side: saw teeth |
| A wall that runs north to south is painted as a thin line: that is the edge of the top (`Edges`) | taken for a wall that faces us it stood far in the south and left a black wedge |
| The block is a closed body, each column a profile over the depth ([sides.md](sides.md)) | sides compared row by row left slits and saw teeth |
| A small thing before a wall (up to 16 nodes wide, 8 deep: a bed, a pot, a chest) stays on the floor and does not move the wall above it (`Proud`), in a corner of the room too | the painted column goes up from its foot, so a slab of wall with half a window stood forward over every bed |
| A machine with a display or heater in it (`Shine`) is one upright piece on one foot, whichever layer has its parts and however wide (`Machines`) | its screens were torn in two |
| What moves in or beside such a machine is no pool (`Machine` in `src/soe_maps3d_world.c`) | fans and pictures move, and moving things of that size were taken for water one can walk on |
| A floor of fewer than 80 nodes is none | flames move, so their tile was taken for floor and cut holes into the stone |
| A pillar is one piece on one foot | several heights on one sheet buckle |
| A pillar's foot that BG1 covers, with floor one walks under on both sides, is floor (`HiddenFeet`) | nobody sees it; as stone it was a tooth between two gaps under the wall's top (`0x28`) |
| A hidden passage is a floor like any other | one walks inside the wall, between two upright sides |
| The chasms between the halls are pieces of `Gap` ([terraces.md](terraces.md)), laid after the stone | no colour says where they end |
| South of a floor the ground goes on dark (`M3dHallGaps`) | otherwise one looks through a slit into nothing |
| Where the picture is black between that floor and the wall, it stays black there, and behind the wall too (`kM3dBlackNode`) | carpets and flagstones lay in the dark a second time, before every door sill of `0x71` |

**A floor full of things that block the way** (`0x49`: girders, pipes, machines). Do not name what lies on the ground. One `Flat` line makes the whole floor level, whatever blocks the way, and
only what really stands gets a line after it: three machines as `Block`, their pipes as `Tube` with the pipes' palettes, the lifting beam as `Beam`. 28 lines, and its jumps went from 19,661 to 523.
Later lines win, so the order is hall, floor, bodies.

**Behind a free pillar** BG2 often holds the wall it was copied from. The game never shows it; in 3D the pillar's top leans away and it would lie on the floor. `M3dHallBehind`
paints what BG1 hides wholly, and no open floor of the room has, like the nearest open floor (`beside`, as in described rooms). Its marks are cleared for every room
(`M3dShapeRoom`): once a hall read those of the room before it, and black squares showed in the floor, but only when one came from the right room.

**The floor nobody saw** (`soe_maps3d_hidden.c`). A column hides the ground at its place, and the artists left it black there: in 3D a shaft beside every head. What is black, hidden by BG1
and up to three cells from open floor gets that floor. A head on the ground's own layer hangs at the wall's top: a piece of floor is laid below it. A head whose foot row is
stone stands on the block's edge: it is a pillar seen from behind.

**The paint of the sides:** [sides.md](sides.md).
