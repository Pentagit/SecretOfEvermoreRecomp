# The round hut

One drawing of 9 x 9 cells stands ten times in the game: eight in the village `0x25`, Strong Heart's `0x33`, and the one on stilts in the swamp
`0x01`. The owner's wish: an uneven cylinder with an uneven cone on top, and every hut alike.

**Why it looked like a mushroom.** The artist drew the wall's circle flattened to 0.4. A shape that keeps to the drawing is a slab with a
slightly bent front. So here the *paint* follows the drawing and the *body* does not.

| Step | Where |
|---|---|
| Find: every cell of BG1 and BG2 that is one of the drawing's 57 (graphic hash and mirroring) votes for a hut's corner; 28 votes make one. Palms in front hide a few | `FindHuts`, `src/soe_maps3d_world.c` |
| Paint: one texture for all huts of a room, put together from the room's tiles. What stands before one hut is therefore not painted on it, and all are alike | `PaintHut` |
| Ground: under and behind a hut it goes on level, painted like the ground before the door. Without that the roof's tiles lay on the floor | `GroundHuts`, `Paint` |
| Body: wall radius 56, roof radius 67, eaves at 62, tip 48 higher, circles as deep as 0.6 of their width, radii uneven by up to 3 %. Straw runs straight from the tip to the rim; the unseen back is painted like the front. In the doorway a second, dark cylinder | `M3dHut`, `src/soe_maps3d_outdoor.c` |
| Light: the body itself stops the rays | `M3dHutTop`, `OccupyHuts` |

Rounder (0.8 and more) is possible, but then the tip leaves the screen for whoever stands beside the door.

`0x33` has a model of its own ([README.md](README.md)) and takes only the body from here. Without depth (`2d`) no body is drawn, in `0x33` and `0x34`
neither: the picture's own sheets are exact.

The pictures of `tools/renderer/outdoor.mts` (the prototype) still show the old hut. The hut's inside (`0x51`) is another drawing.
