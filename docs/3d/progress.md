# 3D maps: progress

The one page that says where the 3D work stands. What and why: [README.md](README.md). Updated with every batch; last on 2026-12-25.

**Goal:** Secret of Evermore looks as it always did, but its rooms have depth, light and water. The camera stays the game's own, characters
stay flat sprites, and the game notices nothing of it. Imperfections are fine; a room that looks worse than in 2D is not.

## Where it stands

| Part | State | Page |
|---|---|---|
| Every room in 3D by a general rule and a line per room where it fails | 123 of 127 rooms; shapes are guesses. `0x50` `0x53` `0x61` `0x6A` stay flat: single pictures without a floor to build on | [world](../renderer/world.md) |
| Rooms described by agents and by hand | 40 of 127 tell their things; 45 their space | below |
| Light: flames, glowing and bubbling lava, spells, windows, act 4 weapons; ray-traced shadows | works | [light](../renderer/light.md) |
| Shadows of clouds outdoors | works | [light](../renderer/light.md) |
| Weather, sun, fog, sunbeams, sand, small animals | works, without sound | [weather](../renderer/weather.md) |
| Terraces: levels, ramps, equally tall cliffs, walkways and pipes one passes under | `0x07` `0x25` `0x3B` `0x3D` `0x3F` `0x59` `0x5B` `0x65` `0x67` `0x69` | [terraces](../renderer/terraces.md) |
| A giant one walks through, tar as a liquid | `0x67` | [giants](../renderer/giants.md) |
| Gourds, raptor bushes, crystals, flowers, mushrooms and fire pits stand on their own, in every room | works | [props](../renderer/props.md) |
| Painted people flat like the Boy; statues, buttresses and trees from flat pieces; temples and mazes from exact blocks | people in every room; the rest in `0x08` `0x1C` `0x1D`; blocks in `0x2A` `0x2B` `0x2C` `0x55` `0x56` `0x57`; bridges and platforms over a dark depth in `0x16` `0x17` `0x1A` `0x48` | [panels](../renderer/panels.md) |
| Halls, caves, castles and stations stamped into stone | 38 rooms | [halls](../renderer/halls.md) |
| Skeleton view for debugging: the edges of a room instead of its paint | works, key 1 | [bones](../renderer/bones.md) |
| Smoke over fire pits and hearths, simulated | works | [smoke](../renderer/smoke.md) |
| Living water: waves, mirror images, shores | works where water is described | [water](../renderer/water.md) |
| Painted shadows replaced by real ones | in `0x0A` `0x0C` `0x3E`; everywhere else both show | [tiles](tiles.md) |
| Height maps of all rooms, and the spots that look wrong in them | 123 rooms, `tools/renderer/heights.mts` | [heights](heights/README.md) |
| Speed at 3x, the owner's settings | about half the time of 2026-12-24 (eight rooms, median 48 %) | [speed](../renderer/speed.md), [checks](../mods/maps3d.md) |
| Every room judged beside the game's own picture | 122 rooms: none is a 5, 8 a 4, 63 a 3, 50 a 2, one a 1. 69 were repaired once more after that | [judged](judged.md) |
| Seen by us | still pictures from headless runs only; the owner plays it in a window | |

## Start here

The owner's five notes of 2026-12-23 and those of 2026-12-24 are done: Magmar's pipes, awnings, level counters, stone on the sides of houses, tar, and
the bug of `0x67`. **Left of them:** short dark lines beside the doors of the houses in `0x0A` (around 700,480). They show only with light on, and not from every place of
the camera; neither the shape tables nor the light of `a6dd5a9` cause them. Thin slits in the paving beside a house's left wall were not found again.

**Not every room is good yet.** [judged.md](judged.md) has the rating of every room of 2026-12-25, what is left in it and what to do next: start there. Older and finer grained: the *Ratings* below and [bugs.md](bugs.md).
Quick ones from the last testers, a line each and not tried yet: a second `Flat` line in `0x66` (bug 146), a `Tree` line in `0x4F` (144), the clean sample for the walls of `0x51` (145). Larger ones that want a description: the ship in
`0x68` (130), the eastern stairwell of `0x0D` (34 44), the round huts of `0x51`. Seen on the sheets by the repairer and not in the list yet: strong fog in `0x21` `0x37` `0x40` `0x44` `0x45` `0x48` `0x49` `0x1A` hides
much of the room since the weather came; since 2026-12-25 it is a third thinner, the owner has not said yet whether that is right. Largest cause: blocked ground gets its height tile by tile from its
paint (15 16 36 44 62 63 65 68). Where a room has cliffs, lines for terraces cure it, as in `0x07` and `0x69`. Second cause: a tall thing (pillar, statue, column) gets several heights
on one sheet and buckles (33 42 44 45 49 54). In tall or wide rooms the camera still moves at frame 130: use `--frame 300` in `0x37`, 420 in the east of `0x2D`.

## Net of all rooms

`node tools/renderer/survey.mts` measures the whole net of every room at once ([bones.md](../renderer/bones.md)). 2026-12-24, 123 rooms:

| | Tears | Jumps | Cells with a jump of 24 px or more |
|---|---|---|---|
| before halls became closed bodies ([sides.md](../renderer/sides.md)) | 51,352 | 571,360 | 26,748 |
| after, with 18 more rooms as halls | 7,478 | 451,191 | 23,931 |
| after the seven worst of the rest: `0x16` `0x17` `0x1A` `0x27` `0x28` `0x48` `0x49` | 7,493 | 288,281 | 16,856 |
| 2026-12-25, after the seams ([bones.md](../renderer/bones.md)) and two rounds through the rooms | 265 | 247,705 | 15,094 |

**The 265 tears left** lie in four rooms: `0x3B` 141, `0x59` 94, `0x3F` 21, `0x67` 9. A jump is no fault by itself: every wall and every cliff is one.

The halls alone: 30,503 tears became 1,588 and 74,095 jumps 11,482. **Most jumps on 2026-12-24:** `0x7C` 21,500, `0x3C` 18,308, `0x0D` 10,365, `0x62` 9,593, `0x70` 8,068, `0x22` 8,032, `0x69` 7,953, `0x7B` 7,728,
`0x37` 7,409, `0x4E` 6,758. **Most tears:** `0x3B` 1,808, `0x67` 1,049, `0x59` 1,013, `0x3F` 748, `0x27` 412. (The 170,927 jumps in the message of commit 4586a41 are wrong:
they were counted while an experiment hid the smears.)

## Next, in this order

The owner's thirteen notes of the second evening list of 2026-12-24 are done: boss, wood, slab, signs, hedges, pennants, windows, green torches, the castle's walls, stained glass, pipes, openings, table and
chairs. **Left of them:** the wood of purple trees in `0x76` tears; in `0x6D` the hole in the ceiling itself is never in view, only its light is. `Tube` lines should cure bug 39 (`0x12`) the same way.

**The owner's third list of 2026-12-24 (acts 3 and 4 "are not very polished yet") is done:** lamps, displays, laser gates, heaters and vents are lights, windows have rays, flags and armour stand before the wall, giant
pipes and wall pipes are round, the lift's platform is a step higher, the lifting beams stand free, the acid glows. **Left of it:** the vents' painted glow, for a bump map; the small screens of `0x54`; the staircase in
`0x54` shows a planter's paint on the sides of its walls; `0x6F` could not be seen, one leaves it at once, so it has no windows yet.

**Asked by the owner on 2026-12-24, still open:** the halls inside the temple (`0x24` `0x28` `0x29` `0x2D`; `0x2A` and `0x2C` are done) as plain cuboids like its outside, which also holds the bugs 86 and 88 to 95 (the chasms are done); a root bank among ferns that bulges too much (room not found yet: one of `0x38` `0x41` `0x5B` `0x5C` `0x25` `0x26` `0x36`); the legs of the bug in `0x67`, and who walks beneath them still pops up at times; the mouth of the arch in
`0x59` at 700,250; upright sides also in `0x5B` `0x69` `0x07` `0x25`. Then the suspicious [height maps](heights/README.md): `0x06` `0x0D` `0x19` `0x1D` `0x28` `0x69` `0x76`.

1. The next batches by how many tiles they explain: `6f 17 79`, then `5d 07 64`. With them 40 rooms cover 90 % of all cells of the game.
2. Space for the rooms that have only their things: `0x04` `0x25` `0x36` `0x3F` `0x4A` `0x51` `0x5C` `0x77`.
3. The faults below.

Asked by the owner on 2026-12-23: **bump maps for tiles.** Since 2026-12-25 there is a first form of it for the whole picture ([light.md](../renderer/light.md), *Relief*); per tile and class it is still open. Possible without new art. `Rays` in `src/soe_maps3d_light.c` has a surface normal per game
pixel (from the 3D shape); a relief per tile would tilt it before the lights are summed, as the water's waves do already. The relief comes at runtime from
the tile's own brightness (dark joints low, bright faces high) and is kept per graphic. Traps: painted light is no relief (a tile drawn with
a shadow would be lit twice), dithering must be smoothed first, leaves need less than stone. Strength per class; an option.

Ideas without a date: a glow per spell element, light as a shader on the GPU
([light](../renderer/light.md)).

## Rooms

*Things* = the five classes are separated. *Space* = floors, walls and roofs are described. *Judged* = the judge's three scores for
the separation (classes, things, plate; [pipeline.md](pipeline.md)). All of them were looked at in the game except where it says so.

| Room | Things | Space | Judged | Note |
|---|---|---|---|---|
| `0x01` swamp hut | ✅ | ✅ | – | most painted shadows lie on water and stay |
| `0x02` the mansion's front, years before | ✅ | ✅ | – | the same house as `0x03`, 128 px further east; gate shut |
| `0x03` the mansion's front | ✅ | ✅ | – | |
| `0x04` Crustacia's fire pit | ✅ | – | 5 4 4 | its bay is living water; hard edges at the cliff foot behind the east crowns |
| `0x06` outside the pyramid | ✅ | ✅ | – | stepped pyramid with plateaus; its cracks are paint |
| `0x08` `0x0B` `0x1C` `0x1D` `0x1E` Nobilia | ✅ | ✅ | – | `0x08`: the opening in the square's right wall has ragged edges |
| `0x0A` the market | ✅ | ✅ | 4 4 4 | passed in the second round; small stains at 48,1084 and 96,944 |
| `0x0C` the inn | ✅ | ✅ | 5 4 4 | a dark square above the jug |
| `0x16` `0x17` inside Bugmuck; `0x1A` below the Chessboard; `0x48` the Metroplex tunnels | – | ✅ | – | written by a program each: pieces over a dark depth |
| `0x20` the forest clearing | ✅ | ✅ | – | |
| `0x23` the dark cellar | ✅ | ✅ | – | |
| `0x25` the village | ✅ | – | 4 4 4 | its huts are bodies; second round; 73 cells where the ground still differs from the picture; terraces |
| `0x2A` the shrines and fire wells | – | ✅ | – | exact blocks |
| `0x2B` the temple of act 2, outside | – | ✅ | – | exact blocks |
| `0x0F` | ✅ | ✅ | – | the castle's hall from exact walls; the rubble in the south-west lies flat |
| `0x2C` | ✅ | ✅ | 4 4 4 | exact blocks; its shafts stay dark patches in the floor |
| `0x11` `0x78` the two throne halls | – | ✅ | – | one plan, by hand: entry 0, hall 42, landings 78, gallery 152. `0x11` was seen from its scene's place only |
| `0x39` courtyard and clock tower | – | ✅ | – | by hand; the Boy climbs behind the tower's windows, the camera goes with him |
| `0x31` the street of the first scene | ✅ | ✅ | – | by hand after the owner's notes: awnings at 45° with their striped side panels, leaning roofs, dormers, the cinema. Until 2026-12-24 the game showed it flat: a description was dropped where BG1 scrolls by itself (the bushes). Left: the cinema's west edge is smeared towards the alley |
| `0x32` the same street later | ✅ | ✅ | – | by hand: fence, heap, meters, hydrant, dustbins; the cinema glows |
| `0x34` Strong Heart's hut, inside | ✅ | ✅ | – | |
| `0x36` | ✅ | – | 4 4 4 | |
| `0x3A` the arena | – | ✅ | – | by hand after the owner's drawing |
| `0x3E` the pipe caves | ✅ | ✅ | – | some shadows keep a jagged edge that is painted on BG1 |
| `0x3F` | ✅ | – | 5 4 3 | lava behind the machine stays bright beside the dark bed |
| `0x44` the dark machine hall | ✅ | ✅ | – | |
| `0x4A` | ✅ | – | 5 5 4 | shadows of the removed nozzles start with a hard edge |
| `0x4C` before the temple | ✅ | ✅ | 5 4 4 | by hand after the owner's drawing |
| `0x4D` the palace | ✅ | ✅ | – | the town below the terrace is a painting on the wall; dark frame around the throne in `2d` |
| `0x51` a hut | ✅ | – | – | described for the light only |
| `0x52` the volcano's top | ✅ | ✅ | – | the peaks throw square shadows on the sky and the mist |
| `0x55` `0x56` `0x57` inside the pyramid | ✅ | ✅ | – | exact blocks, closed at the back; `0x57` by its whole map |
| `0x58` the pyramid's hall | ✅ | ✅ | – | |
| `0x5A` ledge over the river | ✅ | ✅ | – | |
| `0x5C` | ✅ | – | 5 4 4 | |
| `0x6C` the forest crossing | ✅ | ✅ | – | |
| `0x70` ramparts of Ivor Tower | ✅ | ✅ | – | its painted shadows are on BG1, which the game cannot swap |
| `0x77` | ✅ | – | 5 3 4 | on the limit; judged before covered dots were kept, the painted monster is whole since |

`node tools/renderer/rooms/rooms.mts status` prints the same from the files.

## Ratings

By the tester ([how](../../.agents/agents/map-3d-tester.md)): *net* is the [skeleton](../renderer/bones.md), *look* the painted room; 5 nothing to do, 3 faults one sees while playing, 1 worse than 2D.
The numbers are those of the worst place looked at.

**Newer and for every room: [judged.md](judged.md).** The table here is the testers' of 2026-12-24.

**70 of 127 rooms are rated.** Look: 5 or 4 in 12, 3 in 41, 2 in 17. 7 were repaired after their rating or never had one; their row holds the survey's numbers for the whole
room, and nobody but the repairer has judged them. Not rated: `0x02` `0x03` `0x1D` `0x1F` `0x30` `0x32` `0x3C` `0x41` `0x4A` `0x4B` `0x4D` `0x53` `0x54` `0x55` `0x56`
`0x57` `0x58` `0x59` `0x5A` `0x5B` `0x5C` `0x5D` `0x5E` `0x5F` `0x60` `0x62` `0x63` `0x64` `0x65` `0x67`
`0x6A` `0x6C` `0x6D` `0x6E` `0x6F` `0x70` `0x71` `0x72` `0x73` `0x74` `0x75` `0x76` `0x77` `0x78` `0x79`
`0x7A` `0x7B` `0x7C` `0x7D` `0x7E`.

| Room | Date | Places | Holes | Tears | Jumps, highest | Net | Look | Open bugs, why |
|---|---|---|---|---|---|---|---|---|
| `0x00` | 2026-12-24 | – | – | – | – | 2 | 3 | 35: the pipes and side walls end in the air, black wedges beside every stairwell |
| `0x01` | 2026-12-24 | 11 | 0 | 0 | 290, 38 (-28,564) | 4 | 3 | 13 57 132: the lamp shines through the hut's floor; shadows in steps; a dark bar along the map's border |
| `0x04` | 2026-12-24 | 9 | 0 | 0 | 150, 23 (296,128) | 4 | 3 | 13 17: crowns throw shadows with straight edges, blue bar in the bay |
| `0x05` | 2026-12-24 | 12 | 0 | 0 | 1399, 54 (320,-80) | 3 | 3 | 12 13 15: squares of sand over the leaves, slit in the cliff's rim, long shadows of tufts |
| `0x06` | 2026-12-24 | 12 | 0 (150 at the rim) | 0 | 1463, 132 (512,280) | 3 | 2 | 12 13 17: leaves pulled into fans at the eastern border, pieces of rock in the pit in the south-east, black plank shadows. The pyramid's own steps are meant |
| `0x07` | 2026-12-24 | 12 | 0 | 0 | 567, 45 (200,48) | 3 | 3 | 15 17 57: hidden drop below the rope, garbled strip in the river, rock in slabs |
| `0x08` | 2026-12-24 | 12 | 0 | 0 | 1472, 79 (-72,300) | 3 | 3 | 28 133: torn gate in the eastern wall, the Boy loses his legs in it; at the southern exit he is below the picture |
| `0x09` | 2026-12-24 | 12 | 0 | 0 | 331, 49 (228,156) | 3 | 4 | one view, the scene holds the camera; steps before the hall jump (228,156) |
| `0x0A` | 2026-12-24 | 12 | 0 | 0 | 965, 90 (820,28) | 3 | 3 | 28 31 32 133: gate in the western wall smeared, the ground beside it 90 too high; southern exit below the picture |
| `0x0B` | 2026-12-24 | 12 | 0 | 0 | 2067, 112 (988,76) | 3 | 3 | 134 135: sides of both porches pulled into streaks, straight lines across the pools, a square shadow without a cause at 1050,230 |
| `0x0C` | 2026-12-24 | 12 | 0 | 0 | 1004, 44 (32,16) | 3 | 3 | 32 135: barrel towers lean, sides of the northern partitions are streaks, a lip behind every northern wall |
| `0x0D` | 2026-12-24 | 12 | 0 | 0 | 2120, 96 (352,444) | 2 | 2 | 2 34 44: eastern row of pillars hangs in folds, floor beside it 12 to 16 off (528,364), dark rectangles lie on the floor; the scene holds the camera |
| `0x0E` | 2026-12-24 | 10 | 0 | 0 | 2130, 118 (180,20) | 3 | 3 | 34 36 37: jumps of 118 above the western stairs (180,20), candlesticks lean, the lit black in the south shows steps |
| `0x0F` | 2026-12-24 | 12 | 0 | 0 | 1779, 78 (172,-96) | 3 | 3 | 44 90 135: sides of the pillared walls jump by 64 (160,476; 676,520), black wedge in every archway where 2D shows the floor behind |
| `0x10` | 2026-12-24 | 7 | 0 | 0 | 2240, 132 (132,236) | 3 | 3 | 56: western curtain in zigzags, its lower edge jumps; the text box stays open |
| `0x11` | 2026-12-24 | 11 | 0 | 0 | 1700, 112 (112,496) | 3 | 3 | 37 44: only the hall can be seen (the scene holds the camera); red fans beside both flights (112,496), candlesticks bend, landings 14 off beside the stairs (132,464; 296,464) |
| `0x12` | 2026-12-24 | 12 | 7 (153 at the rim) | 349 (1040,644) | 0, 0 | 2 | 3 | 136: the net is open at nearly every corner of a block, thin black slits there; a black band between pipe and southern wall |
| `0x13` | 2026-12-24 | 8 | 0 | 0 | 2457, 75 (36,180) | 3 | 2 | 15 19 20: the bridge's beams bend and its stones curl into the air, rock in the east pulled into fans |
| `0x14` | 2026-12-24 | 12 | 0 (1252 at the rim) | 0 | 5064, 108 (108,176) | 2 | 2 | 40 44: walls beside the throne stairs hang in folds, the globe is a smear with a red lid behind it (268,176), stairwell rims jump |
| `0x15` | 2026-12-24 | 12 | 0 | 0 | 0, 0 | 5 | 5 | nothing |
| `0x16` | 2026-12-24 | net only | – | 0 | 2271, 90 | – | – | **rate again:** was 2 2. Repaired since: bridges level over black, arches hang, teeth stand. Left: jumps at the gate and the claws |
| `0x17` | 2026-12-24 | net only | – | 0 | 0, 0 | – | – | **rate again:** was 2 2. Repaired since: all of it exact pieces |
| `0x18` | 2026-12-24 | 10 | 0 (4 at the rim) | 0 | 2562, 83 (16,176) | 3 | 3 | 2: the creature stands well; its wings and the dark ledges behind jump by 83 (16,176), dark squares in the web floor |
| `0x19` | 2026-12-24 | 12 | 0 | 0 | 448, 72 (1196,464) | 3 | 3 | 4 11: hedges and chess board clean; the Boy beside a hedge is cut to a strip (400,624), underside of the western bridge and the eastern ruins torn (72) |
| `0x1A` | 2026-12-24 | net only | – | 0 | 96, 222 | – | – | **rate again:** was 2 2. Repaired since: built from its landings and flights |
| `0x1B` | 2026-12-24 | 12 | 0 | 0 | 256, 48 (500,204) | 3 | 3 | 48 52: seven black bars beyond the western border, visible from 156,428 to 116,696; pebbles of every stump stand up like wings (35) |
| `0x1C` | 2026-12-24 | 12 | 0 | 0 | 1455, 121 (1032,256) | 3 | 3 | 29 49: the northern gate jumps by 68 and its floor is 128 off (480 to 540,0), hidden behind the pillars; the lamp's light on the pool is cut at an upright line; capital at 911,202 fans out |
| `0x1E` | 2026-12-24 | 7 | 0 | 0 | 1036, 68 (32,80) | 3 | 3 | 128: western and eastern side walls jump by 68 (32,80), the dresser rows there are smeared; candle light and the lamp's shadows good |
| `0x20` | 2026-12-24 | 9 | 0 | 0 | 2007, 48 (388,0) | 3 | 4 | 57: the path runs in a trench, its rim jumps by 10 to 24 all round; the path starts again at 421,185; a foe's light and the lamp good |
| `0x21` | 2026-12-24 | 8 | 0 | 0 | 851, 82 (208,272) | 3 | 2 | 57 137: the white waterfall of 2D is gone, only ragged squares are left of it; a dark line through the lake; rock jumps by 82 (208,272) |
| `0x22` | 2026-12-24 | 12 | 160 (9632 at the rim) | 0 | 4022, 112 (624,288) | 3 | 3 | 133: trees and the grass along the paths stand well (jumps 25 to 61, the maze's wood); at the northern exit 442,8 only the Boy's boots are left in the picture; wood of the next part ends in upright cut edges (712,200). The black bars between the parts are in 2D too |
| `0x23` | 2026-12-24 | 12 | 0 (1 at the rim) | 0 | 1279, 92 (48,240) | 3 | 3 | 4 51: jumps up to 92 beside the western cell (48,240) and 68 at the northern niches; the Boy at 300,500 is a thin strip; torch light very good |
| `0x24` | 2026-12-24 | 12 | 800 (1065 at the rim) | 637 (624,992) | 147, 85 (1140,732) | 2 | 3 | 44 86 90 136: the net is torn along nearly every pillar and block (637 tears), 800 dots of holes inside at 1128,526; black wedges beside blocks (440,1110); light good |
| `0x25` | 2026-12-24 | 12 | 0 | 0 | 790, 53 (636,596) | 3 | 3 | 3 12: palm crowns bent over and smeared (red spikes, 53 at 636,596); the ground beside the terrace edge 24 to 28 off (384,384; 636,512); fires and the lamp's shadows good |
| `0x26` | 2026-12-24 | 5 | 0 | 0 | 1620, 33 (292,36) | 3 | 3 | 138: a square piece of the leaves is missing beside the southern gourd, the dog is cut there (170,250); rims of the gourds jump a little |
| `0x27` | 2026-12-24 | net only | – | 412 | 572, 46 | – | – | **rate again:** was 2 3. Repaired since: the wood is one bank, the ribs lie flat. Left: 139, the rims of the pits |
| `0x28` | 2026-12-24 | net only | – | 10 | 294, 112 | – | – | **rate again:** never rated. A hall now, its pillars whole |
| `0x29` | 2026-12-24 | 12 | 914 (8347 at the rim) | 3428 (108,0) | 802, 56 (108,-96) | 2 | 3 | 92 136: the chasm's sides and both side walls are open (3428 tears, 914 dots of holes inside from 338,82, a black gap across the whole hall before the parapet at 290); lamps' niches bend; halls in the south good |
| `0x2A` | 2026-12-24 | 12 | 18 (124 at the rim) | 0 | 1540, 108 (444,492) | 2 | 3 | 4 40: holes in the net at the foot of the southern gate (576,548, 18 dots); walls round the middle room jump by 108 (444,492; 796,492), partly hidden; the Boy behind a pillar at 576,548 is a strip, 2D shows him whole; fire bowls and columns very good |
| `0x2B` | 2026-12-24 | 12 | 0 | 0 | 1358, 174 (156,-96) | 3 | 3 | 7 15 90 133: sheets of leaves at the western and eastern borders jump by 82 (1108,496), a black strip stands beside the great plinth (828,-96 to 200); at the northern and southern exits the Boy leaves the picture |
| `0x2C` | 2026-12-24 | 9 | 0 | 0 | 683, 26 (48,80) | 3 | 4 | great columns and their light very good; the side walls' edges jump by 26 (48,80) |
| `0x2D` | 2026-12-24 | 12 | 326 (615 at the rim) | 1043 (48,160) | 100, 52 (1684,508) | 2 | 3 | 90 92 94 136: walls and pillars torn at nearly every corner (1043 tears), holes at 1672,510, 54,398 and 1208,112; light in the halls good |
| `0x2E` | 2026-12-24 | 8 | 0 | 0 | 4015, 73 (16,108) | 3 | 2 | 15 60: brown boards are pulled out of the western wall and black teeth lie along the southern rim (73 at 16,108); a long shadow right of the ember bed has no thing that casts it |
| `0x2F` | 2026-12-24 | 12 | 27 (47 at the rim) | 187 (428,388) | 862, 50 (608,48) | 2 | 2 | 139 142 18 52: dark bands lie across the whole flat sand, light and lamp are cut by them (236,568); the southern rim of every dug hole is torn (189), 27 dots of holes; the river's rings |
| `0x31` | 2026-12-24 | 12 | 178 (11424 at the rim) | 0 | 557, 107 (152,0) | 3 | 4 | house sides jump by 71 to 107 (956,0; 152,0), a bright torn stripe between the last house and the cinema (670,60); the cinema and the fronts very good |
| `0x33` | 2026-12-24 | 5 | 0 | 0 | 854, 32 (308,20) | 3 | 4 | the hut and clearing are clean; only the dark leaves at the north-eastern corner jump by 32 (308,20) |
| `0x34` | 2026-12-24 | 8 | 0 | 0 | 0, 0 | 5 | 4 | 133: a clean room, the light from the window very good; at the southern exit (146,286) only the Boy's hair is in the picture |
| `0x35` | 2026-12-24 | 12 | 0 | 0 | 1530, 64 (400,48) | 3 | 4 | 15 133: rock walls' ends and tops jump by up to 64 (400,48), black teeth in the wall at 524,292; fires, gourds and lamp very good; at the southern exits only the Boy's hair is seen |
| `0x36` | 2026-12-24 | 7 | 0 | 0 | 1177, 72 (256,284) | 3 | 3 | 6 7 140: a deep slit in the flat clay (256,284: 72), leaves at the south-eastern border smeared, stripes under the flowers; the lamp's shadow of the well good |
| `0x37` | 2026-12-24 | 12 | 0 | 0 | 1347, 78 (128,1776) | 3 | 2 | 65 66 67: ropes, posts and plank rims are red fans up to 78 (128,1776; 216,1152), black splinters across the platforms, the sky in squares; the sky has shadows |
| `0x38` | 2026-12-24 | 12 | 13 (4821 at the rim) | 0 | 773, 35 (1020,255) | 3 | 4 | leaves along the borders jump by 34 (736,1180), 13 dots of holes in the leaves at the western rim (42,706); paths, flowers and gourds good |
| `0x39` | 2026-12-24 | 12 | 0 (1757 at the rim) | 0 | 1226, 96 (4,348) | 3 | 3 | 135 40: the western walls are pulled into purple streaks (96 at 4,348), the floor beside the wooden bridge is 40 to 50 off (512,448; 528,468); the yard, the well and the tower good |
| `0x3A` | 2026-12-24 | 10 | 0 | 0 | 1182, 44 (16,128) | 3 | 3 | 15 141: the wooden side walls are pulled sideways and jump by 44 (16,128), a pale upright wedge stands in the north-western corner (56,130), a white slit behind the well (392,110) |
| `0x3B` | 2026-12-24 | 12 | 581 (776 at the rim) | 1664 (432,320) | 101, 80 (348,-96) | 2 | 2 | 143: the walls of all plateaus are open (1664 tears, 581 dots of holes inside from 852,1012), orange splinters and black gaps along the rims (720,390; 520,900), the ground beside the plateaus 48 off in places (928,56; 636,256) |
| `0x3D` | 2026-12-24 | 8 | 15 (330 at the rim) | 86 (464,392) | 1939, 47 (1120,68) | 2 | 3 | 136: small tears in the pipes' rims and crossings (86 from 516,668), 15 dots of holes; pipes, water and the lamp in the water good; the current carries the Boy, five places seen |
| `0x3E` | 2026-12-24 | 12 | 0 | 0 | 2303, 47 (568,56) | 3 | 3 | 107 113: rock walls' ends jump by 47 (568,56; 152,4), the floor along the northern wall 18 to 21 off (724,48; 1500,240), black corners behind the pipe's fall (about 1468,300 and 1116,270) |
| `0x3F` | 2026-12-24 | 10 | 240 (442 at the rim) | 1103 (112,4) | 123, 184 (176,-64) | 2 | 3 | 136: the crossings of the pipes are open, orange slits between them at 100 to 260,370 (stand at 220,356), 240 dots of holes inside, 1103 tears; Magmar, the lava and the grid stand well |
| `0x40` | 2026-12-24 | 10 | 0 (2 at the rim) | 0 | 920, 62 (92,460) | 3 | 2 | 15 17 64: rock south of the lake is pulled into fans of 62 (92,460), pieces of rock and water lie flat on the slopes (about 277,480), a dark blue bar across the water (about 370,350); reflections and the lamp on the water very good |
| `0x42` | 2026-12-24 | 12 | 1236 (1580 at the rim) | 764 (80,64) | 784, 32 (-92,172) | 2 | 2 | 115 136: 1236 dots of holes inside from 196,464, black boards and wedges beside every machine, 764 tears; the light of the coils good |
| `0x43` | 2026-12-24 | 10 | 149 (438 at the rim) | 486 (448,0) | 196, 48 (772,124) | 2 | 3 | 115 136: consoles and pipes torn (486 tears), 149 dots of holes, black boards beside the consoles (300,220); the beam, screens and lamp very good |
| `0x44` | 2026-12-24 | 12 | 108 | 1512 (16,352) | 834, 72 (256,656) | 2 | 2 | 94 115 118: fences and pipes torn (1512 tears), the southern grating stands up as fans of 72 (256,656), the Boy vanishes behind the tree's box at 328,688; the beam of light good |
| `0x45` | 2026-12-24 | 12 | 740 (1553 at the rim) | 1024 (48,44) | 490, 48 (-92,172) | 2 | 2 | 94 136: a black gap lies right across the head of the stairs (190,250; seen from 152,208), 740 dots of holes, stair rails torn (1024 tears), black wedges beside walls |
| `0x46` | 2026-12-24 | 12 | 260 (478 at the rim) | 1300 (448,448) | 0, 0 | 2 | 3 | 136: the scene holds the camera, one view: every pipe and console torn (1300 tears), 260 dots of holes in the corners; light and screens good |
| `0x47` | 2026-12-24 | 12 | 53 (347 at the rim) | 684 (432,64) | 0, 0 | 2 | 3 | 94 136: side walls and the frame of the beam torn (684 tears), 53 dots of holes in the corners, dark as in 2D; seats and the lamp's shadows good |
| `0x48` | 2026-12-24 | net only | – | 0 | 0, 0 | – | – | **rate again:** was 2 2. Repaired since: sixteen equal cabins on legs, the ground far below |
| `0x49` | 2026-12-24 | net only | – | 5 | 523, 112 | – | – | **rate again:** never rated. One level floor, only the machines, their pipes and the lifting beam stand |
| `0x4C` | 2026-12-24 | 11 | 0 | 0 | 2051, 94 (348,4) | 3 | 3 | 15 141: the wooden side walls of both corners have jagged black slits where they meet the wall (90,120; 270,170), the arch behind the gate jumps by 72 to 94 (148,32); statues, guards and light very good |
| `0x4E` | 2026-12-24 | 12 | 0 | 0 | 1953, 94 (-60,1596) | 4 | 4 | 94: walls, buttresses, pennants and light very good; the walls' feet show small teeth and jump by up to 20 |
| `0x4F` | 2026-12-24 | 12 | 0 | 0 | 2610, 74 (232,152) | 3 | 3 | 6 15 144: the tree becomes a box with a slab of ground on its crown as soon as one stands north of it; saw teeth of black and pale stone along the near edge of the ravine; blue flowers thin stalks. Cave mouths, urns, stumps, the ravine wall, water and lamps very good; the edges and exits were not walked |
| `0x50` | 2026-12-24 | 1 | – | – | – | 5 | 5 | nothing: a sky, flat as wanted, the game's own picture is shown |
| `0x51` | 2026-12-24 | 6 (all show one hut) | 135 | 44 (696,116) | 98, 96 (804,172) | 2 | 2 | 145 21 22: the round hut has become a box: tall plank boards with black jagged holes at both sides, four thin dark upright seams in the back wall, flagstones outside the round floor; fire pit, pots and gourds very good |
| `0x52` | 2026-12-24 | 2 (one view, the scene holds the camera) | 0 | 0 | 1142, 88 (-92,148) | 3 | 2 | 65 57: the lamps draw a bright shaft with an upright edge on the sky and burn the mist white; beside the picture strips with foreign rubble and stretched beams where 2D is black; peaks, lava and pot good |
| `0x53` | 2026-12-24 | 1 | – | – | – | – | – | not rated: the mod draws nothing, as wanted, but the saved state shows a black picture, so the river was not seen |
| `0x61` | 2026-12-24 | 1 | – | – | – | 5 | 5 | nothing: a skyline, flat as wanted, the game's own picture is shown |
| `0x66` | 2026-12-24 | 10 | 0 | 0 | 775, 66 (256,144) | 3 | 3 | 146: the reeds and the plank gates of both western meadows stand up as black torn walls (240,176; 290,480), the gourd at 300,120 is torn in half; water, lilies, reeds and the east very good |
| `0x68` | 2026-12-24 | 6 | 0 | 0 | 1846, 96 (160,-76) | 3 | 2 | 32 64 130 147 148: the ship's cabin front, rails and yard are bent (64 at 356,180), the barrel pyramid at 720,400 is pulled out into a board, the lamp bleaches the sea to white; beach, crates, ladders and paths good |
| `0x69` | 2026-12-24 | 9 | 0 | 0 | 1863, 96 (728,48) | 3 | 3 | 78 85 149 150: a square lid stands out above every window of the temple, foreign ground and teeth along the upper terrace's rim, the bark post at 620,690 is still there; the winding path, ladder, caves, gourds and leaves good |
| `0x6A` | 2026-12-24 | 3 | – | – | – | – | – | flat by its line in rough.inc, as wanted: the mod draws nothing at all three places, so there is nothing to rate |
| `0x6B` | 2026-12-24 | 6 | 0 | 0 | 3156, 96 (176,560) | 3 | 2 | 15 137: the white fall beside the ledge became a blue pond with a hard rainbow on it, nearly every rock along the path is a fan with black slits; path and tree crowns good; the eastern half has wrong tiles in 2D too and was not judged |

## Known faults

Faults of one room are in the table. These show in many:

- A room nobody described keeps its guess: a table is a block, curtains are wavy, a pit rises like a wall unless
  `src/soe_maps3d_rough.inc` names it ([world §4](../renderer/world.md)).
- Seen while looking through all of them: very dark in `0x22` `0x47`, spiky pillars at the
  southern edge of `0x64`, black pillar tops in `0x0F`, a hard edge of light and square cells by the fire of `0x2E`, dark square cells in `0x36`, a torn gorge in `0x67`,
  a dark wedge at the right of `0x72`, a strip where waterfall and pool of `0x21` meet, furniture at the lower edge of `0x14`.
- Walls of several storeys bulge at the sides: the right wall of `0x54`.
- The dark blob the game draws under people shows beside their real shadow.
- Behind the pyramid's lowest rim (`0x06`) lies a strip of still water; only someone flying north of it sees it.

## How it went

| Date | Commit | Step |
|---|---|---|
| 2026-12-22 | – | Prototype of two huts, first as still pictures, the same day in the running game ([renderer](../renderer/README.md)) |
| 2026-12-23 | `a9ff397` | Every room in 3D by a general rule, ray-traced light |
| | `b809bd6` | Levels from stairs, surface classes, light without 3D, 3D debugging |
| | `30a0d7c` `1a5e27a` | Rooms described by agents; the owner's five classes come first |
| | `6e7d739` | The tile table: fires and windows shine, a bush is no tree, light falls down ledges; drawn on four threads |
| | `5b2b6cf` `4199610` | Living water before the temple and in Crustacia's bay |
| | `77e7e7a` `b1e46ec` | Things covered by the upper layer kept whole; walls, gates and sunken water; people mirrored |
| | `e48b909` | All of Nobilia: solid podiums and houses, real depth, painted shadows replaced |
| | `3bd7243` `51341df` `dda3e47` | Nine rooms more; murky swamp water; the volcano's drifting sky |
| | `285f2de` | Whole seas, cloud shadows instead of stray lights, glowing act 4 weapons, the pyramid as a pyramid |
| | `3b1c052` | Every room at least roughly: walls as high as drawn with steep sides, a line per room for pits, swamps, fronts and skies, the dark cave |
| | `0b2b7ab` | The ten round huts share one body: cylinder and cone ([huts](../renderer/huts.md)) |
| | `086eea6` | Huts in the drawing's form and size; what stands in front in 3D hides characters, not the game's layers ([world](../renderer/world.md)) |
| | `bde812b` | The general rule again: floors that end over black end cleanly, posts and small plants stand, the ground goes on past the room's border, room light no longer turns white, no windows where there are none ([world §3](../renderer/world.md), [light](../renderer/light.md)) |
| | `f68cb73` | Lava glows and bubbles; candle light burns at the flame; floor goes on under furniture and things stand before the wall; the street of the first scene; the flat test map; windows throw beams, the cinema glows, round shadows of furniture; the mansion of the first scene |
| | `141270c` | Round gourds, flowers as cutouts over low beds of leaves, whole village plants, soft shadows in window beams, smoke |
| | `249cf37` | Terraces in `0x25` `0x59` `0x5B`, flat cuttable grass, mushrooms and the face in the hole stand, nobody cut off in the huts of `0x51` |
| | `a6dd5a9` | The volcano: upright rock and walls, level lava and crust, Magmar's cave, lava pits in `0x3C`, rushing water in the pipes; a persona that tests rooms, [bugs.md](bugs.md) |
| 2026-12-24 | `6b8cc3f` | The great bug of Bugmuck as a sculpture ([giants](../renderer/giants.md)), tar, round pipes and Magmar, level counters and stone house sides |
| | "Cliff sides" | Cliff sides get the paint of a real rock front ([terraces](../renderer/terraces.md)), pillars no longer sag, a room is measured far less often |
| | "The temple on its hill" | Terraces in `0x07` and `0x69`; tops of rocks no longer have pits, which also cleared `0x25` and `0x59`; posts, rope and bridge straight |
| | "Boneyard" | Crystals and pits of `0x27`; the crowns of the great ferns |
| | "Volcano and bare rock" | Tunnels, ramps and pipes in `0x3B` `0x3D`; pits of lava as lamps; upright rock in `0x59` `0x67`; the walkways of `0x65`; the bushes of `0x5C`; soft shadows; height maps of every room |
| | "Ghost shadows" | Lamps shine beneath crowns, walkways and through ribs, no combs beside slopes; even reeds in `0x66`, even rock in `0x5B`; lilies float in the water |
| | "Panels and halls" | People as flat cards in every room; buttresses, statue and trees of `0x08` as [panels](../renderer/panels.md); `0x24` `0x29` `0x2D` cut into stone ([halls](../renderer/halls.md)); house sides without holes |
| | "Exact pieces" | The maze, the temple's outside and the arena from exact flat pieces with backs ([panels](../renderer/panels.md)); the ravine `0x4F`, dug holes in `0x2F`; urns, tiny pyramids, tufts; who wades stands in the water; the teleporter glows, a lamp lights the Oglin tunnel; the chasms and the great columns of the halls |
| | "Castle, wood and well" | `0x0F` from exact walls with doors cut in; hedges, trees, pipes, slab, table and the boss of `0x6D` as bodies; windows named by the room, green fire, daylight down a well ([props](../renderer/props.md)) |
| | "Sideways stairs" | Stairs that run sideways are even flights in all rooms; `0x11` `0x39` `0x78` from their measurements; the shape table is made in 0.4 s instead of 19 s when one room changes |
| | `f969ffa` `4ae90fb` `0ae1c5f` `9a1c94f` | The worst nets first: one level floor in `0x49`, sixteen equal cabins in `0x48`, stairs and landings of `0x1A`, `0x28` as a hall, the bone bridges of `0x16` `0x17`, the bank of leaves round a wood. 451,191 jumps became 288,281 |

Pictures of each step, faults included, are on the owner's machine in `out/renderer/archive/<date>-<topic>/` (the game's art, never in git).

## Open decision (the owner's)

May the descriptions (`things.json`, `shape.json`) be published? They are traced from the game's maps, so they stay in `out/` on one machine; if
that is lost, they are lost. Their tiles are in git as hashes and measurements, their shapes as outlines and heights.
