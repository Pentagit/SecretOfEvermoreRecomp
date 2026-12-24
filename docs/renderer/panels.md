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

Rooms: `0x2A` `0x2B` `0x2C` `0x55` `0x56` `0x57`.

- **Backs.** Behind a raised floor or a wall nothing was drawn. The game never shows it, the camera of the 3D view does: each gets an upright back
  with the paint of a front (`kBackOn`).
- **`thick`** on a floor: a slab in the air. Its back reaches down that far only, or a balcony becomes a wall.
- **`sides`** on a ramp: the two upright faces beside it, for stairs that stand free (`kSideOn`).
- Order matters less than cover: ground that no shape names stays a guess, so the first `floor` spans the whole map.
