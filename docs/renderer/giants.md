# A giant in the room, and tar round it

Bugmuck, `0x67`: a bug as large as a house lies between the rocks. One walks through its hollow legs sideways, under their knees north and south,
and into its body from behind. Guessed walls made torn blocks of it, because nothing in the collision says "dome" or "tube".
`src/soe_maps3d_body.c` builds it instead from its paint and a few lines of `src/soe_maps3d_rough.inc`.

## What the paint says

Everything of the bug has one palette (7) on both layers, the rocks two (4 and 6), mud and tar one (1). So no outline is written down.
Rock that is light is a top, rock that is dark is a face; the light of the stones round about decides.

| Line | Meaning |
|---|---|
| `Giant` | palette of the giant, palettes of the rocks as bits, height of the plateau: the owner says 3 tiles, 48 |
| `Shell` | a part of the body, domed this high: head, middle, rear. How wide it is in each row comes from the paint |
| `Leg` | a hollow leg, its floor this high. The first 64 rows are the tube: 16 of fringe, 16 of ribbed wall, 32 of floor. What the rectangle covers further south is its foot |
| `Limb` | a slanting leg, from 0 at its western end up to this height at its eastern one: the way in from the ground |
| `Ramp`, `Level` | ground that is no rock: the sand that runs down from the plateau |
| `Tar` | the palette the tar is painted with |

## How each part gets its form

- **Rocks.** A top one can walk on is the plateau; one nobody can reach (along the north wall) lies as much higher again. A face stands upright on what
  is south of it. BG2 often goes on with mud behind a rim: it rises with the rim, or a black gap opens beside it.
- **Shell.** Round from side to side, a little lower at its front end. Bright paint rises up to 9 pixels over dark, thorns (BG1) 5 more: so plates and
  thorns take light and throw shadows. Its southern end comes down upright, over the gate as well: a column's foot there is that of the lowest
  paint on both sides of it.
- **Leg.** BG2 is the inside: floor, and a wall that rises behind it. BG1 is the hide: it swells with the root of the distance to its outline, so the front
  rail is a row of pads and the knee a ball. Between body and leg one is still on the body until the first hide of the leg.
- **One floor per place.** Under a knee the path (0) and the leg's floor (48) cross. BG2 decides: where it paints the path one stands at 0. The hide covers
  one there either way.
- **No front leans over.** A front rises at most 3.8 pixels per row of 4, or the picture would fold over itself.

## Tar

It is a liquid, though it is black and does not move (the owner). `FindTar` in `src/soe_maps3d_world.c` takes the palette's colour that fills
whole tiles; bubbles and banks keep their own dots. In `src/soe_maps3d_water.c` it differs from water:

| | Water | Tar |
|---|---|---|
| Moves by itself | wind, currents, falls | never |
| Who wades in it | rings that run far | a dent that sinks back slowly |
| Seen through it | the bed | nothing |
| Surface | ripples | long low folds that lie still, with a dull sheen, and a dark mirror image |

## Known faults

- A withered bush that hangs over a rock's edge is smeared over it (`0x67` at 640,480).
- The body ends in deep shadow under the legs: the game paints black there and our own shadow comes on top.
- Bugmuck's inside (`0x66`) is a green swamp with a palette of its own and still has guessed ground.
