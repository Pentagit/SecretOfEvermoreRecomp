# Halls: rooms stamped into stone

**Why.** Many rooms of act 2 are cut out of one block of brick (the owner's picture of them): the stone goes up to the ceiling everywhere, only the rooms and passages
are missing, with upright sides and all nearly equally deep. The drawing shows only the walls that face us. The rest is black, and black says
nothing about a height, so the general rule made slopes and lost the hidden passages.

A line `Hall` in `src/soe_maps3d_rough.inc` names the area and the depth. Rooms: `0x24` (64 px), `0x29` and `0x2D` (104 px). Code: `src/soe_maps3d_hall.c`.

| Rule | Reason |
|---|---|
| Whatever is no floor and hangs together with at least 64 black nodes is stone, as high as the block | a pillar or an urn in the room is no part of it |
| Its sides are upright faces with the paint of the best wall that faces us; dark where there is none | the game never drew them |
| A floor of fewer than 80 nodes is none | flames move, so their tile was taken for floor and cut holes into the stone |
| A pillar is one piece on one foot | several heights on one sheet buckle |
| A hidden passage is a floor like any other | one walks inside the wall, between two upright sides |
| The chasms between the halls are pieces of `Gap` ([terraces.md](terraces.md)), laid after the stone | no colour says where they end |
| South of a floor the ground goes on dark (`M3dHallGaps`) | otherwise one looks through a slit into nothing |
