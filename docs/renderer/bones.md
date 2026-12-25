# The skeleton view

A debugging view of the mod [3D maps](../mods/maps3d.md): the room as its lines instead of its paint, on dark ground (`src/soe_maps3d_bones.c`).
It shows what the mod *thinks* the shape is, without the drawing that makes one see depth where there is none. Key 1 of *3D debugging* until it says
"skeleton", the option *Grid* = Skeleton, or `SOE_MAPS3D_VIEW=bones`; in the lab `look <room> --view bones`.

| Line | Means |
|---|---|
| bright, coloured | a fold, a rim, the foot of a wall, or the outline of a round body; the colour is the surface's, as in the view *Surfaces* ([colours](world.md)) |
| the same, dashed and dim | it lies behind something |
| thin, bent | height: one line per tile (16 pixels) a surface climbs |
| thin, straight grid | the cells on level ground, every fourth one brighter |
| **striped magenta area** | a hole: nothing was drawn there, one looks through the mesh or past it |
| **thick magenta** | a tear: the ground's net ends here inside the room and nothing joins it |
| **yellow, orange, red** (from 10, 24, 48 pixels) | a jump: neighbouring corners lie that far apart in height and the paint between them is smeared to over three times its length |
| crosses | lights |

Characters, HUD and dialogue stay as they are, and the room still hides a character as it does in the painted view. No light, water waves, smoke or beams.

## How the lines are found

The model is 20,000 to 60,000 small triangles in sheets that know nothing of each other. Once per model:

1. **Weld.** Corners at one place of the picture and nearly one height are one point.
2. **Edges.** An edge is a line of the shape when a surface that meets it does not go on past it. "Goes on" bends by less than 37°. Two strips of a wall
   may be cut into different steps, so where no neighbour shares the corners, the spot 1.5 pixels past the edge is looked up among all triangles.
   Level ground may step by 4 pixels: that is a patch, no shape. An edge whose two surfaces lie on one side of it in the picture is an outline.
3. **Chains.** Such edges in a row become few straight lines that leave the row by 3.6 pixels at most, so a staircase of nodes is a diagonal.
   Loose pieces under 20 pixels are noise and go.

4. **Faults.** Everything of the net is asked, also what no camera sees yet (dashed): a hidden tear or jump shows as soon as one walks elsewhere.
   A wall that climbs a row per row of paint is no jump, however tall, nor is a side that was built on purpose with paint of its own.
   An edge that lies below the sheet on both its sides is buried and no tear.
   `SOE_MAPS3D_LOG=1` (always on in the lab) says how many there are, how bad the worst is and where: `look <room> --view bones` prints that line.

**Seams** (`Seams` in `src/soe_maps3d_world.c`, 2026-12-25). The ground's net remembers the heights of each node's four corners. Where two neighbours do not have the same one, a piece joins them,
in the dark of the higher one's last dot. It is drawn only where nothing else was (`kM3dFills`): a side somebody built, or a floor that goes on behind, stays what one sees. As a real side it was worse than
the hole: it hid the floors that halls show under their walls. 7,485 tears in 46 rooms became 265 in four (`0x3B` `0x59` `0x3F` `0x67`); the rest lies where a sheet ends on purpose or on the mirrored border.

Drawing: the painted picture is made first, for its depth and for what hides whom, then its colours are thrown away and the lines are drawn against that depth.

## Every room, measured

2026-12-24, one place per room: where the Boy stands in the lab's save state, 4:3. A clean number here says nothing about the rest of a large room. What a repair does to
it: `0x12` had 3338 jumps before it was made of blocks, and none since, but 60 tears it
did not have.

| Fault | Rooms | Worst |
|---|---|---|
| Dots one looks through | 27 of 122 | `0x70` 4201, `0x31` 2129, `0x17` 537, `0x54` 446, `0x2D` 305, `0x46` 283, `0x67` 214, `0x7E` 192, `0x43` 187, `0x3F` 176 |
| Tears in the ground, seen or hidden | 25 | `0x2D` 1176, `0x46` 1166, `0x44` 839, `0x3F` 658, `0x54` 590, `0x47` 581, `0x7D` 501, `0x59` 423, `0x24` 394, `0x27` 390 |
| Highest jump, in pixels (map x,row) | 71 with 48 or more | `0x3F` 184 (176,-64), `0x03` 154 (328,600), `0x49` 154 (308,340), `0x02` 147 (124,224), `0x10` 132 (132,236), `0x70` 128 (336,96), `0x75` 126 (292,332), `0x0D` 119 (240,656), `0x7C` 114 (292,60), `0x11` 112 (112,496) |
| Most jumps | 49 with 1000 or more | `0x49` 6138, `0x14` 4554, `0x1F` 4423, `0x76` 4241, `0x74` 4238, `0x2E` 4015, `0x17` 3641, `0x1A` 3528, `0x77` 3338, `0x0D` 3160 |

Checked against the painted picture: the smeared house wall of `0x31`, the drawn-out roots of `0x17`, the crumpled corner of `0x0D` and the black strip
below `0x70` are such places. In `0x70`, `0x31` and `0x17` the see-through dots lie past the map's edge, where nothing goes on. A place with
a negative number (`0x3F`, also `0x67` and `0x59`) lies in the mirrored strip the mod adds there, not in the drawn room.

## Known limits

- Ragged lines are mostly true: the guessed heights are ragged there. A canopy's outline runs along whole cells.
- A line can have a gap where the surface beside it bends just about 37°.
- The black round the floor of a hand-made hut is meant, so holes are not looked for there.
- A jump can be meant: a cliff nobody described has no paint for its side.
- Huts `0x33` and `0x34` show the shape that is played, the hand-made one; the views *Lines* and *Surfaces* show the general rule's.
