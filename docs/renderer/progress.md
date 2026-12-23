# The prototype: decisions and faults

The state of all 3D work is in [3d/progress.md](../3d/progress.md). This page keeps what belongs to the prototype: the two huts
`0x33` and `0x34` ([README.md](README.md)) and the decisions taken with it.

## Decisions (owner, 2026-12-22)

- **Camera:** fixed, same as vanilla.
- **Uncertain shapes stay 2D**, characters included. Replaced for rooms on 2026-12-23: the whole world in 3D, mistakes included;
  the option *Rooms: Hand-made only* keeps the old rule. Characters stay flat.
- **Imperfections are fine:** no work on small seams for their own sake.
- **No viewer in the extension** for now.
- **Unwalkable green lies visibly higher than the path**, so the incline explains itself.
- **Everything about the renderer lives in this repository.**

## Known faults of the two huts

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
