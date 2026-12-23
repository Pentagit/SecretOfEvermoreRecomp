# Progress

How to go on: `node tools/renderer/rooms/rooms.mts status`, then [pipeline.md](pipeline.md).

## Rooms

| Room | Separation | Note |
|---|---|---|
| `0x5C` `0x4C` `0x0C` `0x36` | passed | pilot |
| `0x25` | passed in the second round | pilot; 73 cells where the ground still differs from the picture |
| `0x0A` | **open**: failed the first round (parrots and cages cut in half, stains on the plate), was repaired, not judged again | 58 such cells |
| `0x34` `0x51` | described by hand for the light, not judged | the huts |

No room has a described structure (`shape.json`) yet: that step comes after the separation. The game uses what is there already, tile by tile: [tiles.md](tiles.md).

## What the pilot taught

- **Cost:** 12 agents and 1.5 million tokens for six rooms (16 parts of at most 40 x 30 cells). All 116 rooms have 480 parts, so not every
  room can be looked at this way for the same effort.
- **Most of it is not needed.** Rooms share tiles. Chosen by how many new cells each room explains, 24 more rooms cover 83 % of all cells of
  the game and 40 rooms 90 %. In that order: `04 77 2c 3f 4a 58 70 3e 5a 01 23 20 52 44 6c 03 34 6f 17 79 4d 5d 07 64`.
- The judge earns its place: both failures were real and had been called done by the separator.
- Generous rectangles are safe on BG1 only. On BG2 they take the floor with them and tear holes into the plate.
- The agents missed a magnifier. It exists now: `zoom` ([pipeline.md](pipeline.md)).

## Open decisions (the owner's)

- May the descriptions (`things.json`) be published? They are traced from the game's maps, so they stay in `out/`. The table of tiles
  holds hashes and measurements only and is in git.
