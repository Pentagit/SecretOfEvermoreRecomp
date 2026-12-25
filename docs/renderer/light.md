# Light in the 3D rooms

How the mod [3D maps](../mods/maps3d.md) lights a room (`src/soe_maps3d_light.c`; finding the lights: `src/soe_maps3d.c`).
Two parts: a **tracker** that knows where every light is and where it moves, and a **ray tracer** that uses it. The tracker
does not know the tracer, so a shader could take its place.

## Where the lights are

The game has no lights, only bright pixels. Each frame the tracker collects them, with a stable id per light:

| Kind | Found by | Id | State |
|---|---|---|---|
| Flame | small clusters of tiles that change by 8 or more dots at a time and have fire colours (inside also other bright colours: displays, teleporters). Across all rooms real flames change 33 dots or more, guards shifting their weight 4 or fewer | the cluster | seen: torches, campfire, candles |
| Liquid | large moving patches in fire colours that are no lava, one light per 3x3 cells. Lava has a rule of its own: *Lava* below | the block | |
| Spark | the yellow marks of the makers' test map `0x15` (`Sparks` in [world §4](world.md)), one per 2x2 cells | the block | seen |
| Shot | the projectile pool `$7E6387`, 8 slots of 44 bytes: position, height, sprite | the slot | seen: the Bazooka's shell, 8 px a frame |
| Spell | the spell slots `$7E3564` (stride `$76`, active `+$14`, position `+$48`/`+$4A`) | the slot | **unproven**: no recording here ever made one |
| Still fire | tiles someone described as shining ([tiles.md](../3d/tiles.md)): embers and hearths are painted once and never change. A candlestick shines at its top; one whose topmost tile is none that shines is out. A sign or a globe on a wall (the cinema's board) shines out over the pavement. Green fire counts too (`0x0D` `0x0F`), also where BG1's wall is added over it. Outdoors a moving thing with as much blue and green as red is a pennant, no flame (`0x62`) | the cluster | seen: the village's fire pit, the hut's hearth |
| Window | BG1 cells behind BG2 that are there only to be added by colour math: daylight on a wall. Only indoors: outdoors the sun does that. More than two in a room are none unless they lie 160 px or more apart (a room with nine huts): there BG1 is added for something else | the cluster | seen: the hut's window |
| Window by name | a `Window` line of the room ([world.md](world.md) §4): the halls of `0x0E` `0x0F` `0x14` `0x71` `0x72` `0x7D`, the stairs of `0x75`, the stained glass of `0x10`. Then what the rule above found there does not count | the line | seen |
| Well | a `Well` line: a round opening in the ceiling (`0x6D`). Daylight falls straight down through it (`Shaft`), and shows in the damp air (`Mist`) | the line | seen |
| Shine | a `Shine` line: a lamp, a display, a heater, a laser gate. Its light has the colour of its bright dots, on either layer, and is there only while there are enough of them: a dark screen gives none (`Shine`). A pale grey-green screen throws green light, purer than painted. The line's number is its reach: 144 px for the heaters of `0x42`, 96 as usual. Below 0 the light lies under a grating and shines upwards (the vents of `0x73`); what one sees of such a glow is painted dark, so less is enough. The dots shine themselves too | the line | seen: `0x42` `0x43` `0x45` `0x46` `0x47` `0x71` `0x73` `0x7E`; `0x00` only while its gates are off |
| Lifting beam | a `Beam` line, see *The lifting beams* | the line | seen: nine rooms |
| Weapon | the green dots of the Boy's sprite while one of the act 4 weapons is equipped (`$235F` = `$08` `$10` `$18`). They shine themselves too | one | seen: sword, axe, spear |
| Aura | the Boy's or the Dog's palette, against the one they had while nothing worked on them: what got brighter is the glow's colour. Not the flash that says "rested" (`$0B4D` Boy, `$0B4F` Dog): a sign to the player, no light | the character | seen: a blue spell; Defend's orange outline |
| Teleporter | bright sprite dots of the *stand-in*, a character without a body on which scripts play effects (record 25 of the character table, entity `+$60`): orange while the disc wakes, blue as it carries someone off | the entity | seen: the disc of `0x64` |
| Cave lamp | BG1 is darkness with a hole round the Boy (`0x4B`): the hole goes, he carries a warm lamp that reaches a little further. It stays for the room once seen, since the layer repeats every 512 px. Without rays the game's own darkness is drawn. It leaves no glint on water: straight above it that was a white blot | one | seen |
| Effect | while a spell plays: clusters of bright sprite dots that belong to nobody, matched to the nearest light of the frame before | given on first sight | seen: two spells |

A light is `{ id, kind, x, y, z, vx, vy, vz, r, g, b, radius }` (`M3dLight`), in room pixels and pixels a frame. Colour and
strength come from the bright dots themselves. Both are eased, so a flame flickers and does not blink; a light that goes out
drifts on along its last velocity while it fades. An effect drawn over a wall is moved towards the viewer until it is in front
of it. While a ring menu is open its icons do not count.

`SOE_MAPS3D_LOG=1` prints all lights every 30 frames, `=2` every frame.


## Relief

The mesh has a corner every four pixels, and dark rooms (the village `0x25`) have no sun: evenly lit from everywhere, a ring of stones was a carpet with stones on it. Two things
give form back, both once per game pixel, with the option *Relief*:

- **The drawing's own form** (`src/soe_maps3d_relief.c`): what is painted bright stands out, what is dark lies deep. The slope of the smoothed brightness (its root, so that night drawings count)
  tilts the surface before any light is added. Not across an edge in depth, and not under snow.
- **A sky with a direction** (`form` in `Rays`): it is brighter over the left shoulder, where the pictures are drawn as lit from. Level ground keeps its brightness exactly; what turns away
  loses up to half. Near something tall there is less of it, asked in six directions 16 px away and between the nodes. Under a sun the effect is about half.

Painted light is no form: a painted shadow counts as a hollow.

## Rays

One sample per game pixel, for the finished picture:

1. The depth buffer gives the pixel's place in the room, its neighbours give the surface's direction.
2. Outdoors one ray goes to the sun (upper left, as the art is drawn; its direction is a value in `M3dLighting`, so it can move), dimmed by the clouds. One ray goes to each light in reach.
3. The way to the light leads over the room's heights (`M3dWorld.top`: [world.md](world.md)); inside, walls have no top. How narrowly it clears
   an edge makes the shadow soft.
   **What has air below it stops the sun, not a lamp** (`M3dWorld.crown`): a tree's crown beside its trunk (more than 24 px of air), wood one walks
   beneath (a room with a `Plane` line and a `Rock` thickness), ribs that fill less than 0.6 of their outline. Of a crown only the trunk
   stands in `top`. Where the ground rises towards the viewer, the rows between two nodes are filled; left empty they were combs of shadow.
4. Characters are cards facing the light with their sprites' silhouette, so the Boy throws a shadow shaped like the Boy.
5. **Whoever carries a light throws no shadow in it** (`carrier`).
6. **Light goes down a ledge, not up.** A light remembers the floor it burns over (`floor`): what is no higher does not stop it. A ledge,
   outdoors, is a band of blocked terrain up to 56 px deep between two floors; it stops light going north, up the face, and none going
   south (`M3dWorld.top_down`).
7. **What glows shines itself.** Sparks and the outline of someone under a spell take no shade and get a halo of their own colour (`Halo`).
8. Colours are multiplied. Lit black ground also gets a little light added, or a spell at night would light nothing.

**Soft shadows** (`Soften`): the heights that throw shadows are squares of 4 pixels, and so were the shadows' edges: teeth, stairs, black blocks. For each spot the
light that arrives and the light that would arrive without obstacles are blurred alike (only near a shadow, most of the picture has none), 5 pixels to each side and never over an edge. Their quotient is the shadow, so
the drawing itself stays sharp. About 1 ms a frame at 3x.

**Lava** (`src/soe_maps3d_lava.c`): a molten surface is no row of lamps, it glows all over. Its dots are found once per room: the plain orange fill, 12 cells
or more of it, and water someone described as shining. They shine by themselves, a little brighter than painted. Slow swells run through the glow,
and bubbles rise, grow bright and burst, each at its own time. What lies near is lit by a wide soft warmth without shadows (`M3dLavaHeat`):
a lake shines from everywhere at once, so it has no hard shadow. Round small islands BG1 paints the lava, in the lake's colour: that glows too. Small pools
painted with many colours count only where a line calls them pits ([terraces.md](terraces.md)); such a pit is a fire in the floor, and gets one strong warm lamp over
its middle besides (`M3dLavaLamps`), so whoever stands beside it throws a shadow. Before, one lamp per block of lava threw stripes over the rock.

**A window is a beam, no lamp** (`Beam`, `Dust`): daylight enters through the panes and falls down into the room, growing wider and softer, onto the
floor and whoever stands in it. Between us and the floor the beam itself shows, in streaks: 14 looks along the line of sight. The panes are the
brightest thing in the room; the wall around them gets little. As a lamp before the wall it burned the wall white and left the floor dark.
A pane is wide, so its shadows are soft: each spot looks at five places across it (`SeesWindow`) and is as bright as many of them it sees. Asked of the
middle alone, furniture cut the patch on the floor into black blocks and stripes. A tall window (more than 48 pixels) shines less by itself, or its picture is lost in white.

**The light ends softly in the black** (`FindRoom`, `Room`). Once for a room it is reckoned how far each node is from anything drawn; within 24 pixels the light fades out. Asked anew for every pixel by
looking round, it fell off in squares. Black is what is black or a grey nearly as dark: dark earth has a hue and is ground (`Unlit` in `soe_maps3d_world.c`).

**What is drawn dark is not darkened further** (`w->drawn`: the mean of everything that is not black). A room with fires loses up to 43 % of its light so that they show; in the cellar `0x74` and
the ruins `0x29` that left nothing to read.

**A scene without the Boy and the Dog** keeps the brightness it was drawn with (`lone` in `LightUp`), unless more than two lamps burn in the picture. Evening, clouds and "a room with a fire is dark" count on
their lamps. The first picture of the story (`0x02`) was hardly to be seen.

**What shines is never darker than painted** (`M3dWorldShines`): embers, a sign. Only its bright dots, so letters stay readable.

**A great fire in a bowl** changes like a pool of lava, and would shine as weakly. White heat in more than a fifth of a small patch makes it a flame.

**A fire is not shaded by its own bowl** (`near`): tops within its own cells do not count. Before, the hearth's rim cut a black rectangle into the floor.

**Furniture is round in plan** (`OccupyBodies`): a free thing of up to 7 by 5 cells stops light as an oval, as deep as it is drawn, not as a board.

**A light burns where it is drawn.** Its height is that of the highest drawing beside it, so a candle's light sits at the flame and not at the candlestick's
foot or in the wall behind. Only the wall itself reaches the ceiling, not the furniture before it; otherwise each candlestick threw a shadow up to the ceiling.

**Clouds** (`Cloud`, option *Cloud shadows*): smooth noise in two sizes drifts over the room at 0.14 pixels a frame and takes up to 55 % of the
sun. Weather can close them, move the sun and colour its light: [weather.md](weather.md). A place is dark where its way to the sun crosses a cloud, so a shadow climbs a cliff correctly. Asked for by the owner instead of the
bright patches there were outdoors: water, pale sand and window tiles taken for lamps. Outdoors only warm colours are fire, and pale sand is none.

**A wall does not darken itself** (`skin`): the last 40 pixels before a steep face count as the wall it belongs to. Asked of a single spot, it
changed from column to column: streaks on round walls, black patches beside torches.

**Each lamp looks round once, instead of a march per pixel** (`LookRound`): in 512 directions it notes, every 4 pixels outward, the
steepest top so far. A pixel is dark where that top is steeper than the way to the pixel: one look into the table. Marching from every
pixel cost twice the time and gave the same picture by eye. The sun's rays still march; where nothing within 16 pixels comes near
(`near_top`) they take those 16 at once.

**Bright is not white** (`kEasy`, `kMost`): where many lights meet, the light on the room nears a limit and the drawing stays visible. **The black
around a room takes no light** (`Room`): it fades out there within a few tiles, so no edge shows.

It runs on the processor, in bands on up to eight threads: it works with every video backend and without a window, so tests see
the same picture as players.

## What stays is kept (2026-12-25)

Most of a room never moves, so most of its light need not be asked again. What makes a frame cheap:

| Kept or saved | How |
|---|---|
| How much of the sun reaches a place, how shut in it is, whether it shines by itself | `Kept`, one entry per map pixel in a table that goes round every 512 pixels, and one for each of the two layers. Asked again when the room is measured again |
| What a window throws there: its dust, its glass, how much of each fifth of it a place sees | `Pane`, the same, for up to six windows. Characters are asked every frame |
| The sun that creeps on | its new way goes round 32 rows of the map one after the other, so no frame pays for the room |
| What a lamp sees around it | `LookRound` only when it has moved half a pixel |
| Clouds | one table, a dot every 8 pixels, read between the dots |
| Which lights and characters can matter | asked once for a run of 16 pixels, not for each (`FindNear`, `Between`) |
| The arithmetic of a run | for all 16 pixels side by side, in loops the compiler turns into vectors (`Shines`, `Apply`) |
| Fog, mist, sunbeams | asked at every fourth pixel, read in between where that is one surface (`AirOfRow`) |

Two bands that touch may meet at one map pixel. So every second band is lit first and the rest after it (`Job.odd`): no two threads write there at once, and the picture is the same every time.

**Stained glass** (`Glass`, `Through`). A window whose parts differ in hue throws its picture: 6 by 10 fields of the pane, each in its own colour and purer than painted, because the drawing mixes every colour with
white glints. The beam in the dust and the patch on the floor look up the field they came through. Seen in `0x0E` `0x10` and the tall window of `0x72`. Plain windows (below 0.05 of difference; they measure 0.03) stay one warm light.

**The lifting beams** (`Beam` lines, `src/soe_maps3d_beam.c`). The game paints them flat on the wall, a white shape. The owner found that boring and wanted them gone from the background. The wall
is whole behind them on BG1, so it is shown without them; the beam itself is drawn after the light, as a column that stands free: a shell of light, bright at its edges, two bands that wind up around it, sparks that rise, and
rings that leave its foot. What stands before it covers it, who is carried stands in it. It lights the floor a little. The last 32 rows below it are the plate one lands on: level floor, whatever the rules take it for.

**Acid** (an `Acid` line, `0x7E`) is the lava's rule in green: it glows and boils by itself and lights what is near from below (`M3dLavaGreen`). In the game's picture it looks like green lava (the owner's words).

**Without 3D:** *Depth: None (2D)* draws the game's own flat picture. The heights still exist, so light and shadows are the same.

## Next: what should shine

Asked for by the owner (2026-12-23), open: a glow per spell element where the particles are too small to see. Done on 2026-12-24: god rays
through the jungle's canopy and a sun that moves ([weather.md](weather.md)).

## Next: a shader

The host can take over drawing (`render_hd_surface`, `present_hd` in snesrecomp's desktop host), so this can move to the GPU
without changing snesrecomp. The shader needs what already exists: the picture, its depth, the owner of each dot, the height map as a
texture, and the light list. Worth it for light per window pixel, bounced light, and slow processors. Not started.

## Known faults

- Lamps that never change (stained glass, machines) give light only where someone described them; described so far: 8 rooms by tiles, others by `Shine` lines. The small screens of the shops in `0x54` have none.
- The glow above the vents of `0x73` is still painted on the wall as well. Later it should come from the light and a bump map (the owner's wish).
- A lightning strike lights as an effect, not the whole sky.
- Effects outside a spell (explosions of bosses, switches) are not lights yet.
- Slot positions are read a frame early or late now and then: a light can jump by a few pixels.
