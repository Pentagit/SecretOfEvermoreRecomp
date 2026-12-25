# Changelog

One section per release, newest first; the release page shows it. `VERSION` names the release `develop` works towards.

## 0.1.1

- **Download, choose your ROM, play.** The new small pack is about 4 MB and builds nothing: no build tools, no 5 GB, no 20 minutes. It runs
  the game's code from your ROM, about four fifths of it as our own C and the rest in an interpreter. In the recorded runs
  compared so far it plays exactly as the native build does.
- The pack that builds the native game on your machine is now called `selfbuild`. It is the faster of the two.
- **3D maps now cover the whole world, with ray-traced light.** Torches, lava, shots and spells shine and throw shadows. Shapes are
  guessed from where one can walk, so some are wrong. The light also works on the flat
  2D picture (Depth: None). New options: Light and Rooms. New feature
  *3D debugging*: keys 1 to 6 show the grid or the bare skeleton of the room, give the Boy and the Dog lamps, and switch light, depth, weather and the sun. Off by default, only the picture changes.
- 3D maps, light: hearths, fire pits and lit windows shine now. Light falls down over a ledge but not up. The Boy and the Dog throw
  no shadow in their own glow, and the outline of a spell glows itself. In the places described so far, bushes, stones and furniture
  have their own height, so a bush no longer blocks light like a tree. Drawing takes less time.
- 3D maps, volcano, canyon and swamp: tunnels one walks through, ramps and steep walls in the lava caves, straight pipes that dip where two
  cross, small lava pits that light the cave. The canyon and the bug's plain have plateaus with upright sides, and the sand runs out into the mud. In the
  swamp the wooden walkways stand on their trees and one passes beneath them. The raptors' bushes are round, great ferns bow out of their beds, and among the bones the crystals stand tall over pits with upright walls. Shadows have soft edges instead of squares,
  and lamps shine beneath trees and walkways.
- 3D maps, castles: stairs that run sideways are even flights now, no heaps of planks. The two throne halls have their four levels, and the clock tower
  stands before its sky, with a level bridge that leads to its door. The great staircase of the castle climbs landing over landing.
  The old town has upright walls, buttresses, bridges and pennants on ropes, its market has a stage and three wagons on wheels, the half-timbered houses have straight walls, roofs and dormers, the sewer and the pipe maze are stone blocks with straight gutters and pipes, and pillars, battlements and statues stand whole. Autumn trees and whole woods stand upright on their trunks, and nobody sinks into the well's garden any more. Gourds hide nobody who stands before them, and the river in the dark cave is one sheet of water. Urns, pots, chests and metal bowls are things of their own now: opening one no longer bends the rock beside it. The floor of the temple's halls goes on beneath the heads of the columns, and the sewer's gutters run straight.
- 3D maps, 18 more rooms are cut into solid stone or wood instead of draped over it: caves, towers, castle halls, huts and the pipe halls.
  Walls are closed bodies there: no black slits at corners, and a step in a wall goes on with the wall's own paint. Beds, pots and chests no longer pull the wall above them forward.
- 3D maps, living water: the pools before the temple in Nobilia and the bay at Crustacia's fire pit have waves. They bend the bed and the mirror image, and torches, spells and glowing
  characters glitter on them. Whoever stands behind the water or on a bridge is mirrored in it, and only who really stands in water makes
  ripples. Option *Living water*; more places follow.
- 3D maps, Nobilia: the fire pit's court, the square, the market, the inn and the way to the palace with its grounds have real walls now, as high as they are drawn, with
  buttresses, straight gates one looks through, statues on solid podiums, a round fire pit, and calm water below its rim. Whoever stands behind a
  house is behind it, trees are one piece, and some painted shadows give way to real ones. The same for the hall of
  the pyramid, the ramparts of Ivor Tower, the volcano's pipe caves and its top, the swamp hut, the ledge over the river, a dark
  cellar, a forest clearing and a dark machine hall.
  Other rooms still get guessed walls.
- 3D maps, over the dark: the bone bridges inside Bugmuck lie level over a black depth, their arches hang and their teeth stand. The cabins of the Metroplex tunnels stand on their legs high above the ground,
  the junkyard has an even floor under its girders, and below the Chessboard and at the collapsing bridge in the Halls of Collosia walls, pillars and stairs are straight. The wood round the mammoth graveyard rises
  as one gentle bank of leaves. Many other rooms still have torn edges.
- **3D maps have weather now.** Clouds, rain with puddles, thunderstorms and snow come and go, each where it belongs; the sun can stand at morning, noon, evening or night, or a whole day passes in
  twenty minutes. Windows show what is going on outside. Lightning is gentle unless you ask for more.
- 3D maps, snow: it lies thick on the ground and in flecks on palms, hedges, roofs and statues, never on walls. It melts round fires and torches, and everybody who walks through it leaves footprints.
- 3D maps look less flat: stones, bark and thatch have the form they are drawn with, and what turns away from the light is darker. Option *Relief*. Torches smoke a little.
- 3D maps, surroundings: mist, fireflies that light the ground, bubbles and gnats over the swamp, fog in the dark forest, sunbeams through the jungle's leaves, ants, butterflies, bees and beetles, sandstorms, sparks and
  scanning beams in the space station. Open sand keeps footprints until the wind fills them. Each has its own switch under *Weather* and *Environment*.
- 3D maps, water looks like water: irregular waves instead of a pattern, a net of light on the bed, foam that breaks on the shore, darker depths, a bow wave before whoever wades, still water in swamps and caves.
- **3D maps, every room gone through once more.** A frame takes about half as long as before. Nearly all tears in the rooms are closed. Past a room's border only its ground goes on, not the
  whole room mirrored; what is painted black outside a room stays black, without fog or lamplight. The volcano's caves have solid rock, trees keep their crowns, and the wolf no longer
  comes apart in the middle.
- 3D maps, water is calmer: slower and flatter waves, fewer and softer glints, falls that run instead of flicker. Nobody sinks into a bridge.
- 3D maps: where a wall that rises in 3D hides the Boy or the Dog, they shimmer through it.
- 3D maps: fixed a crash that could follow a change of rooms.
- 3D maps, huts: the round huts of the village, the jungle and the swamp are real bodies now, a round wall under a straw roof,
  as large and as shaggy as drawn, and all alike.
- 3D maps, cleaner rooms: floors that end over darkness have a clean edge, pillars and chests there stand straight, small plants and signs stand up,
  and the ground goes on where a black wedge showed at a room's border. Many lights together no longer wash the picture out, and the dark
  around a room stays dark.
- 3D maps, hiding: whoever walks behind a hut, a pillar or a statue is hidden by what stands there in 3D, no longer by the flat picture's outline.
- 3D maps, every room: those guessed walls are as high as drawn now, with steep sides and straight pillars. Pits and shafts go down,
  swamps lie low, streets of houses and skies stand upright, and the dark cave has depth too. Shapes stay rough. Four places
  that are a single picture (a skyline, a waterfall) stay flat.
- 3D maps, act 2: painted people and animals stand up flat like the Boy instead of hanging over the counter. In Nobilia the buttresses are smooth, the statue is made of
  several pieces, tree crowns stand a little before their trunks, and houses have no holes. The halls are cut into brick with upright walls, and hidden passages run inside the wall.
- 3D maps, stone built straight: the pyramid's maze, the outside of the temple and Vigor's arena are made of plain blocks now, closed at the back, with straight
  stairs, solid pillars, and statues on sockets before the wall. The great columns in the halls are round, with their flames before them. Fire burns in a trench round the arena. Urns are round, the tiny pyramids are real ones, and
  the ravine, the dug holes and the chasms in the halls go straight down.
- 3D maps, the castle and its gardens: the castle's walls are equally high all along, with real doorways carved in and round pillars before them. Its windows,
  the stained glass and the green torches light the rooms, with visible rays. The hedges of the mazes are solid blocks, pipes are round, tables and chairs are bodies. In the dark wood the trees are
  round, the undergrowth has volume and signs stand up. The boss in the well rises from the water behind a level grating, under daylight that falls through the well's mouth.
- 3D maps, light: a real lamp lights the dark Oglin tunnel instead of a painted circle, and teleporters glow.
- 3D maps, water: whoever stands in water stands in it up to the knees, and the mirror image begins at the surface.
- 3D maps, living water: a swamp stays murky and green, and its leaves float on the water. Along the shores of Antiqua the whole sea moves
  now, up to its edge, and the rock below the surface shows through. The foam no longer makes endless ripples.
- 3D maps, light: the shadows of clouds drift slowly over the ground outdoors. Option *Cloud shadows*. Sand and water no longer glow by
  themselves in daylight.
- 3D maps, light: the green weapons of the space station glow and light what is near. The flash that says "rested" is no light any more.
- 3D maps, Bugmuck: the great bug is a real giant now, a domed shell with plates and thorns, hollow legs one walks through and knees one
  walks under. The rocks are plateaus, and the tar is a thick black liquid that mirrors what stands in it.
- 3D maps: the pipes in Magmar's cave and Magmar are round and lie above the lava. In Nobilia awnings no longer leave a copy on the floor,
  counters are level all round, and houses have stone sides.
- 3D maps, the volcano: its grey rock is a real plateau with upright walls, lava and its crust lie level, small lava pools are full pits, Magmar sits before
  an upright wall over flat pipes, and the water in the green pipes rushes as fast as it carries you.
- 3D maps: the sides of cliffs that the game never draws are rock now, no longer dark slabs of sand, and rock pillars are round and whole from
  top to bottom. Entering a large room such as Bugmuck no longer stutters for seconds.
- 3D maps, light: lava glows and bubbles by itself and warms the rock around it. Candles light the room from their flame, so shadows beside
  them fall where they should.
- 3D maps, light: daylight falls through a hut's window as a beam with visible rays. A stove lights what is around it, the cinema's sign glows, and
  gourds, pots and stumps throw round shadows. Gourds look as drawn again, and nobody is cut off at the edge of a hut's inside.
- 3D maps: the mansion of the first scene stands in depth, from the gate up to the balcony.
- 3D maps: the street of the first scene has real house fronts now, with awnings, leaning roofs and the cinema. Chests and barrels stand on a
  level floor.
- 3D maps: the pyramid is a stepped pyramid now, with plateaus and stairs. Its inner walls are straight, with sloped sides, and no longer
  have black patches beside the torches. A forest crossing, a mansion's front and Strong Heart's hut have real shapes too.
- 3D maps: the volcano's peaks no longer vanish; clouds and mist drift around them as in the game.
- 3D maps, plants and gourds: gourds stand upright and round in every room. Flowers stand up over green leaves, and beds of leaves are low and soft
  instead of bulging. The torn plants in the village are whole.
- 3D maps, light: shadows in the light of a hut's window are soft, without black blocks and stripes.
- 3D maps, smoke: fire pits and hearths smoke. It rises, curls and drifts, takes the fire's colour and swirls when someone walks through it. Option *Smoke*.
- 3D maps, cliffs: the village lies on its hill, with ramps where steps are painted; the canyon and the jungle's edge have upright cliffs of one height
  instead of hills. Grass you can cut is flat ground with small tufts. Mushrooms and the face in the hole stand up. In the huts nobody is cut off at the dark edge.
- Widescreen, *Whole room alive*: the arena in Nobilia and the volcano's top no longer crash.
- 3D maps, the temple on its hill in the jungle: its steps, the path that winds up to it and the ladder are really that high now. The river with the broken
  bridge has whole rocks, a straight bridge, and a rope that hangs between its posts. Rocks elsewhere lost their dark holes.
- 3D maps: see-through floors and shades (the palace, the arena) look as in the game.
- 3D maps, acts 3 and 4: the castles and the space station have upright walls. Flags, armour and lamps stand apart from them, windows throw rays, the giant pipes are
  round. Lamps, laser gates, heaters and vents give light, and so do displays while they are on. The lifting beams are columns of light with sparks, and the acid glows.
- 3D maps: light through stained glass has the glass's colours. The street of the first scene has upright houses, awnings and the same cinema as later.
- God mode: press Start in the field to take off in the Windwalker from anywhere. Hold B over a fire pit to land.
- Not measured yet: the small pack's speed on slow machines, above all with widescreen and 3D maps.
- **New mod, *Room tour*:** look at all 127 rooms, or only those you tick, in the order one plays them or shuffled. The ^ key (left of 1) goes to the next, Shift held walks through
  walls. The rooms are empty: no scenes, nobody there. Off by default; a reset or a loaded save state brings the normal game back.

## 0.1.0

First release, an early preview.

- *Secret of Evermore* (USA) as a native program, built on your machine from your own ROM. The pack contains no part of the game.
- Plays exactly as the reference emulator MesenCE 2.2.1 in the recorded runs it is tested with, among them a complete run of
  311,006 frames (about 86 minutes): memory and sound state match at every frame, and so does the picture except that dimmed and
  fading screens can be one shade brighter.
- Save states, rewind, controllers, shaders and an OpenGL or SDL picture, from the snesrecomp host.
- Mods, all off by default: widescreen, adaptive HUD, 3D maps (two rooms so far), convenience, God mode, practice hotkeys, debug
  overlay, combat RNG.

Known limits:

- Only the USA ROM. Other releases are refused.
- Played and tested on macOS (Apple Silicon). The Windows, Linux and Intel Mac packs are built and checked automatically, but no
  one has played through on them yet: please [report](https://github.com/r-bin/SecretOfEvermoreRecomp/issues) how it goes.
- The programs are not signed, so Windows and macOS warn on the first start (see the README).
- With widescreen's *Whole room alive* and other mods on, memory in room `0x38` (South Jungle) can differ from the original
  game's. No visible effect is known; without mods the replays show no difference.
