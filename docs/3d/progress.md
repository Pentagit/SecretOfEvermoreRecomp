# Progress

How to go on: `node tools/renderer/rooms/rooms.mts status`, then [pipeline.md](pipeline.md).

## Rooms

| Room | Separation | Note |
|---|---|---|
| `0x5C` `0x4C` `0x0C` `0x36` | passed | pilot |
| `0x25` | passed in the second round | pilot; 73 cells where the ground still differs from the picture |
| `0x0A` | passed in the second round, narrowly (4, 4, 4) | the caged parrots are decoration with their cages; small stains on the plate at 48,1084 and 96,944 |
| `0x04` | passed | its bay is living water; the invented cliff foot behind the east crowns has hard edges |
| `0x77` | passed in the second round, on the limit (5, 3, 4) | judged before covered dots were kept; the painted monster is whole since |
| `0x2C` | passed (4, 4, 4) | the rock at the east wall takes some square pieces of the hall's rim along |
| `0x3F` | passed, on the limit (5, 4, 3) | lava told as a fill behind the machine stays bright beside the dark bed |
| `0x4A` | passed (5, 5, 4) | shadows of the removed nozzles start with a hard edge |
| `0x08` `0x0B` | not judged; looked at in the game, five places each | the opening in the square's right wall has ragged edges |
| `0x34` `0x51` | described by hand for the light, not judged | the huts |
| `0x1C` `0x1D` `0x1E` `0x4D` | not judged; looked at in the game | `0x4D`: the town below the terrace stays a painting on the wall |
| `0x58` `0x70` `0x3E` | not judged; looked at in the game, three to five places each | the pyramid's hall, the ramparts of Ivor Tower, the pipe caves. `0x3E`: some shadows keep a jagged edge that is painted on BG1 |
| `0x5A` `0x01` `0x23` | not judged; looked at in the game, three to five places each | ledge over the river, the swamp hut, the dark cellar. `0x01`: most painted shadows lie on water and stay |
| `0x20` `0x52` `0x44` | not judged; looked at in the game, two to six places each | the forest clearing, the volcano's top, the dark machine hall. `0x52`: the peaks throw square shadows on the sky and the mist |
| `0x6C` `0x03` `0x34` | not judged; looked at in the game | the forest crossing with its well, the mansion's front, Strong Heart's hut |
| `0x56` `0x06` `0x55` | not judged; looked at in the game after the owner's drawing | the pyramid: inner walls are trapezoids of one height with mitred corners, the outside is a stepped pyramid with plateaus; its cracks are paint |

The game uses the separation tile by tile: [tiles.md](tiles.md).

**Space (`shape.json`), used by the game room by room:** all of Nobilia: `0x3A` `0x4C` by hand after the owner's drawing; `0x08` `0x0A`
`0x0B` `0x0C` `0x1C` `0x1D` `0x1E` `0x4D` by the modeller, corrected by hand (podiums, houses, openings). Every other room keeps the general
rule, whose walls stop at 40 pixels. Then `0x58` `0x70` `0x3E`, `0x5A` `0x01` `0x23`, `0x20` `0x52` `0x44`. Then `0x6C` `0x03` `0x34` and
the pyramid: `0x56` `0x06` `0x55`. Next batch: `6f 17 79`.

**Known gaps:** painted shadows are marked in `0x0A` `0x0C` `0x3E` only (`0x04` too, active once its space is described; in `0x70` they are on BG1, which
the game cannot swap). In flat `2d` a dark frame around the throne in `0x4D` may remain. A dark square above
the jug in `0x0C`; crown shadows are hard triangles.

## What the rooms taught

- **A drawing two rooms share must be described alike.** The fire pits' basin was 14 pixels high in one room and 48 in another, a wall
  to the light. `tiles.mts` names such pairs now (`same drawing:`); treetops may differ, their height is not used.

- **Cost:** 12 agents and 1.5 million tokens for six rooms (16 parts of at most 40 x 30 cells). All 116 rooms have 480 parts, so not every
  room can be looked at this way for the same effort.
- **Most of it is not needed.** Rooms share tiles. Chosen by how many new cells each room explains, 24 more rooms cover 83 % of all cells of
  the game and 40 rooms 90 %. In that order (done up to `44`): `04 77 2c 3f 4a 58 70 3e 5a 01 23 20 52 44 6c 03 34 6f 17 79 5d 07 64`.
- **A drawing of one colour means nothing alone:** the bay's plain water is the black void of `0x2C`. It is water beside water only
  ([tiles.md](tiles.md)). Compare the table before and after each batch: a line that vanishes or changes is a room that got worse.
- **A thing on BG2 can go on behind BG1:** the market's baskets behind awnings, the painted monster in `0x77`. The tool keeps the covered
  dots of such a thing when it is told the clean ground there (`behind` or a fill).
- **The ground behind a wall is often drawn.** Where a front wall is on BG1, BG2 goes on behind it. A wall described for both layers drags that
  ground up with it as long streaks; with `"layers": "1"` the ground stays below and is seen over the wall.
- **A crown can lie on both layers.** Nobilia's trees have their rim on BG1 and their middle on BG2. Two things with the same foot, the BG2
  one `cut: "all"`: the game puts both on one sheet and fills the ground below from the cells beside it.
- **A comparison with oneself always passes.** The shot named `game` can hold our own picture when a frame is shown twice. Compare the frame
  dump of a run with the mod against one with `SOE_MAPS3D=0`.
- **Where the ground is far below, a tree's foot is too.** In `0x70` (courtyard at -128) a foot read off the visible crown put the tree behind the
  house it grows in front of: foot = the row where the ground at that depth would be drawn, hidden or not.
- **A beach is level with its water.** A river told as 4 below its sand drew thin dark lines along every cell. Only a drawn rim makes water sunken.
- **A shape is asked only inside its box** (`Reach` in `src/soe_maps3d_tiles.c`). `0x06` has 80 x 82 cells and 60 shapes: asked
  everywhere, each build of the model stopped the game for a second.
- **Where a plateau hides the ground north of it,** its rim goes on the upper sheet (`lift`) with that ground below, 8 pixels past the seam, or
  a thin tear shows. In `0x06` a strip of still water shows behind the lowest rim, seen only by someone flying north of it.
- The judge earns its place: both failures were real and had been called done by the separator.
- Generous rectangles are safe on BG1 only. On BG2 they take the floor with them and tear holes into the plate.
- The agents missed a magnifier. It exists now: `zoom` ([pipeline.md](pipeline.md)).

## Open decisions (the owner's)

- May the descriptions (`things.json`) be published? They are traced from the game's maps, so they stay in `out/`. The table of tiles
  holds hashes and measurements only and is in git.
