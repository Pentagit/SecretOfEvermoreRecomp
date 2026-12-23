# 3D maps

Draws the world as 3D rooms, made from the game's own tiles while it runs, through the game's own fixed camera, and lights them
with ray tracing: torches, lava, shots and spells shine, move and throw shadows. Strong Heart's hut (`0x33`, `0x34`) has a
hand-made shape, every other room one by a general rule. Mode 7 and menu pages stay as they are. Package
`soe.enhancement.maps3d` 1.1.0, feature `maps3d`, plugin `soe.maps3d`, off by default. Presentation only: the game runs
exactly as without it. How a picture becomes a shape: [renderer/world.md](../renderer/world.md) (any room), [renderer/README.md](../renderer/README.md)
(the huts). Where the light is and how it moves: [renderer/light.md](../renderer/light.md).

## Features and options

| Option | Values | What it does |
|---|---|---|
| Light | Off, **Soft**, Dramatic | Ray-traced light. Dramatic makes rooms with fires of their own much darker. Off keeps the game's own brightness |
| Rooms | **Every room**, Hand-made only | Hand-made only is the mod as it was in 1.0.0: the two huts |
| Depth | Subtle, **Normal**, Strong | How near the camera is (1000, 600, 400 map pixels). Nearer means more depth and more distortion towards the edges |
| Resolution | **Window**, Game | Window draws at up to three times the game's resolution. Game keeps the game's own pixels and costs least |

Characters, HUD, dialogue and menus stay flat pictures. The camera never turns.

## How it works

Each frame, between `begin_sim_frame` and `end_sim_frame` (`src/main.c`), before the debug overlay, the combat labels and
the HUD mod draw:

1. **Gate.** The field's PPU mode (`$2105` = `$39`, its two maps in place, display on), a room with a shape, and the
   room grid in WRAM equal to at least 90 % of the tilemap words on screen. Otherwise the frame is the game's: menu pages,
   Mode 7, a room still loading.
2. **Room** (`src/soe_maps3d_scene.c`). The grid at `$7F:0000` and its stamps give BG1, BG2 and collision per cell. When
   a cell changes (a gourd opens), the model is built again.
3. **Shape.** Any room: `src/soe_maps3d_world.c`. The huts (`src/soe_maps3d_interior.c`, `src/soe_maps3d_outdoor.c`, numbers in `src/soe_maps3d_profiles.c`). A port of
   the prototype in `tools/renderer/`. Colours are recognised by CGRAM index and known things by a hash of their tiles, so
   a fade or another palette changes neither. A room that does not look as its profile says stays 2D.
4. **Paint.** The textures are filled from VRAM and CGRAM every frame: tile animation, fades and the dimming under a menu
   follow by themselves.
5. **Characters.** The sprites in OAM. Which dots show is the PPU's own rule (OAM order, priorities), so what hides a
   character in the game hides them here; in the window's glow the light is added onto them, as the game does. Each
   sprite is matched to its entity by the entity's sprite record and stands on that entity's feet.
6. **Light** (`src/soe_maps3d_light.c`). Lights are found and followed, then every dot of the room and the characters is lit.
7. **Windows.** BG3's dots are copied from the finished picture. Sprites without an entity (portraits, menu icons) stay
   at their place on the screen.

The rasteriser cuts the picture into horizontal bands that the frame's thread and up to three helpers take in turn.

The result goes into the field at the game's resolution, so dumps and the other mods work on it, and to the window
through the host's `present_frame` at up to 3x, with whatever the other mods drew since on top. When the mod did not draw
a frame, `present_frame` returns 0 and the host takes its normal path.

Writes no guest state. Switches: `SOE_MAPS3D=0|1` (off, or on without the launcher),
`SOE_MAPS3D_LIGHT=off|soft|dramatic`, `SOE_MAPS3D_ROOMS=every|handmade`, `SOE_MAPS3D_DEPTH=subtle|normal|strong|flat`, `SOE_MAPS3D_SCALE=1..4` (dots per game pixel), `SOE_MAPS3D_LOG=1` (builds,
time per frame, lights; `2`: lights every frame), `SOE_MAPS3D_SHOT=<dir>` with `SOE_MAPS3D_SHOT_FRAMES=<n,...>` (the game's picture, ours, the window's).
`flat` is the game's own projection, unlit: the check that nothing is misplaced.

## Known limits

- Shapes are guesses: [renderer/world.md](../renderer/world.md), *Known faults*. Light: [renderer/light.md](../renderer/light.md).
- In the window's resolution the host skips its own steps for that frame: frame blending has no effect, its messages are
  smaller, and the save-state menu's backdrop is the last frame the host drew itself.
- In a wide picture, characters the widescreen mod adds in the margins are not drawn in 3D rooms.
- Where perspective moves the edge of a thing, a character behind it is cut along the game's edge, a pixel or two off.
- The faults of the shapes themselves: [renderer/progress.md](../renderer/progress.md).

## MesenCE counterpart

None: only the picture changes, so there is no guest state to compare.

## Checks

| Date | What | Result |
|---|---|---|
| 2026-12-22 | Headless from save states in `0x33` and `0x34`, `flat` against the game's picture of the same frame, sprites and HUD included | `0x33` differs in 0.07 % of the pixels, `0x34` in 8.15 %: the surround's frayed edge over the wall and the outlines of the furniture |
| 2026-12-22 | By eye in both rooms: walking, a gourd opened (the model changes), found-item text, the ring menu with its window and dimming, Strong Heart in the window's glow, the fades of the room change, Boy and Dog in the doorway | as the game shows them, with depth |
| 2026-12-22 | On against off after the same script (gourd, room change): WRAM, VRAM, CGRAM, OAM, SRAM at two points; the first also with widescreen and the HUD at the top | identical |
| 2026-12-22 | Widescreen (342 px) with the HUD mod at the top, the window's picture | the HUD lies sharp over the 3D room at the picture's edges |
| 2026-12-22 | An isolated copy of the build with its own `state.toml`: no selection, feature off, feature on with each resolution | drawn only when selected; the options are read |
| 2026-12-22 | `ctest`, with this mod on in `replay_0x_widescreen` too (those replays do not enter the two rooms: they check that it stays out of the way) | 10/10 |
| 2026-12-22 | Time per drawn frame, Apple Silicon, quick build | 2.1 ms at 1x, 5 ms at 2x, 9 ms at 3x; nearly all of it filling triangles. No weaker machine measured |
| 2026-12-22 | The owner's window (widescreen, 342 px, 3x: 1026 px wide) gave about 40 fps in the two rooms; then drawn in bands on four threads | `0x33` 11.5 → 4.3 ms, `0x34` 7.7 → 3.4 ms a frame (headless; the frame rate in a real window not measured again) |
| 2026-12-22 | `flat` in a wide picture, before and after the bands | identical to each other; both differ from the game's picture in 6.5 % (`0x33`) and 22.9 % (`0x34`) of the dots, not looked into (the first row above was a 4:3 picture) |
| 2026-12-22 | A black grid over the Boy and Dog: each dot's right edge was projected at the next row's depth | fixed; by eye in `0x33` |
| 2026-12-23 | 1.1.0, `flat` with light off against the game's picture, headless, 4:3, seven rooms (`0x08` `0x24` `0x25` `0x2A` `0x33` `0x38` `0x3F`) | 0.00 to 0.86 % of the pixels differ |
| 2026-12-23 | On (dramatic) against off after the same walk in `0x25` `0x2A` `0x38` `0x3F`: WRAM, VRAM, CGRAM, OAM, SRAM at two points | identical |
| 2026-12-23 | *Hand-made only* with light off against 1.0.0, three frames in `0x33` | every colour identical |
| 2026-12-23 | Lights by eye and in the log: torches, campfire, lava, the Bazooka's shell (8 px a frame), two spells | found, followed, shadows fall away from them. Never seen: a light from a spell slot |
| 2026-12-23 | Saved selections in isolated copies: one that names 1.0.0 (with and without its folder left), off, own options | loads 1.1.0, or 1.0.0's manifest with the defaults; off stays off; options are read |

Not checked: a real window (all runs were headless), a long dialogue, a longer fight, most of the 127 rooms, a weaker machine.
