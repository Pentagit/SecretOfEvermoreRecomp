# What the owner wants to see

Rules from the owner's play tests and drawings (2026-12-22 and 23), in our words, with the place where each one lives. They beat every guess of
ours. A new wish gets a line here in the same commit that carries it out.

## The picture as a whole

| Rule | Where |
|---|---|
| The camera is the game's own: same place, same framing, never turned | `src/soe_maps3d.c` |
| It must feel identical to the 2D game: form, size and look of a thing are the drawing's, only with depth. Collision alone is 1:1 | [huts.md](../renderer/huts.md) |
| What stands in front **in 3D** hides a character; what covers them in the flat picture does not count | *Who hides whom* in [world.md](../renderer/world.md) |
| Nobody is cut off at the side of a hut's inside, in every hut: black that lies on the floor is no mask | `FillBehind`, `Paint` |
| Characters stay flat sprites | `src/soe_maps3d.c` |
| Imperfections are fine; a guess is better than a flat room | [decisions](../renderer/progress.md) |
| 2D stays possible, with light and water | option *Depth*, [maps3d.md](../mods/maps3d.md) |
| Fluent on the owner's Mac: widescreen, 3x, everything on | *Checks* in [maps3d.md](../mods/maps3d.md) |

## What a room is made of

| Rule | Where |
|---|---|
| Five classes: canopy above the player, solid ground, solid fixtures (water, statues, gates), decoration, painted characters | [classes.md](classes.md) |
| Foreground and background layer are a hint, never proof: the game uses them for technical reasons too | [classes.md](classes.md) |
| Taking a thing out leaves no hole: what is behind it is filled in | [shape-language.md](shape-language.md) |
| Every tile has a height and, where we know it, a form. A bush does not block light like a tree | [tiles.md](tiles.md) |
| A tree is one thing, trunk and crown together | `map-separator` |

## Walls and buildings

| Rule | Where |
|---|---|
| A walled place is two outlines: the inner one is the floor, the outer one the walls' top. Side walls are trapezoids between them, straight and whole up to their top | [shape-language.md](shape-language.md), *Rules of thumb* |
| The floor ends **behind** the southern wall, not on top of it | `lift` |
| Who stands behind a house is hidden by it, never drawn on its roof | `lift`, `deep`, `ridge` |
| Statues stand on solid blocks | `deep`, `lid` |
| A round hut is an uneven cylinder with an uneven cone on top, never a bent front; all huts of one drawing are identical | [huts.md](../renderer/huts.md) |
| Pits and wells are perfect cylinders | one ellipse for both walls |
| The street of the first scene (`0x31`, no collision): one front after the other, each with its own form. Awnings lean at 45°, the cinema has its sign, booth and doors. The cinema and the last house are the same in both years. The collision in the middle of `0x31` only traps the Boy and says nothing about shape | `0x31` `0x32` |
| The mansion's front `0x02` (the four notes of 2026-12-23): a wall with taller posts at its end and the gate between, mirrored; stairs that go round the corner; the entrance level with posts and statues; the balcony one can walk on, a wall before it | `0x02`, taken over from `0x03` |
| The boss of `0x6D` pops out and looks menacing, in several parts; the grating lies flat, clearly above the water; daylight falls through a hole as wide as the well | [props.md](../renderer/props.md) |
| In the dark wood every tree is a body and the grass at the border has volume; signs are 3D | the same |
| The hedges of the mazes are full cubes, rather higher than drawn: nobody may think one can walk through | the same |
| A castle's wall is equally high all along, with the door carved into it (`0x0F`) | `poly` of a wall in [shape-language.md](shape-language.md) |
| Pipes, tables and chairs are bodies, a slab is a cuboid | [props.md](../renderer/props.md) |
| Gourds look like the drawing, in every room | [props.md](../renderer/props.md) |
| Flowers stand up as flat cutouts over a green floor; leaves make no huge bulges | [props.md](../renderer/props.md) |
| Mushrooms, and the face in the hole, stand up as flat cutouts too | [props.md](../renderer/props.md) |
| The village lies on a hill: levels where the huts are, ramps where steps are painted, cliffs and no hills between them | [terraces.md](../renderer/terraces.md) |
| Grass one can cut is flat ground with small bumps, one per tuft; on a ramp it follows the ramp | [terraces.md](../renderer/terraces.md) |
| A cliff is a cliff: upright, flat on top, all of one room equally tall, 3 tiles in `0x5B` and the canyon `0x59` | [terraces.md](../renderer/terraces.md) |
| The volcano `0x3B`: grey rock 3 tiles high and upright, crust and lava one level; the wall at the back 4 to 5 tiles, 90° | [terraces.md](../renderer/terraces.md), *By colour* |
| Magmar's cave `0x3F`: lava and crust are one flat level, the grid of pipes lies level above it, we stand on the pipes; the pipes and Magmar have volume; the wall is 4 to 5 tiles, 90° | the same |
| Walls the game never shows from the side (the volcano) have the pattern of the north wall | [terraces.md](../renderer/terraces.md) |
| A house has no roof tiles on its side: without other information it looks the same all round | [world.md](../renderer/world.md) |
| An awning leaves no copy of itself on the floor; the side bars of a stall are level with the bar in front | `0x0A` |
| The great bug in Bugmuck (`0x67`) pops out of the map and looks stunning; its legs are hollow, one walks in them sideways and under them only north and south | [giants.md](../renderer/giants.md) |
| Bugmuck's upper level is a plateau 3 tiles above the ground; along the north wall lies a higher one nobody can walk on | [giants.md](../renderer/giants.md) |
| Small lava pools (`0x3C`) are pits, very full, with 90° edges | the same |
| The sand pits `0x59` have three levels: sand, the stone path 3 tiles above it, and a plateau nobody reaches 3 tiles above that. The arch to the acid rain is flat on top and level with the plateau | [terraces.md](../renderer/terraces.md), *Bare rock* |
| Bugmuck's mud runs out into the sand without a cliff | the same |
| The sides and the back of a cliff are 90° walls, never slopes | the same; still slopes in `0x5B` `0x69` `0x07` `0x25` |
| Cracked grey rock in the volcano is a ramp, the brown beside it a steep wall | [terraces.md](../renderer/terraces.md), *By colour* |
| One walks through the volcano's tunnels, not over them: the game says who is on which level | `kRoughPlane`, the same page |
| The gutters of `0x3D` run straight and level; where two cross, the lower one dips a little and passes below | `kRoughDip`, the same page |
| The bushes of the raptors (`0x5C`) are big round bushes; the big ferns pop out too, but make no huge bulge | [props.md](../renderer/props.md) |
| The crystals of `0x27` are huge bodies; its pits have 90° walls, and the spikes in them are only decoration | `kRoughPit`, [terraces.md](../renderer/terraces.md) |
| Most of the overworld is flat: whatever sticks out of a room's height map is a cliff or a fault | [heights/](heights/README.md) |
| Painted people and animals are flat 2D planes like the Boy, in the market too | [panels.md](../renderer/panels.md) |
| A house fills its corner up to the wall and has no holes | `0x08`, `Lends` in `src/soe_maps3d_world.c` |
| Buttresses are smooth; a statue is split into segments; a tree's crown stands a little before its trunk | `panels` in [shape-language.md](shape-language.md) |
| Rooms of act 2 are stamped into brick: stone up to the ceiling, 90° sides, mostly one depth, the hidden passage inside the wall | [halls.md](../renderer/halls.md) |
| The makers' test map `0x15` is flat; its yellow marks shine | `Sparks` in [world §4](../renderer/world.md) |
| The pyramid is a stepped pyramid with plateaus; its cracks are paint. The light yellow ground before it is flat; the tiny pyramids are real ones | `0x06`, [props.md](../renderer/props.md) |
| The arena `0x1D` has a trench with burning fire round the fighting ground, no bump; its pillars are cylinders; the heads in the front rows are flat planes | `0x1D`, panels |
| Pillars are bodies, what decorates them is a flat plane before them | `0x1C`, `0x2B`, panels |
| Walls look alike from all sides | `0x0C` |
| The ravine `0x4F` is deep and steep; the holes in `0x2F` are cuts of 90°; its dry grass stands up flat | [terraces.md](../renderer/terraces.md), [props.md](../renderer/props.md) |
| The pyramid's maze `0x55` `0x56` `0x57`: straight blocks, closed at the back, all walls connected; the gallery is a plateau one tile deep with pillars on it; spikes stand on the walls; a sarcophagus is a cuboid; statues are flat planes on cuboid sockets, away from the wall; urns are round | *Rooms of exact pieces* in [panels.md](../renderer/panels.md) |
| The temple `0x2B` is made of plain cuboids. The halls inside should be too: their columns and chasms are done, the rest is still open | the same |

## Light

| Rule | Where |
|---|---|
| Fire pits, hearths and hut windows shine | `shines` in [tiles.md](tiles.md) |
| Light falls down stairs and ledges, not up them | [light.md](../renderer/light.md) |
| A glowing Boy throws no shadow in his own light, and his outline shines | [light.md](../renderer/light.md) |
| The green act 4 weapons shine; the flash at 100 % stamina does not | [light.md](../renderer/light.md) |
| Painted shadows go, real ones take their place | `shade` in [tiles.md](tiles.md) |
| A window is the brightest light in its room, with visible rays, and not white-hot itself | `Beam` in [light.md](../renderer/light.md) |
| Stained glass and openings to the outside are lights with rays; green torches are lights; pennants are none | [light.md](../renderer/light.md) |
| Displays and monitors are lights while they are on; laser gates and lamps too; a heater is a large, intense one; a vent has a light under it | `Shine` in [light.md](../renderer/light.md) |
| Rays through stained glass have the glass's colours | *Stained glass*, the same |
| A lifting beam is more than a white shape, and is no part of the background | *The lifting beams* in [light.md](../renderer/light.md) |
| Flags, armour and lamps stand apart from the wall, all over act 3 | `Card` in [props.md](../renderer/props.md) |
| The giant pipes one crawls through are 3D models, pipes on walls are round | `Tube`, the same |
| No weird shadows in a window's rays: soft, no blocks or stripes | `SeesWindow` in [light.md](../renderer/light.md) |
| Fires smoke, as a simulation | [smoke.md](../renderer/smoke.md) |
| Around a stove it is bright, not dark; no blocky shadows from a stump or at a hut's door | [light.md](../renderer/light.md) |
| The cinema glows | [light.md](../renderer/light.md) |
| Lava glows and bubbles | *Lava* in [light.md](../renderer/light.md) |
| A lava pit is a strong warm light | `M3dLavaLamps`, the same |
| No blocky ghost shadows: soft edges, seen best with the Boy's lamp | `Soften`, the same |
| Shadows fall right close to a light too: it burns where its flame is drawn | [light.md](../renderer/light.md) |
| Outdoors: no light without a source, no rays on sand or water. Clouds have soft shadows that drift over the ground | *Clouds* in [light.md](../renderer/light.md) |
| Weather (cloud shadows, states of the sun, rain, snow, thunder) and surroundings (swamp and bog air, fog, fireflies, ants, bugs, machines, sandstorm, god rays through the canopy), each with a switch (2026-12-24) | [weather.md](../renderer/weather.md) |
| Snow lies only where it can stay: not on walls, not at anything that burns or smokes, but on top of palms; everybody leaves footprints in it (2026-12-25) | *Snow that lies* in [weather.md](../renderer/weather.md) |
| The picture must not look flat (2026-12-25) | *Relief* in [light.md](../renderer/light.md) |
| Sand is a simulation too | *Sand* in [weather.md](../renderer/weather.md) |
| The teleporter's animation glows | *Where the lights are* in [light.md](../renderer/light.md) |
| The Oglin tunnel `0x4B` is lit by a real lamp, at least as far as the game's bright circle and a little more | the same |

## Water

| Rule | Where |
|---|---|
| Calm, idyllic, never twitching; a sea is one surface, not cut by tiles | [water.md](../renderer/water.md) |
| Ripples only where something touches it; water below a rim stays still | [water.md](../renderer/water.md) |
| It mirrors characters and buildings, and ripples break the mirror image | [water.md](../renderer/water.md) |
| Bugmuck's tar is a liquid too, though black and still | [giants.md](../renderer/giants.md) |
| Light plays on it. It must not look lame: no dots in rows, each water its own character (2026-12-24) | [water.md](../renderer/water.md) |
| Who stands in water stands a little below its surface, and the mirror image shows nothing of what is under water | [water.md](../renderer/water.md) |
| In the pipes it rushes as fast as it carries the Boy | [water.md](../renderer/water.md), *A current streams* |

## How we work

| Rule | Where |
|---|---|
| Keep a picture of every step, faults too | `out/renderer/archive/`, never in git |
| After each pushed batch the owner's program is renewed: `build/SecretOfEvermoreSNESRecomp-3d` | `lab.mts play` |
| The owner's own test runs with this mod and widescreen only | `build/mods/preloaded/state.toml`, theirs |
