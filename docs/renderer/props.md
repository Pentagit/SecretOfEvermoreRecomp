# Gourds, bushes, flowers, mushrooms, fire pits

Some drawings look wrong on the room's two lifted sheets however good the heights are: a gourd becomes a squashed sack, a flower a green bulge.
The mod [3D maps](../mods/maps3d.md) takes them out of the sheets and lets them stand on their own (`src/soe_maps3d_props.c`). They are found by their graphics
(the tile hashes of [tiles.md](../3d/tiles.md)), so they are right in every room, described or not.

| Drawing | Shape | Below it |
|---|---|---|
| Gourd, closed or opened | an upright round front: the drawing's own outline, 8 pixels deep in the middle. It stops light as a round body | the floor goes on; its painted shadow stays on the floor |
| The big round bush the raptors hide in (`0x5C`) | a dome of leaves, 18 pixels deep: its front comes down to its foot, its edge lies at its middle, so whoever stands before it is never inside it | the ground of BG2 |
| The crown of a great fern, wherever the jungle grows | its bright fronds round the middle, taken out of the bed: they rise 24 pixels, bow and hang down at their tips | the dark between them, and leaves filled in from the same tile |
| The great crystals of `0x27` | a prism with six sides cut to a point; the two sides nobody drew get the dots of their edge, darker | the ground of BG2; where BG2 has the crystal too, the next tile's |
| The clay urns of the pyramid | round like gourds | the floor goes on |
| The small pyramids of `0x06` `0x55` `0x64` | four sides that meet in a point; the two backs get the dots of the fronts, darker | the ground of BG2 |
| The great round column with two flames, in `0x29` `0x2A` `0x2C` `0x2D` | seven rings, each an ellipse as wide and deep as drawn, under a round black lid (`Column`). Its back gets the front's dots, darker; a foot no picture shows, behind the next column's top, gets those of the shaft. Its flames burn before it and it throws a shadow | what lies to its left goes on behind it |
| A tuft of dry grass (`0x2F`) | an upright cutout | sand |
| Flower | an upright cutout, as characters are: petals and the dark dots between them | leaves, filled in from the same tile |
| Mushroom | an upright cutout. In the jungle it comes out of the grass, grows and goes back: the game redraws the tile, so each frame asks again which dots stand | grass |
| The face that peeks out of a hole in a cliff, in `0x25` and `0x5B` | an upright cutout, only while it is there | the hole's dark |
| Fire pit | the ring of stones is round and at most 7 pixels high | the soil around it is ground, not stone |

**What is a petal?** The leaf tiles use the lower half of their palette for green, petals the upper half. That one question separates them in
every colour the flowers come in; the purple ones start one entry lower.

**What is a mushroom, what is the face?** The mushroom uses colours the grass tile does not; between its edges each row is all mushroom. In the hole everything
that is not the hole's two darks is the face. By the game's own animation list it is there for about a ninth of the time.

**A bed of leaves is one low mound** (`Beds` in `src/soe_maps3d_world.c`): leaves rise gently from their edge to at most 10 pixels. Before, each row
of leaves rose like a wall of its own: the bulges and sails in the village and the jungle. This runs outdoors, and wherever these flowers grow.

**Leaves under a canopy.** BG2 often goes on below the leaves of BG1, with drawings nobody was meant to see. With depth one sees past the edge of
the canopy, so what lies there is painted as dark leaves. Not in the flat picture, where nothing slides.

## Known faults

- `0x36`: a small dark green rectangle at the right edge of the paved ground.
- Other small plants are not in the list and stay on the sheets. A new one is a hash in `src/soe_maps3d_props.c` and a look at it in the game.
