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
| `0x34` `0x51` | described by hand for the light, not judged | the huts |

The game uses this tile by tile: [tiles.md](tiles.md).

**Space (`shape.json`), used by the game room by room:** `0x3A` and `0x4C`, by hand after the owner's drawing. Next: the rest of Nobilia
(`08 0b 0a 0c`, then `1c 1d 1e 4d`). Every other room keeps the general rule, whose walls stop at 40 pixels.

## What the rooms taught

- **A drawing two rooms share must be described alike.** The fire pits' basin was 14 pixels high in one room and 48 in another, a wall
  to the light. `tiles.mts` names such pairs now (`same drawing:`); treetops may differ, their height is not used.

- **Cost:** 12 agents and 1.5 million tokens for six rooms (16 parts of at most 40 x 30 cells). All 116 rooms have 480 parts, so not every
  room can be looked at this way for the same effort.
- **Most of it is not needed.** Rooms share tiles. Chosen by how many new cells each room explains, 24 more rooms cover 83 % of all cells of
  the game and 40 rooms 90 %. In that order (done up to `4a`): `04 77 2c 3f 4a 58 70 3e 5a 01 23 20 52 44 6c 03 34 6f 17 79 4d 5d 07 64`.
- **A drawing of one colour means nothing alone:** the bay's plain water is the black void of `0x2C`. It is water beside water only
  ([tiles.md](tiles.md)). Compare the table before and after each batch: a line that vanishes or changes is a room that got worse.
- **A thing on BG2 can go on behind BG1:** the market's baskets behind awnings, the painted monster in `0x77`. The tool keeps the covered
  dots of such a thing when it is told the clean ground there (`behind` or a fill).
- The judge earns its place: both failures were real and had been called done by the separator.
- Generous rectangles are safe on BG1 only. On BG2 they take the floor with them and tear holes into the plate.
- The agents missed a magnifier. It exists now: `zoom` ([pipeline.md](pipeline.md)).

## Open decisions (the owner's)

- May the descriptions (`things.json`) be published? They are traced from the game's maps, so they stay in `out/`. The table of tiles
  holds hashes and measurements only and is in git.
