# Speed of the 3D rooms

What a frame of the mod [3D maps](../mods/maps3d.md) costs, and why it costs no more. All on the processor: every video backend, no window needed. A frame has 16.6 ms, and the
game itself wants a part of them.

## Where the time goes

`SOE_MAPS3D_LOG=1` (always on in the lab) prints every 100 drawn frames: the mean, the worst, and five parts.

| Part | Is |
|---|---|
| model | the room read, its shape, its paint, water |
| draw | triangles |
| sprites | finding lights, characters, weather's small things |
| light | rays, soft shadows, air, smoke |
| rest | HUD, the smaller picture for the game's own window |

## What makes it cheap

1. **Only what is seen is painted, and only when it changed** (`Repaint`, `PaintSeen` in `src/soe_maps3d_world.c`). The model covers more than the screen, for the ground tilts away. First its
   points are placed on the screen (`M3dLookAt`), then the 16x16 cells that some triangle there shows are marked (`M3dSeen`), then the marked cells are painted that are not up to date, then
   it is drawn (`M3dDraw`). A cell is out of date when a graphic *the room uses*, one of its two maps, a colour, a layer's shift or the measured shape is another than in the frame before. The rest of VRAM
   belongs to the characters and changes with every step they take. When the shape is built anew all of it is painted, for some shapes ask what is painted.
2. **Level ground is one piece** (`LevelQuad`): up to 32 pixels from west to east instead of one square of 4. Along a row of the picture nothing comes nearer, so the paint lies where it lay.
   Half of the triangles go. The skeleton keeps them all: there the edges are counted.
3. **A row of a triangle knows its first and last dot** before the loop over them begins (`Within`), and texture coordinates are whole numbers. What lies in one plane stays as it was first drawn (`kSame`).
4. **What never changes of the light is kept** per map pixel, lamps and characters are asked for runs of 16 pixels, and light is laid on the dots eight at a time: [light.md](light.md), *What stays is kept*.
5. **Up to eight threads** (`M3dParallel`), 32 bands that they take one after another. Every loop over dots goes through it.
6. **Measuring a room** takes the time of several frames. It asked the lines of `soe_maps3d_rough.inc` for every node and walked through all rooms' lines each time, a third to two thirds of
   its time; now each line knows the next of its room (`LinkLines`). And it happens less often: a graphic that somebody named counts after 12 frames, one that merely moves after 12, 24, 48 and then 96 (`kPatience`).

## Rules

- **Measure with the options the game is built with.** Until 2026-12-25 the lab compiled the mod without the options `CMakeLists.txt` gives its files, with `-O1`: every time it printed was too long, and nobody knew.
- **Compare the picture, not the feeling:** the same room and frame with the old and the new program, dot by dot. `SOE_MAPS3D_SEED=7` holds the weather. A dot at the edge of a texel may move, an area may not.
- Loops over pixels: a fixed number of steps, no library call inside (`M3dLeast`, `M3dMost`, `M3dFloor` instead of `fminf`, `fmaxf`, `floorf`), one kind of number. Then the compiler does four or eight at once.
- What is kept needs a list of everything it depends on, in one struct that is compared (`Cause`). A forgotten cause is a picture that stays wrong until one walks away.
- No state may depend on which thread came first: tests compare pictures.

## Next, if it must be faster

- The host can take over drawing (`render_hd_surface`): *Next: a shader* in [light.md](light.md).
- Measuring in pieces over several frames, or beside the game. All of it works on static memory now.
- The game still draws its own picture below ours.
