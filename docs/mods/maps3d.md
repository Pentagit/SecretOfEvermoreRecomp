# 3D maps

Draws the world as 3D rooms, made from the game's own tiles while it runs, through the game's own fixed camera, and lights them
with ray tracing: torches, lava, shots and spells shine, move and throw shadows. Strong Heart's hut (`0x33`, `0x34`) has a
hand-made shape, every other room one by a general rule. Mode 7 and menu pages stay as they are. Package
`soe.enhancement.maps3d` 1.0.0, feature `maps3d`, plugin `soe.maps3d`, off by default. Presentation only: the game runs
exactly as without it. How a picture becomes a shape: [renderer/world.md](../renderer/world.md) (any room), [renderer/README.md](../renderer/README.md)
(the huts). Where the light is and how it moves: [renderer/light.md](../renderer/light.md).

## Features and options

| Option | Values | What it does |
|---|---|---|
| Light | Off, **Soft**, Dramatic | Ray-traced light. Dramatic makes rooms with fires of their own much darker. Off keeps the game's own brightness |
| Relief (`relief`) | **on**, off | Stones, bark and thatch have the form they are drawn with, and corners are darker: [renderer/light.md](../renderer/light.md), *Relief*. Needs Light |
| Rooms | **Every room**, Hand-made only | Hand-made only is the mod as it was in release 0.1.0: the two huts |
| Depth | None (2D), Subtle, **Normal**, Strong | How near the camera is (1000, 600, 400 map pixels). Nearer means more depth and more distortion towards the edges. None: the game's flat picture, with the light on it |
| Resolution | **Window**, Game | Window draws at up to three times the game's resolution. Game keeps the game's own pixels and costs least |

**Weather** (all of it needs Light; how it works and which room gets what: [renderer/weather.md](../renderer/weather.md)):

| Option | Values | What it does |
|---|---|---|
| Weather (`weather`) | Off, **Changing**, Clear sky, Cloudy, Rain, Thunderstorm, Snow | Changing: fronts come and go every few minutes, each only where it belongs. The others hold everywhere under the open sky |
| Sun (`sun`) | **As drawn**, A day passes, Morning, Noon, Evening, Night | The sun's way and colours outdoors, and what comes through windows. A day takes 20 minutes |
| Cloud shadows (`clouds`) | **on**, off | Soft shadows of clouds drift over the ground where the sun shines |
| Rain (`rain`), Snow (`snow`) | **on**, off | What changing weather may bring. Snow only round the castles |
| Lightning (`thunder`) | Off, **Gentle**, Full | Gentle swells slowly. Full is a quick double flash with a bolt, not for people who are sensitive to flashing light |

**Environment:**

| Option | Values | What it does |
|---|---|---|
| Living water (`water`) | **on**, off | Waves that bend what one sees through them and in them, a net of light on the bed, foam on the shore: [renderer/water.md](../renderer/water.md) |
| Living sand (`sand`) | **on**, off | Footprints, sand that slides, ripples of the wind |
| Sandstorm (`sandstorm`) | Off, **Now and then**, Always | Blown sand over the desert |
| Fog (`fog`) | **on**, off | Dark forest, castles, sewers; a little mist in the jungle |
| Swamp air (`swamp`), Bog air (`bog`) | **on**, off | Mist, spores and bubbles over the swamp; brown haze and gas over the tar |
| Sunbeams through leaves (`godrays`) | **on**, off | Shafts of light and spots of sun in the jungle |
| Fireflies (`fireflies`) | **on**, off | They light what is near them: swamp and dark forest, elsewhere in the green at night |
| Ants (`ants`), Insects (`insects`) | **on**, off | Trails of ants; butterflies, bees, beetles, dragonflies, gnats and moths |
| Machine rooms (`machines`) | **on**, off | Sparks, arcs, vapour, drifting lights and a scanning beam in the space station and its dome |
| Smoke (`smoke`) | **on**, off | Smoke rises from fire pits and hearths, thinly from torches, and swirls around who walks through it: [renderer/smoke.md](../renderer/smoke.md). Not with *Hand-made only* |

**3D debugging** is a second feature (`debug`, plugin `soe.maps3d.debug`, off by default; it switches 3D maps on). Keys while you play:

| Key | Does | Starts as (option) |
|---|---|---|
| 1 | Grid: off, lines over the art, coloured surfaces ([colours](../renderer/world.md)), [skeleton](../renderer/bones.md): only the edges of the shape, hidden ones dashed, with holes in magenta and violent jumps in yellow to red; crosses mark the lights | Lines |
| 2 | The Boy carries a warm lamp and the Dog a blue one: walk around to see light and shadows fall | Off |
| 3 | Light: off, soft, dramatic | the Light option |
| 4 | Rooms flat or 3D | the Depth option |
| 5 | Weather: the next one | the Weather option |
| 6 | Sun: the next one | the Sun option |

The debug overlay uses the number keys too: while it is on, hold **Shift** for these. With the lines or surfaces on, the huts show the general shape,
not their hand-made one.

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
5. **Characters.** The sprites in OAM. Which dots show is the PPU's own rule (OAM order, priorities), so without
   depth the same hides them; with depth, what stands in front in 3D (*Who hides whom* in [renderer/world.md](../renderer/world.md)); in the window's glow the light is added onto them, as the game does. Each
   sprite is matched to its entity by the entity's sprite record and stands on that entity's feet.
6. **Light** (`src/soe_maps3d_light.c`). Lights are found and followed, then every dot of the room and the characters is lit.
   Described water is painted over the textures before (`src/soe_maps3d_water.c`). Weather, fog, beams, sand, snow and puddles are part of the light; rain, sparks and animals are drawn
   over the result, each hidden by what stands before it ([renderer/weather.md](../renderer/weather.md)).
7. **Windows.** BG3's dots are copied from the finished picture. Sprites without an entity (portraits, menu icons) stay
   at their place on the screen.

The rasteriser cuts the picture into horizontal bands that the frame's thread and up to three helpers take in turn.

The result goes into the field at the game's resolution, so dumps and the other mods work on it, and to the window
through the host's `present_frame` at up to 3x, with whatever the other mods drew since on top. When the mod did not draw
a frame, `present_frame` returns 0 and the host takes its normal path.

Writes no guest state. Switches: `SOE_MAPS3D=0|1` (off, or on without the launcher),
`SOE_MAPS3D_LIGHT=off|soft|dramatic`, `SOE_MAPS3D_WEATHER=off|changing|clear|cloudy|rain|storm|snow`, `SOE_MAPS3D_SUN=drawn|day|morning|noon|evening|night`, `SOE_MAPS3D_THUNDER=off|gentle|full`,
`SOE_MAPS3D_SANDSTORM=off|sometimes|always`, `SOE_MAPS3D_SEED=<n>` (the same weather each time), `SOE_MAPS3D_<ID>=0|1` for each on/off option (`WATER`, `CLOUDS`, `FOG` ...), `SOE_MAPS3D_ROOMS=every|handmade`, `SOE_MAPS3D_DEPTH=2d|subtle|normal|strong`, `SOE_MAPS3D_DEBUG=1` (the keys), `SOE_MAPS3D_VIEW=game|grid|shape|bones`, `SOE_MAPS3D_LAMPS=on`, `SOE_MAPS3D_KEYS=<frame>:<key>,...` (presses
keys in a run without a keyboard), `SOE_MAPS3D_SCALE=1..4` (dots per game pixel), `SOE_MAPS3D_LOG=1` (builds,
time per frame, lights; `2`: lights every frame), `SOE_MAPS3D_WHOLE=1` (the whole room as one model, slow: for `tools/renderer/survey.mts`), `SOE_MAPS3D_ROUGH=<file>` (the rooms' lines from a copy of `src/soe_maps3d_rough.inc`: try one without building), `SOE_MAPS3D_SHOT=<dir>` with `SOE_MAPS3D_SHOT_FRAMES=<n,...>` (the game's picture, ours, the window's).
`2d` (or `flat`) with `SOE_MAPS3D_LIGHT=off` is the game's own projection, unlit: the check that nothing is misplaced.

## Known limits

- Shapes are guesses: [renderer/world.md](../renderer/world.md), *Known faults*. Light: [renderer/light.md](../renderer/light.md).
- In the window's resolution the host skips its own steps for that frame: frame blending has no effect, its messages are
  smaller, and the save-state menu's backdrop is the last frame the host drew itself.
- In a wide picture, characters the widescreen mod adds in the margins are not drawn in 3D rooms.
- Whoever stands close behind something of guessed height may be hidden a little too much or too little: *Who hides whom* in
  [renderer/world.md](../renderer/world.md).
- The faults of the rooms: [3d/progress.md](../3d/progress.md), of the shapes nobody described: [renderer/world.md](../renderer/world.md).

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
| 2026-12-23 | Every room, `flat` with light off against the game's picture, headless, 4:3, seven rooms (`0x08` `0x24` `0x25` `0x2A` `0x33` `0x38` `0x3F`) | 0.00 to 0.86 % of the pixels differ |
| 2026-12-23 | On (dramatic) against off after the same walk in `0x25` `0x2A` `0x38` `0x3F`: WRAM, VRAM, CGRAM, OAM, SRAM at two points | identical |
| 2026-12-23 | *Hand-made only* with light off against the build before, three frames in `0x33` | every colour identical |
| 2026-12-23 | Lights by eye and in the log: torches, campfire, lava, the Bazooka's shell (8 px a frame), two spells | found, followed, shadows fall away from them. Never seen: a light from a spell slot |
| 2026-12-23 | Saved selections in isolated copies: one that names 1.0.0 (with and without its folder left), off, own options | the package had been called 1.1.0: a selection naming 1.0.0 kept the old options in the launcher, because the build leaves old folders beside new ones. So it stays 1.0.0. Off stays off; options are read |
| 2026-12-23 | With levels and classes: `2d` with light off against the game's picture, six rooms, four of them on or beside stairs (`0x0A` `0x0B` `0x2B` `0x37` `0x39` `0x78`) | 0.06 to 1.88 % of the pixels differ |
| 2026-12-23 | By eye: the Shape view in eleven rooms, stairs in six, light in 2D in three, a blue spell's aura | as described in [world.md](../renderer/world.md) |
| 2026-12-23 | 3D debugging from a saved selection naming 1.0.0: keys 1, 2, 1, 3, 4 pressed by `SOE_MAPS3D_KEYS` | each did what the table says, by eye. The physical keys were not pressed by us |
| 2026-12-23 | `ctest` with this mod on in `replay_0x_widescreen` (every room in 3D now, at the game's resolution) | 12/12 |
| 2026-12-23 | Light, by eye from save states in the village `0x25` and the huts `0x34` `0x51`: fire pit, hearth, window, light over a ledge, the outline of a spell (glow bits `$7E:4F23` set by a script) | all shine; light falls down the ledge; the Boy throws no shadow in his own glow |
| 2026-12-23 | `2d` with light off against the game's picture after that change, four scenes in `0x25` `0x34` `0x51` | 0.00 to 1.18 % of the pixels differ |
| 2026-12-23 | Speed on the owner's setup (widescreen, 3x, dramatic, lamps and grid on; headless, unlimited, MacBook Air), old build against new, one after the other | 68 → 88 fps; the mod takes 10.0 → 6.3 ms a frame (worst 13.3 → 11.2). Without the mod 204 fps |
| 2026-12-23 | Living water in `0x4C`, by eye in 3D and `2d`: ripples of the jets, the mirror image torn by them, a lamp's glitter with the Boy in the pool, the grid's lines on top | as [water.md](../renderer/water.md) says. The first build had no water while the grid was on: fixed |
| 2026-12-23 | Living water on against off, same script on the owner's setup: WRAM, VRAM, CGRAM, OAM, SRAM | identical |
| 2026-12-23 | Its cost there (widescreen, 3x, dramatic, lamps, grid; headless, unlimited, two runs each) | the mod 6.2 → 7.4 and 8.3 ms a frame; 109 and 108 → 93 and 81 fps |
| 2026-12-23 | Described space in `0x3A` and `0x4C`, by eye against the build before, three places each: walls to their full height, gate and steps straight, water 16 below its rim, the Boy mirrored in it from the rim | good. The front wall's rim at the lower edge was not looked at from close by |
| 2026-12-23 | Tiles of ten rooms and the level shore: `2d`, light and water off, against the game's picture in `0x25` (two scenes) `0x34` `0x04` `0x4C` | 0.00 to 1.18 % of the pixels differ |
| 2026-12-23 | Described space in the ten rooms of Nobilia, by eye, two to eight places each | walls, podiums, houses, stairs, canals and crowns whole; people behind a house are hidden by it |
| 2026-12-23 | `2d`, light and water off, against the same frame of a run without the mod (stricter than the rows above, whose reference could be the mod's own picture), 17 places in 13 rooms | 0.01 to 1.62 % of the pixels differ, `0x1C` 2.8 and 5.4 %, `0x4D` 4.2 %: water and flames one step on, people walking, and the gaps named in [progress.md](../3d/progress.md) |
| 2026-12-23 | Cost of the blocks in `0x4C` against the build before (3x, the owner's settings, two runs each, a compiler running beside) | 12.1 and 12.8 → 16.2 and 14.7 ms a frame |
| 2026-12-23 | The same with the machine idle, one run each | `0x4C` 9.5, `0x70` 4.8, `0x3E` 6.3, `0x58` 4.2 ms a frame |
| 2026-12-23 | `0x58` `0x70` `0x3E`, by eye, three to five places each; `2d` against a run without the mod, twelve places in ten rooms | good; 0.01 to 0.8 %, and 2.5 to 4 % where half-transparent or moving water and flames are in view |
| 2026-12-23 | `0x5A` `0x01` `0x23` and the swamp's water, by eye, three to five places each; `2d` against a run without the mod | good; 0.5 to 0.6 %, and 4.7 to 7.6 % where moving water is in view |
| 2026-12-23 | The same, cost | `0x5A` 3.8 to 5.1, `0x01` 7.1, `0x23` 4 ms a frame |
| 2026-12-23 | `0x20` `0x52` `0x44`, by eye, two to six places each; `2d` against a run without the mod | good; `0x44` 0.7 to 7 % (light beams a step on, the Dog), `0x52` 2.4 % (drifting mist), `0x20` 0.05 %. Fast-forward shifts the drift and the white flash by a frame or two: compare those without it. Cost 3.8 to 7.7 ms a frame |
| 2026-12-23 | The three act 4 weapons in `0x4F`, held and swung; an attack, then rest until full, with the lights logged every frame | each weapon lights its surroundings, none while the hand is empty; no light from the flash |
| 2026-12-23 | The rough shape of every room nobody described, by eye, one place each, two dozen large ones at a second | they read as rooms; `0x02` `0x50` `0x53` `0x61` `0x6A` stay flat on purpose; faults in [progress.md](../3d/progress.md) |
| 2026-12-23 | `2d`, light and water off, against a run without the mod, one place in **all 127 rooms** | 121 below 0.8 %. `0x68` 1.1 and `0x52` 2.6 % (moving water, mist), `0x4B` 4.1 % (rounding at the rim of the darkness), `0x34` 8.1 % (the hand-made hut), `0x22` 52 and `0x74` 83 % (the same picture, a fade one step on) |
| 2026-12-23 | Cost of the higher walls (widescreen, 3x, dramatic; headless, one run each) | `0x65` 10.0, `0x1B` 9.3, `0x78` 6.9 ms a frame; the frame that builds the room up to 50 ms |
| 2026-12-23 | The round huts in `0x25` `0x33` `0x01`, by eye, 17 places, soft and dramatic; `2d` against a run without the mod, six places in four rooms | round wall and cone everywhere, no holes; 0.12 to 0.21 % (`0x34` was 8.1) |
| 2026-12-23 | Their cost in `0x25` (widescreen, 3x, dramatic; headless, three runs each, old and new in turn) | 11.1 → 12.4 ms a frame |
| 2026-12-23 | Hiding by depth: every character's visible dots in 2D and 3D, one place in all 127 rooms; the 19 places that differed most by eye or by cause | past the picture's edge, or behind a pillar, statue or wall that stands there in 3D. Two creatures in `0x1F` lose up to a quarter of their dots to pillars and slopes beside them |
| 2026-12-23 | The same build: `2d` in 12 rooms; `lab.mts sync`; village at 3x, three runs | at most 0.21 %; in sync with and without the mod; 8.2, 12.4 and 12.2 ms a frame |
| 2026-12-23 | After the general rule's rework (rims, posts, border, room light): 122 rooms by eye before and after; `flat` in all 127 | by eye better or equal in each but the right wall of `0x54`, which spreads; under 1 % except `0x52` 2.6, `0x4B` 4.1, `0x68` 1.1 and the two in mid-fade (`0x22` `0x74`), all as before |
| 2026-12-23 | The same build: `ctest`; old against new in turn at 3x, three runs each, two games running beside (so only the ratio counts) | 15/15 in sync; `0x3B` 14 to 27 → 8 to 15 ms a frame, `0x79` a quarter less, `0x25` and `0x65` about a fifth more (`0x65` least 15.4 ms: at the limit) |
| 2026-12-23 | After lava, window beams, furniture's round shadows, `0x02` `0x31` `0x32`: one place in all rooms by eye, the owner's eleven places closer; `flat` in all 127; `ctest` | by eye better or equal; the same five over 1 %, unchanged; 15/15 in sync |
| 2026-12-23 | The same build, at 3x on a quiet machine, old against new in turn, two runs each | `0x34` 6.2 → 6.4, `0x25` 7.6 → 8.4, `0x65` 13.5 → 14.0, `0x15` 5.6 → 7.6, `0x32` 6.0 → 6.9, `0x3B` 16.4 → 8.0 ms a frame; single frames up to 87 ms (`0x65`) |

Not checked: a real window (all runs were headless), a long dialogue, a longer fight, the rooms from end to end, a weaker machine.
| 2026-12-23 | Gourds, flowers, beds of leaves, soft window shadows, smoke, by eye in about 15 rooms (`0x25` `0x33` `0x34` `0x36` `0x38` `0x5C` and others with gourds), dramatic; the village also in soft light and in a wide picture, smoke at two moments | good; left over: a small dark green rectangle in `0x36`. Nobody has watched the smoke move in a window yet |
| 2026-12-23 | The same build: `flat` in 15 rooms, 16 places; `lab.mts sync` | 0.00 to 0.29 %; four of four in sync, with and without the mod |
| 2026-12-23 | Its cost (widescreen, 3x, dramatic; headless, two runs each, a game running beside; not compared with the build before) | `0x25` 13.4 and 13.9, `0x34` 10.9 and 11.1, `0x38` 12.4 twice; single frames up to 50 ms while a room is built |
| 2026-12-23 | Terraces in `0x25` `0x59` `0x5B`, cuttable grass in seven rooms, mushrooms in `0x07`, the face in `0x5B`, the edge of the huts in `0x51`, by eye in still pictures, soft and dramatic | good; what is left is in [terraces.md](../renderer/terraces.md) |
| 2026-12-23 | The same build: `flat` in 13 rooms, 16 places; `lab.mts sync` | 0.00 to 0.21 %; four of four in sync, with and without the mod |
| 2026-12-23 | Its cost (widescreen, 3x, dramatic; headless, one run each, on a machine with a load of 8: a game and two other programs beside it) | `0x25` 17.7, `0x59` 17.5, `0x5B` 14.6 ms a frame, single frames up to 90. Too noisy to compare with the rows above |
| 2026-12-23 | The volcano `0x3B` `0x3C` `0x3D` `0x3E` `0x3F`: upright rock and walls, level lava, pits, currents, by eye in still pictures in 15 places, dramatic; `0x3B` also without light | good; left over: dark patches in cave mouths, a small orange corner on a wall's foot |
| 2026-12-23 | The same build: `flat` in 5 rooms, 6 places; the build before its last edit in 7 more | 0.00 to 0.17 %; 0.00 to 0.22 % |
| 2026-12-23 | Its cost (widescreen, 3x; `0x3B` at 600,900, headless, load 9): this build and the one before, one after the other | 14.1 to 21.1 and 13.3 to 16.6 ms a frame, single frames up to 160 and 70. Too noisy for a verdict |
| 2026-12-24 | Magmar's pipes in `0x3F`, stalls and houses in `0x0A`, the bug, rocks and tar in `0x67`, by eye in still pictures, about 20 places in `0x67`, dramatic; `0x08` `0x1C` `0x4C` for damage | good; left over: short dark lines beside doors in `0x0A`, ragged rock west of the bug's head |
| 2026-12-24 | The same build: `flat` in 10 rooms, 12 places | 0.00 to 0.35 % |
| 2026-12-24 | The same build: `lab.mts sync` | four of four in sync, with and without the mod |
| 2026-12-24 | Rock on the sides of cliffs, whole pillars: `0x59` in 9 places, `0x67` in 6, by eye against the build before; `0x25` `0x5B` `0x3B` `0x3F` `0x07` `0x0A` for damage | good; `flat` in 8 rooms, 10 places 0.00 to 0.28 %; `sync` four of four |
| 2026-12-24 | A room measured less often: frame 400 after loading (widescreen, dramatic, headless, two runs each, old and new in turn) | `0x67` 16.6 and 18.8 → 8.6 and 9.3 ms a frame, worst 92 and 106 → 10 and 11; `0x59` the same as before |
| 2026-12-24 | Terraces in `0x07` and `0x69`, by eye in still pictures, about 12 places each; `0x25` and `0x59` in 9 against the build before; heights of `0x3B` `0x3F` compared by number | good, the last two identical; left over: see *Known faults* in [terraces.md](../renderer/terraces.md) |
| 2026-12-24 | The same build: `flat` in 5 rooms, 7 places; `lab.mts sync`; time at frame 280 (widescreen, 3x, dramatic, one run) | 0.00 to 0.58 %; four of four in sync; `0x07` 14.3, `0x69` 11.6 ms a frame |
| 2026-12-24 | Volcano, bare rock, swamp: `0x3B` `0x3C` `0x3D` `0x3F` `0x59` `0x65` `0x67` by eye in still pictures, lamps on; `flat` in 12 places of these and `0x07` `0x25` `0x5B` `0x69` | good; 0.00 to 0.32 % |
| 2026-12-24 | The same batch: `ctest`; height maps of every room | 15/15 (a build before the swamp); 123 rooms, one headless start hung and ran on the second try |
| 2026-12-24 | The same batch: `lab.mts sync` | four of four in sync (before the bushes and the faster blur, which only draw) |
| 2026-12-24 | Soft shadows, time in `0x67` against the build before (widescreen, 3x, dramatic, frame 280, in turn; the owner's game ran beside it, so all values are high) | first 23 to 28 ms against 16.5 to 20; blurred only near shadows 13.0 and 18.9 against 16.0 and 15.7. Not yet measured on a quiet machine |
| 2026-12-24 | Crystals and pits of `0x27`, by eye in 9 places, lamps on; `flat` there and in `0x3B` `0x3C` `0x5C` | good; 0.29 to 0.62 % in `0x27`, the others as before |
| 2026-12-24 | Fern crowns in `0x5C` `0x38` `0x41`, by eye; `flat` there and in `0x25` | good; 0.00 to 0.26 % |
| 2026-12-24 | Ghost shadows, reeds, even rock, lilies: `0x06` `0x25` `0x3C` `0x3D` `0x3E` `0x5B` `0x65` `0x66` `0x07` `0x2F` `0x04` `0x05` by eye in still pictures, lamps on; `flat` in 25 places of these and `0x0D` `0x27` `0x33` `0x38` `0x3B` `0x59` `0x67` | good; 0.00 to 0.56 % |
| 2026-12-24 | Panels and halls: `0x08` `0x0A` `0x24` `0x29` `0x2D` `0x23` by eye; `flat` in 8 places of these | good; 0.03 to 0.18 %; `lab.mts sync` four of four, `ctest` 16 of 16 |
| 2026-12-24 | Exact pieces, waders, urns, lamp and teleporter: `0x06` `0x0B` `0x0C` `0x1C` `0x1D` `0x2B` `0x2F` `0x4B` `0x4F` `0x55` `0x56` `0x57` `0x64` by eye in still pictures; `flat` in 16 places of these and `0x05` `0x08` `0x0A` | good; 0.04 to 0.80 %, `0x1D` 1.2, `0x4B` 4.1 as before; `lab.mts sync` four of four |
| 2026-12-24 | The chasms of `0x24` `0x29` `0x2D` and the great columns of `0x29` `0x2A` `0x2C` `0x2D`, by eye in 17 places, half of them with lamps; `flat` in 8 places; `ctest`: the build before these two | good; left over: a pale streak below a pillar in `0x24` at 770,625, torn edges at the platform of `0x29`; 0.01 to 0.74 %; 16 of 16 |
| 2026-12-24 | Shrines: `0x2A` `0x2C` by eye in still pictures; `flat` in 14 places of these and `0x24` `0x28` `0x29` `0x2B` `0x2D` `0x3B` `0x55` `0x57`; `lab.mts sync` (before the last rails, which only draw) | good; 0.00 to 0.80 %; four of four in sync |
| 2026-12-24 | Castle, wood and well: `0x0E` `0x0F` `0x10` `0x14` `0x19` `0x1F` `0x20` `0x21` `0x22` `0x62` `0x6D` `0x76` by eye in still pictures; `flat` in these and `0x0C` `0x2A` `0x2C`; `lab.mts sync`; `ctest` | good; 0.00 to 0.65 %, hedges 1.6 to 1.7 (blades of grass at their feet); sync four of four and 16 of 16 (before the wood's heights reached the light, which only draws; the tests up to `replay_01` again after it) |
| 2026-12-24 | Acts 3 and 4: `0x00` `0x0D` `0x0F` `0x10` `0x11` `0x42` to `0x47` `0x54` `0x62` `0x6E` `0x71` `0x72` `0x73` `0x75` `0x78` `0x7D` `0x7E` by eye in still pictures; `flat` in 36 places of these and `0x0E` `0x14` `0x24` `0x29` `0x2D`; stained glass in `0x0E` `0x10` `0x72` and the street `0x31` by eye | good; 0.00 to 0.59 %, the last four at most 0.25; left over: see docs/3d/progress.md |
| 2026-12-24 | Skeleton view (key 1): every room measured at one place ([list](../renderer/bones.md)), about 20 by eye, 14 of them beside the painted or the *Surfaces* view; key 1 pressed three times by `SOE_MAPS3D_KEYS`; `flat` in `0x25` `0x29` `0x33` | lines and faults where they are seen; 0.03 to 0.19 % |
| 2026-12-24 | Skeleton view, time in `0x25` `0x0F` `0x67` (widescreen, 3x, other runs beside it, so all values are high) | 16 to 18 ms a frame against 32 to 45 ms for the painted view; finding the lines 4 to 30 ms, once per shape |
| 2026-12-24 | Weather and environment all off against the build before, the same frame in twelve rooms (`0x0D` `0x14` `0x1B` `0x22` `0x25` `0x34` `0x38` `0x40` `0x49` `0x4C` `0x65` `0x7B`) | every colour identical |
| 2026-12-24 | `flat` with them in seven rooms (`0x1B` `0x25` `0x33` `0x34` `0x4C` `0x65` `0x7B`) | 0.00 to 0.39 % of the pixels differ |
| 2026-12-24 | Time per drawn frame, build before → this one with the default options, one after the other | `0x25` 11.9 → 13.6 ms, `0x07` 10.0 → 8.9, `0x22` 6.2 → 7.2, a storm in `0x7B` 8.9 → 10.1 |
| 2026-12-24 | By eye: every weather and sun state and every environment effect of [weather.md](../renderer/weather.md), each in at least one room | as described there. Still pictures and short runs, not a long walk through the game |
| 2026-12-24 | `lab.mts sync` with the final build: recordings 01 and 02, each plain and in widescreen with 3D | 4 of 4 stay in step |
| 2026-12-24 | A saved selection from before the weather options (lamps and grid on, dramatic, widescreen), in an isolated copy: `0x1B` `0x25` `0x36` `0x5A` `0x7B` | loads, the new options have their defaults. The first build showed no weather while the grid was on, as the water once did: fixed |
| 2026-12-24 | Frame time with that selection, build before and this one in turn, twice each, the machine busy with other work | `0x36` 14.5 → 17.0 ms; `0x25` and `0x4C` no difference beyond the noise (22 to 29 ms) |
| 2026-12-24 | The seven worst nets of the rest, `0x16` `0x17` `0x1A` `0x27` `0x28` `0x48` `0x49`: `flat`, and the whole net of all 123 rooms before and after (`survey.mts`) | `0x16` 0.67, `0x17` 0.62, `0x27` 0.18 %; jumps 451,191 → 288,281, tears 7,478 → 7,493 |
| 2026-12-24 | Time per drawn frame of the three largest descriptions (widescreen, 3x, the lab's runs beside them) | `0x16` 11 to 15 ms, `0x17` 7, `0x1A` 12 |
| 2026-12-24 | Leaves as one bank (`Woods`), in 54 other outdoor rooms by their numbers | jumps change by less than 0.1 %, tears not at all |
| 2026-12-25 | Snow and relief: `0x25` in seven places, `0x08` `0x19` `0x33` `0x37` `0x38` `0x39` `0x4E` `0x5B` `0x62` `0x6C` `0x70` `0x76` `0x7B` one each, in snow; `0x25` also under a clear sky; torches in `0x0E` `0x2D` `0x6E` `0x72`, by eye in still pictures | walls and fires bare, crowns and roofs dusted, prints of the Boy, the Dog, villagers and lizards. `0x37` keeps its older torn walls |
| 2026-12-25 | `flat` in `0x25` `0x7B` `0x0E` | 0.14, 0.39, 0.22 % |
| 2026-12-25 | Time per drawn frame in `0x25` in snow, the build before and this one in turn, three runs each, one game at a time on a busy machine | 16.7 to 19.3 (mean 18.1) before, 17.3 to 20.8 (mean 18.5) now: no difference beyond the noise. An hour earlier 8.8 |
