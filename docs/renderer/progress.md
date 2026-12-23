# Rooms in 3D: progress

What it is and how it works: [README.md](README.md).

## Status

| Step | State |
|---|---|
| R1 Hut inside `0x34`, object states change the model | ✅ 2026-12-22, still pictures |
| R2 Hut outside `0x33`: rising ground, canopy, hut | ✅ 2026-12-22, still pictures |
| R3 Fixed camera with the game's framing | ✅ 2026-12-22 |
| R4 In the game, as the mod [3D maps](../mods/maps3d.md): live grid, characters, HUD | ✅ 2026-12-22 |
| R7 Every room by a general rule, in the game: [world.md](world.md) | ✅ 2026-12-23, seen on still pictures of 18 rooms |
| R8 Lights that are followed, ray-traced light and shadows: [light.md](light.md) | ✅ 2026-12-23 |
| R10 Classes, levels from stairs, the grid and lamps of *3D debugging*, light without 3D, auras: [world.md](world.md) | ✅ 2026-12-23. Open: **things as tagged objects** (stool, candle, carpet ...) by tile graphic, so each gets its own shape and light once for all rooms |
| R11 God rays: jungle canopy, windows; a slowly moving sun | open |
| R9 The light as a shader on the GPU | open |
| R5 The nine huts `0x51`, a jungle room | open |
| R6 A box room: the inn `0x0C` | open: flat walls, box shapes |

R1 began in everscript-vscode v0.607.0 and moved here the same day.

## Decisions (owner, 2026-12-22)

- **Camera:** fixed, same as vanilla.
- **Uncertain shapes stay 2D**, characters included. Replaced for rooms on 2026-12-23: the whole world in 3D, mistakes included;
  the option *Rooms: Hand-made only* keeps the old rule. Characters stay flat.
- **Imperfections are fine:** no work on small seams for their own sake.
- **No viewer in the extension** for now.
- **Unwalkable green lies visibly higher than the path**, so the incline explains itself.
- **Everything about the renderer lives in this repository.**

## Known faults

- Seen from the side, things are flatter than they should be: they are as deep as the artist drew them. The fixed camera
  never shows it.
- `0x34`: small steps at the floor's front corners; a mirrored pattern where the wall texture repeats; the corners outside
  the hut show the background.
- `0x33`: plants on the bank lie on it like paint; only the bank and the canopy have height.
- The canopy's height, the bank, the hut's measurements and the path colours are set by hand.
- Pictures are brightened (`--gain 1.35`) and shaded a little; `--flat --gain 1` shows the plain art.
- The characters are placed by hand (pictures only; the game has the real ones).
- `0x33`: with a camera this far, a 26 px bank shifts by only about 4 % of the picture: the shading carries the step.
- `0x34`: the open near side has no wall, but the game's black surround still hides a character there, so at the lower
  left and right the Boy looks cut off by nothing. Owner to decide: draw something there, or show him whole.
- The profiles exist twice: `tools/renderer/profiles.mts` (RGB, ROM graphic numbers) and `src/soe_maps3d_profiles.c` (CGRAM
  indexes, tile hashes). Change both.
