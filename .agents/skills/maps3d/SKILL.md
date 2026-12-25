---
name: maps3d
description: Change or debug the 3D maps mod (src/soe_maps3d*) and see it in the game. Use for its geometry, light, shadows, water, weather, sand, animals or speed, or when a 3D room looks wrong.
---

# Skill: the 3D maps mod

The mod redraws the game's 2D rooms in 3D and writes no guest state. Before changing anything read what is wanted, [owner-rules](../../../docs/3d/owner-rules.md),
and what already went wrong, [lessons](../../../docs/3d/lessons.md). State of the work: [progress](../../../docs/3d/progress.md).
How to describe a room instead of changing code: skill `rooms-3d`.

## 1. Code or description?

Look at the place first (§3). Then:

| The fault | Belongs in |
|---|---|
| one room or one drawing: wrong height, a hole, a statue lying flat | that room's description, skill `rooms-3d` |
| the same fault in rooms nobody described | the general rule, `src/soe_maps3d_world.c` or `src/soe_maps3d_class.c` |
| a described thing is ignored or drawn wrongly | `src/soe_maps3d_tiles.c`, `src/soe_maps3d_world.c` |
| light, shadow, water | their files below |

Never write a room number into the C code to repair one room. The only two rooms with their own numbers are the huts in `src/soe_maps3d_profiles.c`.

## 2. The files

| File | Does | Explained in |
|---|---|---|
| `src/soe_maps3d.c` | the mod: gate, options, switches, camera, characters, finding lights, putting the picture together | [the mod's page](../../../docs/mods/maps3d.md) |
| `src/soe_maps3d_scene.c` | the room's cells from WRAM and VRAM | [renderer/README.md](../../../docs/renderer/README.md) |
| `src/soe_maps3d_class.c` | levels from stairs, class of each surface | [world.md](../../../docs/renderer/world.md) |
| `src/soe_maps3d_world.c` | heights, two sheets, water's extent, walls, painting | [world.md](../../../docs/renderer/world.md) |
| `src/soe_maps3d_tiles.c` | looks up the descriptions: tiles by hash, shapes by room | [tiles.md](../../../docs/3d/tiles.md) |
| `src/soe_maps3d_light.c` | sun, lights, ray-traced shadows, clouds | [light.md](../../../docs/renderer/light.md) |
| `src/soe_maps3d_relief.c` | the form inside the drawing, for the light | [light.md](../../../docs/renderer/light.md), *Relief* |
| `src/soe_maps3d_lava.c` | where lava lies, its glow and bubbles, its warmth | [light.md](../../../docs/renderer/light.md) |
| `src/soe_maps3d_terrace.c` | floors, ramps and cliffs without stairs, heights by colour, grass one can cut | [terraces.md](../../../docs/renderer/terraces.md) |
| `src/soe_maps3d_body.c` | the giant bug of `0x67` and the rocks round it, by colour | [giants.md](../../../docs/renderer/giants.md) |
| `src/soe_maps3d_props.c` | gourds, flowers, mushrooms, fire pits: drawings taken off the sheets | [props.md](../../../docs/renderer/props.md) |
| `src/soe_maps3d_panel.c` | flat pieces on a plane of their own: people, buttresses, statues, trees | [panels.md](../../../docs/renderer/panels.md) |
| `src/soe_maps3d_hall.c` | rooms stamped into one block of stone | [halls.md](../../../docs/renderer/halls.md) |
| `src/soe_maps3d_side.c` | the sides nobody painted: closes a block's net, paint round the corner, `Side` lines | [sides.md](../../../docs/renderer/sides.md) |
| `src/soe_maps3d_bones.c` | the skeleton view, for debugging: the edges of the shape without its paint | [bones.md](../../../docs/renderer/bones.md) |
| `src/soe_maps3d_smoke.c` | smoke over the fires | [smoke.md](../../../docs/renderer/smoke.md) |
| `src/soe_maps3d_water.c` | waves, mirror, bed | [water.md](../../../docs/renderer/water.md) |
| `src/soe_maps3d_weather.c` (sky, sun, kind of place per room), `src/soe_maps3d_air.c` (fog, beams, puddles), `src/soe_maps3d_snow.c` (where snow lies, prints), `src/soe_maps3d_motes.c` (rain, sparks, fireflies), `src/soe_maps3d_sand.c`, `src/soe_maps3d_fauna.c` | weather and air. For pictures: `SOE_MAPS3D_WEATHER=storm`, `SOE_MAPS3D_SUN=night`, `SOE_MAPS3D_SEED=7` | [weather.md](../../../docs/renderer/weather.md) |
| `src/soe_maps3d_raster.c`, `src/soe_maps3d_model.h` | triangles with a depth buffer, on up to eight threads | [speed.md](../../../docs/renderer/speed.md) |
| `src/soe_maps3d_interior.c`, `src/soe_maps3d_outdoor.c` | the two huts of the prototype | [renderer/README.md](../../../docs/renderer/README.md) |
| `src/soe_maps3d_tiles.inc`, `src/soe_maps3d_shapes.inc` | **generated** from the descriptions: never edit, never regenerate without all descriptions (skill `rooms-3d`) | [tiles.md](../../../docs/3d/tiles.md) |

One formula holds it together: a dot at (x, y north-south, z up) is drawn at picture row `y - z`. Raising a dot by h therefore moves it h rows back,
and flat `2d` must give the game's own picture.

## 3. Look, change, look

```sh
export SNESRECOMP_ROM=<rom>                                     # when rom.cfg does not name one
node tools/renderer/lab.mts build                               # only the mod's files: seconds
node tools/renderer/lab.mts go 57 --from <everscript>           # once per room: a save state in it
node tools/renderer/lab.mts empty 15 61@200,300                 # no door leads there, or its script leads on: teleport, only fade in
node tools/renderer/lab.mts look 06 06@400,960 57 --out before  # one sheet of several places: open the PNG
node tools/renderer/tour.mts 06 --out before                    # the room from nine places spread over it, on one sheet; --like before: the same places again
node tools/renderer/lab.mts look 06@400,960 --view shape        # the heights as bodies; --view grid: the cells; --view bones: only the edges, holes and jumps marked
```

1. Take the picture **before** the change, from the place where the fault was seen. A shared rule changes many rooms: first
   `node tools/renderer/survey.mts --save before.json` (tears and jumps of every room in 40 seconds), after it `--against before.json`.
2. A room nobody described and the general rule gets wrong (a pit, a swamp, a taller hall): a line in `src/soe_maps3d_rough.inc`
   ([world §4](../../../docs/renderer/world.md)), never a room number in C. `SOE_MAPS3D_ROUGH=<your copy of the file>` tries it without a build.
3. Change, `build`, `look` with another `--out`, compare by eye. Look at two or three other rooms as well: a shared rule changes them all.
4. Something that moves (waves, a flash) needs several frames: `--frame`, or `--script` with commands from [debugging.md](../../../docs/debugging.md) §5.

`node tools/renderer/rooms/facts.mts <room> --from <everscript>` says what a room is made of: palettes, floors, rims, currents, doors, where to look from.
To test rooms: persona `map-3d-tester`; open faults: [bugs.md](../../../docs/3d/bugs.md).

All switches are environment variables, listed in [the mod's page](../../../docs/mods/maps3d.md); the lab passes them on, e.g. `SOE_MAPS3D_LIGHT=off`.
A run leaves its log, dumps and shots in `out/renderer/lab/runs/`.

## 4. Before a commit

| Check | Good |
|---|---|
| `node tools/renderer/lab.mts flat <changed and two other rooms>` | under 1 %; more only where something moves (torches, mist). Values per room: [the mod's page](../../../docs/mods/maps3d.md), *Checks* |
| `node tools/renderer/heights.mts --compare`, then without it | only rooms you meant to change; look at their maps in [heights](../../../docs/3d/heights/README.md) and commit them. About two minutes |
| the time `look` prints | below 16.6 ms a frame, on a quiet machine. What makes it cheap, and how to compare: [speed.md](../../../docs/renderer/speed.md) |
| `node tools/renderer/lab.mts sync` | four times exit 0, about two minutes: the game does not notice the mod |
| `node tests/rooms-3d.test.mts`, `node tests/ai-context.test.mts` | exit 0 |

Then: the page of the changed part, a line in `CHANGELOG.md` when players see it, a dated row under *Checks*, the
[progress page](../../../docs/3d/progress.md). Keep the pictures, failed ones too, in `out/renderer/archive/<date>-<topic>/steps/` (the owner's
wish; never in git). Commit by path, push, then `node tools/renderer/lab.mts play` puts the program where the owner starts it:
`build/SecretOfEvermoreSNESRecomp-3d`. Leave `build/mods/preloaded/state.toml` alone: it is the owner's choice of mods.

## 5. Traps

- **A failed build leaves the old program,** and its pictures look as if the change did nothing. Read the last line of `build`.
- **`CMakeLists.txt` touched = everything compiled again,** many minutes. A new file of the mod is worth it, a rename is not.
- **Compare with a run without the mod** (`flat` does), never with the shot named `game`: it can hold our own picture.
- **Fast-forward moves animations by a frame or two.** `flat` runs without it.
- **Bridges, stairs or cabins over black** need a description, no rule: [panels.md](../../../docs/renderer/panels.md) has the recipe. At most 1024 raised pieces a room.
- **A clean net is no good room:** judge the paint too, from six places at least, and let somebody else rate it.
- **A shape asked for every dot** froze the game for a second at a room change: ask only inside its box (`Reach`).
- **What the game draws changes with its script.** A room entered by `go` can look other than in play (night, a missing gate).
- **Everything read from the game is one frame old or being rewritten** during a room change: the gate in `src/soe_maps3d.c` decides, do not weaken it.
