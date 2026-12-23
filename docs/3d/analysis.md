# Analysis: from a 2D room to a 3D one

Measured on 2026-12-23 over the 122 rooms that show a place (not `0x15`, `0x50`, and nothing above `0x7B`).

## 1. One height per dot is the whole model

The game draws a point at east `x`, height `y`, south `z` at picture row `z - y` ([why](../renderer/README.md)). So a picture dot with a
height is a point in space: `z = row + height`. Everything the fixed camera can see is described by **one height per dot**, with the
picture itself as texture. That makes the job small:

| In the picture | Its heights |
|---|---|
| floor | the same everywhere |
| upright wall | one more per row upwards, from its foot |
| ramp, a wall drawn at an angle | a slope between two places |
| something steeper than that | impossible: the dot below would be in front of it |

Two consequences:

- **The game's own view proves nothing.** Any heights give the original picture back. A wrong shape shows only from another angle, so a
  model is always judged from the side.
- **A drop in height going down the picture needs a wall drawn in between.** Where none is, one of the heights is wrong. A machine finds this.

What one height cannot hold is what lies *behind* something. That needs a second picture: the room without its things.

## 2. Things and the plate

The **plate** is the room with everything loose carried out. A thing then stands in front of it as a sheet of its own, and nothing
tears when the camera moves.

The layers give much of it, but **a layer is not a meaning**:

| What was found | Example | Consequence |
|---|---|---|
| Things on BG1, floor complete behind | the statues of `0x4C`, the bushes of `0x5C` | carry BG1 away, done |
| BG1 with nothing painted behind it: 42 % of all visible BG1 dots | mostly black surrounds and tree cover, but also gate frames and furniture | what one can see behind must be filled |
| One thing cut between both layers | the crates of `0x0C`, the huts of `0x25` | take dots from BG2 as well: those that differ from the clean floor |
| Things on BG2 only | small plants, shadows, fences | the floor behind exists only as the same tiles elsewhere in the room |
| A shadow painted under a thing on BG2 | dark patches below the beds of `0x0C` | it belongs to the thing: fill it, or it stays behind as a stain |
| Structure on BG1 | the slanted buttresses and the gate of `0x4C`, roofs | not everything on BG1 is a thing |

The ROM never says which case holds. A look at the picture does, in a second. That is why agents do this part.

**Where a hole is filled from:** the same floor nearby, whole tiles away, so its pattern continues. An opened gourd is the one place the
ROM knows both states: with and without.

More such cases, and the classes that came of them: [classes.md](classes.md).

## 3. Sprites that are none

People and animals who never leave their place are often painted as background: the innkeepers of `0x0C`, the guards of `0x4C`, goats
and chickens. To a player they are characters, so they must stand up like characters: a flat card on their feet, never a bump in the
floor. Signs: a drawing in a character's proportions and palette; tiles that move while they block the way.
Moving tiles alone do not decide: outside the large liquids 3,412 cells move, and 1,128 of those only on BG2: water edges, flames, displays, people.

## 4. What tells a height

| Source | Tells | Does not tell |
|---|---|---|
| Collision | where the floor is, to the dot | how high it is |
| Stairs (32 rooms) | which side is higher; by how much, at a guess of half a dot per row | anything in the other 90 rooms |
| Plane bits | who can meet whom | height ([measured](../renderer/world.md)) |
| BG1 priority | what covers the player, so what is nearer | by how much |
| The drawn face of a wall or cliff | **the height exactly**: an upright face of 48 rows is 48 high | – |

The last row carries most rooms, and only seeing can use it: one has to recognise where a face starts and ends.

## 5. Repetition

9,883 loose BG1 pieces are 4,055 different drawings, and 304 drawings occur in more than one room; these make up 3,117 of the pieces.
So a thing is described once: the tool finds the same tiles again, in the room and in every later room.

## 6. Why not a height per dot from a depth network, or free meshes?

- A network trained on photographs expects perspective. This art has none, and its proportions are not real ones. Not tried.
- A free mesh can be wrong in every way and needs texture coordinates. Here a description is a page of text: it can be read, compared,
  repaired in one place, and can never lose a dot of the original.
