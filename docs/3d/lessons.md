# What the 3D work taught

Each line cost a wrong picture or a wasted hour. Read it before changing the renderer or describing a room, and add to it when something
surprises you. Wishes of the owner are in [owner-rules.md](owner-rules.md).

## Describing rooms

- **A drawing two rooms share must be described alike.** The fire pits' basin was 14 pixels high in one room and 48 in another, a wall
  to the light. `tiles.mts` names such pairs (`same drawing:`); treetops may differ, their height is not used.
- **A drawing of one colour means nothing alone:** the bay's plain water is the black void of `0x2C`. It is water beside water only
  ([tiles.md](tiles.md)). Compare the table before and after each batch: a line that vanishes or changes is a room that got worse.
- **A shore tile is not water.** Two rooms named whole shore tiles `water`; the sea then ended in squares. Only tiles that are all water count.
- **A beach is level with its water.** A river told as 4 below its sand drew thin dark lines along every cell. Only a drawn rim makes water sunken.
- **A thing on BG2 can go on behind BG1:** the market's baskets behind awnings, the painted monster in `0x77`. The tool keeps the covered
  dots of such a thing when it is told the clean ground there (`behind` or a fill).
- **The ground behind a wall is often drawn.** Where a front wall is on BG1, BG2 goes on behind it. A wall described for both layers drags that
  ground up with it as long streaks; with `"layers": "1"` the ground stays below and is seen over the wall.
- **A crown can lie on both layers.** Nobilia's trees have their rim on BG1 and their middle on BG2. Two things with the same foot, the BG2
  one `cut: "all"`: the game puts both on one sheet and fills the ground below from the cells beside it.
- **Where the ground is far below, a tree's foot is too.** In `0x70` (courtyard at -128) a foot read off the visible crown put the tree behind the
  house it grows in front of: foot = the row where the ground at that depth would be drawn, hidden or not.
- **Where a plateau hides the ground north of it,** its rim goes on the upper sheet (`lift`) with that ground below, 8 pixels past the seam, or
  a thin tear shows.
- **Generous rectangles are safe on BG1 only.** On BG2 they take the floor with them and tear holes into the plate.
- **Regular buildings are better computed than traced.** The pyramid read off point by point looked warped; from its few measurements (inner
  outline, wall height, mitred corners) every wall came out straight.

- **A drawing's measurements check each other.** In `0x78` the walls below both landings, both flights and the hall came out on one plane, with the heights
  the stairs give. When the numbers do not meet like that, one of them was read wrongly.
- **What one climbs behind windows needs the height of the front it is painted on,** or the camera stays below (`0x39`): a ramp of 1:1 with `stand` for the
  climber, and the dark sheet a little behind it.

- **What stands over black is described, not guessed.** Bridges, stairs between pillars, cabins on legs: every rule that lets the black fall away beside a path tears the path's own rim.
  The recipe is in [panels.md](../renderer/panels.md), *Bridges and platforms over a dark depth*. Four such rooms held a quarter of all jumps in the game.
- **Large rooms are one drawing repeated: find the piece, then write a program.** `0x48` is one cabin sixteen times, `0x17` is mirrored, `0x16` uses `0x17`'s tiles. Give each cell a word (floor, face, fringe,
  teeth), let the graphics carry the words to the next room, and make the pieces from the words. A mirror axis is worth measuring: 8 pixels off, and everything on the right side is one cell wrong.
- **Name what stands, not what lies.** `0x49` looked like it needed a line per girder. One level floor for all of it and lines for three machines did more.
- **What hangs and what stands on one edge look alike in the drawing** (a fringe of webs, a row of teeth). Ask which way the tips point. Teeth described as level became a pattern on the water.

## Changing the renderer

- **A limit that drops the rest without a word costs an hour.** 605 pieces, room for 512: the last 93 were missing and looked like wrong heights. Whoever writes a table checks it
  against the limit of whoever reads it.
- **The skeleton finds the place, the paint decides.** Leaves at the height of the canopy were perfect lines and terrible paint: steep and even is still a paint pulled long. Look at both before
  keeping a number.
- **A clean net is not a good room.** `0x4F` `0x69` and `0x6B` have no hole and no tear, and a player still sees a fault at once. The survey says where to look, never that a room is done.
- **Filling holes is wrong where the hole is meant.** Speck and gap filling copied scraps of the bridges into the abyss below them. A room says how deep its dark begins (`kAbyss`).
- **Try a rule for all rooms on all rooms, and only then keep it.** The bank of leaves was right in `0x27` at the first try; 54 other outdoor rooms had to show less than 0.1 % of change before it stayed.

- **Never build while another run of the same lab goes on.** It copies a program that is half written ("Unknown system error -88") or measures two programs in one
  go. Long comparisons get a lab of their own: `SOE_LAB=compare`, `freeze`.

- **Look once with the grid and the lamps on:** the owner plays that way. Whatever asks for `kM3dArt` vanishes under the grid; first the water
  did, then all of the weather. Exclude the *Surfaces* and skeleton views instead.
- **A comparison with oneself always passes.** The shot named `game` can hold our own picture when a frame is shown twice. Compare the frame
  dump of a run with the mod against one without. For the same reason a tool deletes old dumps first: a run that never started once "passed".
- **A shape is asked only inside its box** (`Reach` in `src/soe_maps3d_tiles.c`). `0x06` has 80 x 82 cells and 60 shapes: asked
  everywhere, each build of the model stopped the game for a second; now 0.14 s.
- **What moves is not always light.** Glints on sand and sea were taken for flames, and so was the "rested" flash of a character. A light needs
  its colours **and** a reason; when in doubt there is none.
- **BG1 can lie under BG2.** The slope seen through the pyramid's water is on BG1 without priority: it is the bed, not a cover.
- **One scroll per frame is not enough.** `0x52` changes it down the screen by an interrupt; the registers hold the last band's value.
- **The same blue can come from two palettes** in one shore tile. Count colours by palette.

- **A rule for all rooms is cheaper than all rooms.** Better wall heights and 40 lines by eye did for 90 rooms what descriptions
  would have cost millions of tokens. Describe a room when it deserves more than rough.
- **A higher wall comes through whatever hung above it.** `0x38`'s sheet of leaves hangs at 44; walls of 96 pushed plants through it. No eye
  saw it, `flat` did: run it over **every** room after a change of the general rule.
- **Ask the colour before the shape.** A thin rim and a thin pillar have the same outline; only the rim is painted with the colour of the black
  beside it. That one question replaced several rules about widths.
- **Smoothing columns hides one fault and makes another.** Averaged heights turned straight walls into waves; take the height of the wall behind.
- **A tile knows its place in one thing only.** See the zigzag pillars in [world.md §3](../renderer/world.md).

- **Depth read off a drawing can be too flat.** Artists squash circles. Where a body must look round, give it its own depth and take only the paint
  from the picture; `2d` then needs the sheets instead ([huts.md](../renderer/huts.md)).
- **Compare sizes in the picture, not in the model.** Perspective enlarges what is high; a hut with the drawing's measurements looks far too tall.
- **To check hiding, count.** For each character: dots drawn, seen in 2D, seen in 3D, and what kind of dot hid the rest. Over all rooms that took
  a minute and named 20 places; most were only characters past the picture's edge, which perspective moves outward.

- **What depth uncovers was never meant to be seen.** BG2 below a canopy holds odd pieces of leaves with hard edges; they were the "torn grass" of the
  village. Look at each layer alone before blaming the heights.
- **Some drawings are no part of the ground.** No heights made the gourds and flowers right; taking them off the sheet did ([props.md](../renderer/props.md)).
- **Where everything blocks the way, ask the palette.** In the volcano lava, crust, pipes and wall are all blocked, and the general rule made hills of them.
  One material has one palette: four numbers told them apart.
- **An upright edge needs a cut, a side and a ground behind it.** Averaged corners smear the lava up the rock; a cut alone shows black beside it.
- **A pattern that turns with the current is torn to noise at a junction.** Use one pattern per axis and mix them.
- **"Outdoors" is no property of plants.** `0x36` has a roof and the same flower beds. Tie a rule to the thing it is about.
- **The planes tell rims after all.** They do not say how high a floor lies, but bits 6 and 12 of the collision word say where one walks behind an edge
  ([terraces.md](../renderer/terraces.md)).
- **Look at the animation list before searching a picture.** The mushroom and the face were in no map: the game draws them only for a part of the time.
- **A height of 0 in the middle of a rock has a source: print it.** Three plausible rules were written for the pit of `0x07` before the values showed that it was
  copied from the path behind the rim.
- **Fill from the nearest, not from the north.** A fill in reading order carried one high rim down the whole room.
- **A light on a corner counts only where the painter is told so.** Dark sides did nothing for a long time: `M3dDraw`'s `lit` was off for ordinary rooms.
- **A straight cut through a person is a rule about their feet,** no thing that stands there: a roof on the floor hid all that is 12 pixels above them and lower.

## Measuring (2026-12-24)

- **The survey names the work:** `survey.mts` measures the net of every room in half a minute. Seven rooms held more than a third of all jumps; done first, they took the game from 451,000 to 288,000.
- **Tears and jumps are two illnesses.** A tear is a floor and a wall that do not share their points (pits, `0x27`). A jump is one sheet over two heights (rock, machines). Closing halls cured tears, cutting pieces
  out cures jumps.
- **Stand where the fault is, and wait for the camera.** It follows slowly: at frame 130 it was still on its way in long rooms, and pictures "of" a place showed another. 300 is safe.
- **`flat` is the test for a description too.** Over 1 % means a piece covers another or is one row off. The picture of the difference shows which at once.
- **Start one run alone after a build,** then several: three programs that start at the same moment on a new file failed with "Unknown system error -88".
- **Look at both layers apart, with each cell's palette and whether one can stand there,** before writing a line. Nearly every wrong line came from taking BG1 for BG2.

## Heights, found with the maps (2026-12-24)

- **A map of the heights shows in a second what twenty pictures of a room hide.** Look at it before and after a change.
- **Ask the game's data before the paint.** Tunnels: the collision plane of each character says who is above and who below; the walkable cells drawn behind BG1 are the mouths.
- **The same colour can mean two things on two layers.** Lava round islands lies on BG1, tunnels' black too: a rule that reads BG2 only leaves squares.
- **A painted shadow can be one single colour.** In `0x3D` it is one index of the palette, so it can be told from the pipes dot by dot.
- **Compare `flat` with nothing else set.** Widescreen or lamps in the shell gave 80 to 97 % in every room.
- **About one start in a hundred of the headless program hung** before its first line of output, in any room; 456 starts later it had not come back. Cause unknown:
  `heights.mts` stops such a run after 8 s and starts it once more.
- **Storeys above each other need no true heights.** In the stair tower of `0x6E` the picture says 64 a landing; with that every landing floats far before the wall
  below it, and depth tears them apart. A landing that is as high as the face painted below it (48, 72, 96, 128) ends exactly on the next floor: nothing tears, and the flat picture is the same.
- **A line that guesses for the whole room (`Hall`) goes when the room gets a description:** it went on hanging the north wall's pennants on the sides.
- **A town house in its true height covers whoever stands beside it.** Lower floor upright, upper floor 16 further back, the roof an eighth of a dot
  a row, dormers leaning at 0.6. Straight edges matter, the true height does not.
- **Shapes on a lifted roof are lifted too, and follow the painted outline.** Roof and dormer share one sheet: a later shape without `lift` takes the
  lift from the dots below it, and a rectangle round a dormer bends the roof beside it.
- **Describe the wall behind a lifted house.** The guess loses it, and from the terrace above one sees the gap.
- **A light beam that runs down at a slant is the top of a slab square to the wall**, and what is below it its face: read the plane off its foot (`0x4E`: 64 wide, 96 high,
  every 128 rows). Split it where it leaves the wall: over the wall `lift`, over the floor none. The same for a rope from wall to wall.

## Net, light and speed (2026-12-25)

- **Compare dot by dot before you call a faster program the same.** Build the old one into a lab of its own (`SOE_LAB=base`, `lab.mts freeze`), run both with one seed, subtract. By eye three
  mistakes had looked right: a light that lagged two frames, a wall one dot off, a cloud's edge.
- **Look at the options the program is built with first.** The lab had compiled the mod with `-O1` for weeks, and the CMake default gave the renderer no more than the rest. Two options were a tenth of a frame.
- **Close a seam only where one looks into nothing.** As real walls the joining pieces hid the floors that halls show beneath their walls. Drawn last, into holes only, they cannot be wrong (`kM3dFills`).
- **A fault that looks like a hole may be a wrong name.** An orange thread in the volcano's rock was no crack: another room calls that corner tile an animal, so it stood upright and lava shone past it. Ask what covers
  the dot (which triangle, which texture) before you search the net.
- **The wolf in two halves:** his back has the same two tiles as the HUD's faces (`$080`, `$082`). Whoever recognises a sprite by its tile must first ask whose sprite record drew it.
- **An outline evened out over 20 rows looks right, one that follows every dot does not:** painted slopes are little stairs, and each step throws a tooth.
- **Lines beat code for one room, code beats lines from the third room on.** Seven testers wrote 300 lines in three hours; what they called "no line can cure" was nine causes in the code, and each cured several rooms.

## A room's number and its map change at different times

While a room changes, the number in WRAM is the new room's and the map may still be the one before, often a smaller one. Whatever takes rectangles from the room's lines (`soe_maps3d_rough.inc`) must
cut them to the map in hand. Four places did not (`M3dBlocksStand`, `M3dPosts`, `M3dGaps`, `Shells`) and wrote behind their arrays: replay 01 with 3D on crashed in the middle of a scene, at a place that had
nothing to do with it. Found by a build with `-fsanitize=address`; then the lines of all rooms were laid over the maps of eight, so that no fifth place is left. **After a new kind of line do both again.**

## Working with agents

- **A tester needs about two minutes and 40,000 tokens a room** (six to twelve places, paint and skeleton): two of them rated 9 rooms in ten minutes. The 57 rooms without a rating would take four testers half an hour.
- **Give each tester a lab of its own** (`SOE_LAB=va`, `lab.mts freeze`), or the next build changes the program under it in the middle of a room.
- **A tester who names the cause and one line to try is worth more than one who describes.** Ask for places in map pixels and for the line in `src/soe_maps3d_rough.inc`; they are guesses all the same until tried.

- **Testers who also repair** (`SOE_MAPS3D_ROUGH`, no build) took five to eight minutes and 40,000 tokens a room: 60 rooms with seven agents, three at a time. Ask for the rating before and after, the net's numbers, and
  what no line could cure. Merge by hand: their copies of the table grow apart.
- **The judge earns its place:** both failures of the pilot were real and had been called done by the separator.
- **Agents see little in a large picture.** They missed a magnifier; `zoom` is one ([pipeline.md](pipeline.md)).
- **Cost:** 12 agents and 1.5 million tokens for six rooms (16 parts of at most 40 x 30 cells). All 116 rooms have 480 parts, so not every
  room can be looked at this way for the same effort.
- **Most of it is not needed.** Rooms share tiles. Chosen by how many new cells each room explains, 24 more rooms after the pilot cover 83 % of
  all cells of the game, 40 rooms 90 %. In that order: `04 77 2c 3f 4a 58 70 3e 5a 01 23 20 52 44 6c 03 34 6f 17 79 5d 07 64`.
