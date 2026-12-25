# Weather and air

What the sky does over a room, and what hangs, falls, flies and crawls in it. Options in the groups *Weather* and *Environment* of
[3D maps](../mods/maps3d.md); all of it needs *Light*, and shows under the debug grid but not in the *Surfaces* and skeleton views. Drawing only: the game knows nothing of it, and memory stays as without the mod.
The ideas and the look at every room came first: [research/weather-and-environment.md](../research/weather-and-environment.md).

## 1. Which room gets what

The game has no weather and says nothing about a place, so every room has a letter in `kPlaceOf` (`src/soe_maps3d_weather.c`).
A capital letter means open sky: rain can fall there. The letters come from looking at each room.

| Place | Rooms | Weather it can have by itself | Air, animals, ground |
|---|---|---|---|
| Town | `02` `03` `31` `32` | clouds, rain, storm | butterflies, ants; fireflies at night |
| Jungle | `26` `36` `38` `41` `5B` `5C` | clouds, rain, storm | sunbeams through leaves, a little mist, pollen, butterflies, bees, beetles, ants; fireflies at night |
| Village | `25` `33` | clouds, rain, storm | the same, fewer beams |
| Swamp | `01` `40` `5A` `65` `66` | clouds early, rain, storm | green mist, fireflies by day too, spores, bubbles, gnats, dragonflies, ants |
| Bog | `67` | clouds early, rain, storm | brown haze, gas bubbles, gnats, a few fireflies |
| Desert and ruins | `05` `06` `1B` `27` `2B` `2F` `59` | clouds, sandstorm; never rain | footprints, ripples, blown sand, beetles, ants |
| Coast | `04` `07` `4F` `68` `6B` | clouds, rain, storm | swell and foam, footprints, dragonflies, butterflies |
| Nobilia | `08` `09` `0A` `0B` `1C` `1D` `3A` `4C` | clouds, rain, rarely a storm | puddles on the paving, rings in the fountains |
| Dark forest | `13` `1F` `20` `21` `22` | mostly overcast, rain, storm | thick low fog, fireflies by day too, beetles, moths |
| Castles outside | `19` `37` `39` `4E` `5D` `62` `6C` `70` `76` `7A` `7B` `7C` | overcast, rain, storm, **snow** | thin fog, thicker under clouds; snow lies on the ground |
| Volcano outside | `52` `69` | clouds only | nothing yet |
| Dome | `44` | none | green vapour, drifting lights, a scanning beam, butterflies, bees |
| Space station | `00` `42` `43` `45` `46` `47` `48` `49` `4A` `54` `7E` | none | cold vapour, sparks, small arcs that light their surroundings, drifting lights, a scanning beam |
| Damp cellars and sewers | `12` `1A` `6D` `73` `74` `75` `79` | none | low mist |
| Halls and houses | `0C` to `11` `14` `30` `34` `4D` `51` `5E` `5F` `60` `63` `6E` `6F` `71` `72` `77` `78` `7D` | through the windows only | moths round flames |
| Dry caves, volcano inside | `16` `17` `18` `1E` `23` `24` `28` `29` `2A` `2C` `2D` `2E` `35` `4B` `55` to `58` `64`; `3B` to `3F` | none | nothing |
| Pictures, test maps | `15` `50` `53` `61` `6A` | none | nothing |

Corrected against `kOpenSky` of the shape code: `36` and `39` have a sky, `1A` and the pictures `50` `53` `6A` have none. `kOpenSky`
itself stays as it is, for it also steers the shapes.

**Where it could still go:** embers and falling ash over the volcano (`52` `69`, `3B` to `3F`); drops from the roof of damp caves; rain on the
panes of the halls; falling leaves among the autumn trees (`6B`); shimmering air over hot sand; dust that falls in the ruins (`24` `28` `29` `2D`).

## 2. The weather

One front goes over the whole world, 0 (fine) to 1 (the worst). It stays 100 to 240 seconds, then moves within 40 seconds to where it goes next, more
often than not to something fine; the first two and a half minutes are fine. Each place says from which strength on it has clouds, rain, thunder,
sand (`kTaste`). So walking from the jungle into the village keeps the rain, and the desert stays dry beneath the same front. Half of the fronts bring snow
round the castles instead of rain. In twelve simulated hours it rains 28 % of the time in the jungle and is overcast 39 %.

| Effect | How |
|---|---|
| Clouds | take 88 % of the sun, give part of it back as grey light from everywhere; the drifting shadows go |
| Rain | up to 640 streaks between the camera and the ground; where one ends is a splash, on living water a ring that runs like any wave |
| Wet ground | darker; puddles on level walkable ground, which mirror a moving sky. It dries in 40 seconds |
| Lightning | a light from one side of the sky: what faces it is lit, water glints. *Gentle* (default) swells and fades over 1.5 s. *Full* is a double flash with a bolt, 4 to 16 s apart, never more than two flashes in a second |
| Snow | flakes that sway, and snow that lies: §2a |
| Sandstorm | streaks near the ground, clouds above, yellow light, less sun, up to 260 grains, higher ripples |
| Sun | *As drawn* changes nothing. Morning, noon, evening and night have a direction, colours and a strength each; *A day passes* goes through them in 20 minutes. The sun turns to the other side only while it gives no light |
| Windows | what comes in is grey under clouds, dark blue at night, and flashes with the sky |

Fires, spells and lamps keep their own strength, so they are the warm spots of a storm. A picture too dark for a sun of its own (the deep jungle)
gets the hour's colour in the light from everywhere.

## 2a. Snow that lies

`src/soe_maps3d_snow.c` (owner, 2026-12-25: none on walls, none at fires, some on palms, everybody leaves prints). When a room is measured, every node gets
one of two numbers, by what it is and how level:

| Where | Snow |
|---|---|
| Ground, steps, level terraces | closed, 4.5 px thick; it thins out before a wall instead of climbing it |
| Walls | none; flecks on tops at least five nodes broad |
| Crowns, bushes, hedges, thatch, statues, things | flecks on what is painted lighter than its surroundings (`M3dReliefBright`), the most on top: so the drawing stays readable |
| Trees that are upright pictures (`M3dTreeAt`) | the same, by the row within the tree |
| Water, lava, displays, painted people | none |
| Round fire pits (56 px burning, 41 px only smoking), hearths and torches (34 px) | melted, with a ragged edge and darker ground. Warm lights only. A flame once seen counts as long as one stays in the room |

Prints are a second height per map pixel, for whoever has a body and is on the ground; the Dog has paws. Falling snow fills them in a few minutes; when it stops they stay.
The light gets the slope of both, so banks have an edge and prints a shaded side. The numbers are blurred between the nodes, or the edges would be 4 px stairs.

## 3. The air

`src/soe_maps3d_air.c`, asked by the light once per game pixel, which knows where in the room that is:

- **Fog** is three sheets that pass over each other, at the height of the lowest floor in view. What rises above them is clear. A light near by lights the fog round it.
  Swamp, bog and forest have about a third less of it, and darker, since 2026-12-25: it lay over dark water like milk, and one saw neither. None over what is painted black (`PaintedAt`).
- **Sunbeams through leaves:** holes in a roof of leaves 118 px up, found along the way one looks, times narrow shafts side by side along the sun's way on the screen. They
  open and close slowly. Spots of sun lie on the ground, none on water, none outside the green ([owner's rule](../3d/owner-rules.md)).
- **The scanning beam** crosses the picture every eleven seconds and climbs whatever stands there.

`src/soe_maps3d_motes.c` draws the small things over the finished picture, each hidden by whatever stands before it. The brightest fireflies, arcs and bolts are real lights with
shadows; fireflies only while fewer than 17 lights burn, five at most.

## 4. Sand

`src/soe_maps3d_sand.c`: a height per map pixel in desert and coast rooms, wherever the floor has the colour of sand. Feet press a print every 9 px and throw up a rim, the Dog's paws are
smaller. Where two pixels differ by more than 0.42 the sand slides. The wind levels everything in about a minute, in a storm in a few seconds, and drives long
ripples along. Only the slope is used: the light tilts the surface, and a hollow is darker. The game's own dunes are drawn in the picture and stay.

## 5. Animals

`src/soe_maps3d_fauna.c`. Nobody can touch them, and they are gone in rain, snow and sandstorms.

- **Ants:** two trails of 20, each the shortest way over open ground between two places in view, in two lanes; some carry leaves home. Feet within 15 px scare them off the
  trail. Red on dark ground, black on bright ground.
- **Insects** fly from flower to flower (the flowers of [props.md](props.md)), sit, and leave when somebody comes. Their shadow shows how high they fly.

## 6. Water

New with this: [water.md](water.md), *Waves of the wind* and *What sort of water*.

## 7. What it costs, how it was checked

2026-12-24, 344 x 224 at three dots a pixel, one program after the other, original against new: `25` 11.9 → 13.6 ms, `22` 6.2 → 7.2 ms, a thunderstorm in `7B` 8.9 → 10.1 ms, the sea of `07`
10.0 → 8.9 ms. With everything here switched off the picture is the same as before in 12 of 12 rooms.

Tests without a ROM: `tests/maps3d_weather_test.c` lives through a dozen hours of weather in a second (what each place gets, nothing jumps, no flicker, the light untouched when off),
`tests/maps3d_snow_test.c` checks the rules of §2a on a made-up room, `tests/maps3d-options.test.mts` compares the launcher's options with the code. For the same weather each time: `SOE_MAPS3D_SEED=7`.

## 8. Limits

- No sound: rain and thunder are silent. The framework has no place where a mod can add to the game's sound; a second audio stream of our own would do it.
- Snow knows no roofs over open ground: beneath an awning it lies as under the sky, a little less.
- Every villager and animal but the Dog leaves the same boots.
- Sand is known by its colour. A floor of another colour gets no prints.
- Swamp and bog get no waves where nobody described the water ([water.md](water.md)); tiles of the swamp that are not described cut it into squares.
- Snow and wet ground start at once in a room one enters: it has had this weather for a while.
