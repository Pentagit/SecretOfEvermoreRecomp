# Gourds, bushes, flowers, mushrooms, fire pits

Some drawings look wrong on the room's two lifted sheets however good the heights are: a gourd becomes a squashed sack, a flower a green bulge.
The mod [3D maps](../mods/maps3d.md) takes them out of the sheets and lets them stand on their own (`src/soe_maps3d_props.c`). They are found by their graphics
(the tile hashes of [tiles.md](../3d/tiles.md)), so they are right in every room, described or not.

| Drawing | Shape | Below it |
|---|---|---|
| Gourd, closed or opened | the same body everywhere: an upright round front: the drawing's own outline, 8 pixels deep, its belly right over its foot, so it hides nobody who stands before it. It stops light as a round body | the floor goes on; its painted shadow stays on the floor |
| The big round bush the raptors hide in (`0x5C`) | a dome of leaves, 18 pixels deep: its front comes down to its foot, its edge lies at its middle, so whoever stands before it is never inside it | the ground of BG2 |
| The crown of a great fern, wherever the jungle grows | its bright fronds round the middle, taken out of the bed: they rise 24 pixels, bow and hang down at their tips | the dark between them, and leaves filled in from the same tile |
| The great crystals of `0x27` | a prism with six sides cut to a point; the two sides nobody drew get the dots of their edge, darker | the ground of BG2; where BG2 has the crystal too, the next tile's |
| Urns with two handles, wide pots with a lid, the metal bowls of act 4 | round like gourds, the same body wherever one stands. Each look of a kind (closed, open) is named in `kVessels`: a look nobody named is a piece of ground, and rock and floor beside it moved when it was opened | the floor goes on; behind an altar only the upper half shows |
| Chests | a front, a flat lid as deep as it is drawn; the open lid stands on the back edge | the floor and the wall go on |
| The small pyramids of `0x06` `0x55` `0x64` | four sides that meet in a point; the two backs get the dots of the fronts, darker | the ground of BG2 |
| The great round column with two flames, in `0x29` `0x2A` `0x2C` `0x2D` | seven rings, each an ellipse as wide and deep as drawn, under a round black lid (`Column`). Its back gets the front's dots, darker; a foot no picture shows, behind the next column's top, gets those of the shaft. Its flames burn before it and it throws a shadow | what lies to its left goes on behind it |
| A tuft of dry grass (`0x2F`) | an upright cutout | sand |
| Flower | an upright cutout, as characters are: petals and the dark dots between them | leaves, filled in from the same tile |
| Mushroom | an upright cutout. In the jungle it comes out of the grass, grows and goes back: the game redraws the tile, so each frame asks again which dots stand | grass |
| The face that peeks out of a hole in a cliff, in `0x25` and `0x5B` | an upright cutout, only while it is there | the hole's dark |
| Clipped hedge (`0x19` `0x76`) | a solid block with rounded shoulders, 1.7 times as high as drawn, or one would look over it (the owner's wish; seen flat it is as drawn). Its sides nobody drew are its own leaves, dark (`src/soe_maps3d_hedge.c`) | lawn; a tree's crown stays above it |
| Signpost in the dark wood (`0x22`) | an upright cutout, 2 pixels thick (`src/soe_maps3d_block.c`) | leaves from the same tile |
| Fire pit | the ring of stones is round and at most 7 pixels high | the soil around it is ground, not stone |

**What is a petal?** The leaf tiles use the lower half of their palette for green, petals the upper half. That one question separates them in
every colour the flowers come in; the purple ones start one entry lower.

**What is a mushroom, what is the face?** The mushroom uses colours the grass tile does not; between its edges each row is all mushroom. In the hole everything
that is not the hole's two darks is the face. By the game's own animation list it is there for about a ninth of the time.

**A bed of leaves is one low mound** (`Beds` in `src/soe_maps3d_world.c`): leaves rise gently from their edge to at most 10 pixels. Before, each row
of leaves rose like a wall of its own: the bulges and sails in the village and the jungle. This runs outdoors, and wherever these flowers grow.

**The wood round a clearing is one bank** (`Woods`, same file). There a bright band of leaves ends in the dark of the wood. Guessed cell by cell it was a hill in steps, up to 96 pixels, with its paint
hanging in blades (`0x27`: 19,781 jumps, now 572). Now it rises gently from the open ground to 18 pixels where the dark begins. Leaves on BG1 lie on that bank, one whole drawing at a time, unless a
twentieth of the drawing hangs over floor: that is a crown one walks under. It runs outdoors, in rooms nobody described, without cliffs.
Two numbers matter: the slope (`kBank`, 0.45) and the height (`kWood`, 18). As high as the canopy, 44, it looked right in the skeleton and wrong in paint: a bank that steep pulls every leaf long.

**Leaves under a canopy.** BG2 often goes on below the leaves of BG1, with drawings nobody was meant to see. With depth one sees past the edge of
the canopy, so what lies there is painted as dark leaves. Not in the flat picture, where nothing slides.

**Named by a line of the room** ([world.md](world.md) §4), because no graphic tells it: a `Block` is a cuboid with the drawing on its top and front (the slab before the bridge in `0x1F`, the
table of `0x0E`; one walks on the slab). A `Card` is an upright cutout (chairs, bowls on the table). A statue is a `Card` in its palette, on a `Block` if it has a plinth (`0x19`, `0x2B`): with a height and colours the ground beside it goes on behind it, because the artist left filler there. With the number -1 it hangs three pixels before the wall it is painted on, and the stone beside it goes on behind it: the flags of act 3's castles, the displays of `0x45`.
What hangs 32 pixels high or more and is wider than tall (the rope over the river of `0x07`: a `Tube`) throws no shadow; it was a wall's.

**Trees and woods** (`soe_maps3d_tree.c`). A crown lies partly on BG1, partly on BG2, so on two sheets it tore into squares. But a room's trees have a palette of their own: a `Tree` line gives a rectangle and that palette, and what has it on either layer stands upright on the lower edge, the trunk's foot. Behind it the nearest plain ground goes on. With a number the line is a wood: rows so high stand one behind the other. Single trees win over a wood's line, so give a trunk in a glade its own. Each tree also carries the leaves right over it, so no gap opens between two rows. What goes on behind it is
the nearest plain ground, never water, and leaves if they are as near as anything (`GroundOf`): trees on a bank stood on squares of river, trees in the undergrowth on squares of sand.
The suits of armour there are plain cards. A number above 0 lifts it: that many rows south of its lower edge stands what carries it (the torches at the free pillars of `0x71`: holder on BG1, flame on BG2, each named by its palette). A `Tube` is a pipe (`0x14`, the walls of `0x46`; 48 pixels wide it is one of the giant ones, `0x75`): cut out along its outline and swollen with the
distance to that outline, as a circle is, so a bend is as round as a straight piece. All three keep each dot where the game paints it, seen from straight above: what comes towards
us rises by as much.

**The dark wood** (`0x1F` to `0x22`, `src/soe_maps3d_wood.c`; the bark's graphics say that a room is this wood). All of it is on BG2, trees and path alike, so it was one carpet. Trunks are half round and stand
on their roots, the trees far behind are one upright row, and the undergrowth is a bank 28 pixels high with an upright southern edge;
the meadow one walks on stays 3 pixels high, or the bank would look low. A bank and a trunk darken the ground around their feet (`Shade`): the drawing itself is so dark that height alone does not show.
Bark that runs on for more than a screen's height has no foot (a tree cut off by a maze piece's edge): a round ridge, 36 pixels high. The palette tells bark from leaves (flowers have the bark's too, but one can walk on them), and in the leaves' palette the first six
colours are undergrowth, the others the grass one walks on. In `0x1F` all of these share one palette: there only the bark's own graphics count.

**Who lives in the well** (`0x6D`, `src/soe_maps3d_boss.c`). The boss is a drawing on BG1. It stands upright on its lowest row, and each of its parts (`Body`: shell, neck, claws, head) swells out by
itself, bright paint a little more. Behind its back the sheet is cut. The `Grate` lies level, 12 pixels above the water, and who walks there walks on it.

## Known faults

- Hedges: a few blades of grass between the leaves are the lawn's, not those painted there (1.6 to 1.7 % of the dots in `flat`).
- `0x76`: the purple crowns that grow together into a wood still tear.

- `0x36`: a small dark green rectangle at the right edge of the paved ground.
- Other small plants are not in the list and stay on the sheets. A new one is a hash in `src/soe_maps3d_props.c` and a look at it in the game.
