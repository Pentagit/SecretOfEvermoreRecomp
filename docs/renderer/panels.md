# Panels: flat pieces on a plane of their own

**Why.** The room's two sheets are nets with a knot every 4 px ([world.md](world.md)). A net bends: a painted person hung over the counter like a cloth, and a slanted edge became
steps. A panel is a piece of the drawing cut out along its real outline and put on one plane. Its edges are straight and it cannot bend.

| Used for | Who says so |
|---|---|
| Painted animals and people (`kM3dCreature`), in every room | found: each cluster of such tiles is one upright card on its lowest row, like the Boy |
| Buttresses, gate slabs, the parts of a statue, tree crowns before their trunk | described: `panels` in the room's `shape.json` ([language](../3d/shape-language.md)) |

Code: `src/soe_maps3d_panel.c`. `M3dPanelsFind` collects them, `M3dPanelsModel` cuts each into triangles (edges at most 16 px, or the
camera's depth bends them) with the drawing as texture.

| Rule | Reason |
|---|---|
| A dot that belongs to a panel leaves its sheet; the ground or roof behind goes on there (`M3dPanelUnder`) | otherwise it shows twice |
| A seller's card starts at the counter's top | the feet are hidden, so the lowest row seen lies there |
| A tree is two flat pieces, crown a little nearer than the trunk | the owner's "pseudo 3D": they shift against each other as the camera moves |
| `bow` bends a panel towards the viewer, level across its foot | round pillars and bellies of statues |
| `round` is a column: upright, its middle nearer by that much, the foot said for its sides | a bowed panel leans like a cushion; a pillar must stand on its socket |
| Where the old sheet is level with a card or nearer, nothing is painted there | it covered the card: painted people had a hole in the middle |

## Rooms of exact pieces

**Why.** A temple is a pile of blocks. On the net its stairs waved, its slabs drooped at the edge and its back was open. With `"planes": true` in
`shape.json` every raised `wall`, `ramp` and `floor` of the room is an exact flat piece, drawn from a sheet of its own; the bent sheets leave those dots out.
Hidden ground at a deep shaft (sides nobody ever drew) is dark, not the floor beside it (`OverShaft`).

Rooms: `0x2A` `0x2B` `0x2C` `0x55` `0x56` `0x57`, and over a dark depth `0x16` `0x17` `0x1A` `0x48`.

- **Backs.** Behind a raised floor or a wall nothing was drawn. The game never shows it, the camera of the 3D view does: each gets an upright back
  with the paint of a front (`kBackOn`).
- **`thick`** on a floor: a slab in the air. Its back reaches down that far only, or a balcony becomes a wall.
- **`sides`** on a ramp: the two upright faces beside it, for stairs that stand free (`kSideOn`).
- Order matters less than cover: ground that no shape names stays a guess, so the first `floor` spans the whole map.
- **At most 1024 pieces a room** (`kMaxPanels`): raised walls, ramps, floors, panels and things together. `0x16` had 605 when the limit was 512, and what was over it lay flat on the
  ground without a word: teeth on the water. `shapes.mts` now stops with an error instead.

### Bridges and platforms over a dark depth

**Why.** Bone bridges (`0x16` `0x17`), stairs between pillars (`0x1A`) and cabins on legs (`0x48`) stand over black. The general rule let the black fall away beside each
path cell by cell; every rib, tooth and rim hung between two depths. These four rooms had 114,000 jumps, now 2,400.

1. **The first shape is the depth:** one `floor` for the whole map, far down. Ground deeper than 100 (`kAbyss` in `src/soe_maps3d_world.c`) is black, and nothing is filled in there: the usual fill
   of small holes copied scraps of the bridges down into it, which floated under them like ghosts. `0x48` has real ground below its cabins instead: that ground is 0 and the cabins stand at 128.
2. **What one walks on** is a `floor` with `lift` and `stand`: `lift` puts it on a piece of its own, `stand` tells the camera and the characters that somebody is up there. Without `stand` the Boy walks in the depth.
3. **Where BG1 covers the way** (an arch, a tunnel of glass) the ground below it needs a hidden level too: a `floor` on layers `"1"` with `stand`, without `lift`, **before** the raised pieces.
4. **What hangs** below an edge (webs, fringes, the face of a bridge) is a `wall` whose foot is one row above its last row, and whose `base` is the bridge's height less the rows it hangs. One row nearer or
   further and a hairline of black shows between floor and fringe.
5. **What stands** on an edge (teeth, claws, posts, animals) is a `panel` with its foot on that edge. Level with the floor they lay on it like a pattern.
6. **What the raised pieces uncover** is cleaned: `clean` with `behind`, cell by cell, like one cell that is black. A room has 700 to 3,300 such cells, so a program writes them.
7. **Cut a raised floor where the wall in front of it begins.** The floor of `0x16` ran on under its southern wall and swallowed it: `flat` showed 10.7 % instead of 0.67.

**Such rooms are written by a program, not by hand.** They are one drawing repeated: `0x48` is 4 x 4 times one cabin, `0x17` is alike on both sides of x 232. For the bone rooms every *cell* of each layer gets a
word (`floor` `face` `fringe` `teeth` `side` `beast`), and the program makes the pieces from the words. What `0x17` taught it, by the tiles' graphics, named most of `0x16`. The programs lie
beside the descriptions, `out/renderer/rooms/<room>/gen.mts`, on the one machine that has those: change the program and run it again, never its `shape.json`.
