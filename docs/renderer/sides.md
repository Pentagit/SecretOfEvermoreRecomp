# Sides: the faces nobody painted

**Why.** The game shows a wall, a pillar, a machine from the south only. With depth one also sees its western and eastern side, and there is no paint for it.
The sheet ([world.md](world.md)) drew four painted dots out over the whole side: streaks, or a comb of teeth where the wall's foot runs aslant. And where a
sheet ended nothing closed the gap: in the skeleton view a tear, in the picture a black slit. Code: `src/soe_maps3d_side.c`.

It acts in rooms made of a block ([halls.md](halls.md)), and elsewhere only where a line `Side` in `src/soe_maps3d_rough.inc` names a paint. Tried on every
room, it did harm: a fence of `0x49`, the ribs of `0x17`, the armour of `0x0D` and the houses of `0x1C` got the side of some rock or roof nearby. The second try,
the thing's own front mirrored round the corner, was no better either (`0x39` `0x58` `0x35` worse, no room clearly better): out there the net itself is wrong, not its paint.

## 1. A block has no gaps

`M3dSideJoins` reads every column of nodes as a **profile**: how high the block stands at each pixel of depth, and which node that is. Between two
neighbouring profiles stands an upright strip wherever one is higher (`Cut`); within a column `Ends` closes what drops from one row to the next.
So the net is closed by construction, whatever heights the room was given.

| Detail | Reason |
|---|---|
| The profile starts far north of the map with the height of the first row | the block has no edge there; before, one looked in behind its top |
| What only climbs, with no top behind it, has no side | it is as thin as its paint: a banner, a grate |
| A slit of up to four pixels in a profile is filled from the lower side | a step that only climbs has no depth of its own |
| A strip begins four pixels inside the wall it meets | that wall's front leans by the averaged corner of its top: a hair of black remained at every step |
| Corners come from `M3dHallCorner` for ground, cover and strips alike | each took other neighbours, and the edges lay up to four pixels apart |
| Of the four nodes round a corner those count that hang together side by side within ten pixels | a wall and the pillar a step before it are two surfaces |

## 2. What a side is painted with

- **Up to 40 pixels deep (`Round`): its own wall, mirrored round the corner,** dot beside dot, from whichever layer holds it. A step in a cave's wall, the side of a
  pillar or a chest go on without a seam.
- **Deeper: a wall of the same room.** `Find` collects the room's fronts: columns side by side whose feet lie nearly in one row, of one palette. Those that reach the
  top of the block are walls; a bed or a crate before a wall is none, and once gave a whole room its blue side. For each square of eight nodes the material that
  most of the walls round about have is taken, so a side does not change its paint every few tiles. Each front lies in a texture of its own, mirrored so that it goes on for ever.
- **`Side` lines** name a front by hand where the guess is wrong: `0x2D` (the green of pillars), `0x45` (the planks of the throne), `0x51` (rock with a crystal in it).

## 3. Limits

- A side in the strip the mod adds past the map's edge is not joined there: the skeleton view still names tears at that border.
- A door or window near a corner goes round it with the wall.
