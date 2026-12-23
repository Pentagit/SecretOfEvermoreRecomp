# The round hut

One drawing of 9 x 9 cells stands ten times in the game: eight in the village `0x25`, Strong Heart's `0x33`, and the one on stilts in the swamp
`0x01`. The owner's wishes: an uneven cylinder with an uneven cone on top, every hut alike, in the drawing's own form and size.

**Why it looked like a mushroom.** The artist drew the wall's circle flattened to 0.4. A shape that keeps to the drawing is a slab with a
slightly bent front. So here the *paint* follows the drawing and the *body* does not.

| Step | Where |
|---|---|
| Find: every cell of BG1 and BG2 that is one of the drawing's 57 (graphic hash and mirroring) votes for a hut's corner; 28 votes make one. Palms in front hide a few | `FindHuts`, `src/soe_maps3d_world.c` |
| Paint: one texture for all huts of a room, put together from the room's tiles. What stands before one hut is therefore not painted on it, and all are alike | `PaintHut` |
| Ground: under and behind a hut it goes on level, painted like the ground before the door. Without that the roof's tiles lay on the floor | `GroundHuts`, `Paint` |
| Form: the drawing's outline, read off as pairs of radius and row and turned around the middle: tip, bell of straw, dark brim, its hem, wall (`kHutLine`). Radii uneven by up to 3 %. In the doorway a second, dark cylinder | `M3dHut`, `src/soe_maps3d_outdoor.c` |
| Depth: circles are 0.55 as deep as wide, where the drawing has 0.4. The unseen back falls away along the line of sight; round like the front, it showed as a broad second brim | `HutPoint` |
| Size: what is high is near the camera and drawn larger. So the body is 0.87 as tall and 0.94 as wide as drawn, and in the picture as large as in 2D (`kHutTall`, `kHutWide`) | `HutPoint` |
| Foot: what blocks the way right at the wall (the stones at the door) is level ground, no slope. It threw square shadows (`M3dHutNear`) | `GroundHuts` |
| Light: the body itself stops the rays | `M3dHutTop`, `OccupyHuts` |

A straight cone was tried first: the owner found it too simple and far too tall beside the 2D hut.

`0x33` has a model of its own ([README.md](README.md)) and takes only the body from here. Without depth (`2d`) no body is drawn, in `0x33` and `0x34`
neither: the picture's own sheets are exact.

The pictures of `tools/renderer/outdoor.mts` (the prototype) still show the old hut. The hut's inside (`0x51`) is another drawing.
