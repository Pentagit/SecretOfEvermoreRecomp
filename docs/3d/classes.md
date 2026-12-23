# The five classes

Asked for by the owner on 2026-12-23: from the 2D picture, tell apart what a dot *is*. Everything else (shape, light, moving things) builds on it.

| Class | What | Ask |
|---|---|---|
| `canopy` | tree crowns, leaves, awnings, arches: what is **above the player** | Would the Boy walk underneath it and be hidden? |
| `ground` | earth, cliffs, river beds, floors, stairs, and what a building is made of: walls, roofs, door frames | Would the world have a hole without it? |
| `fixture` | large and there for good, but standing on or lying in the ground: water, waterfalls, huge statues, gates, tree trunks, columns standing free | Does ground go on beneath or behind it, and can nobody carry it? |
| `decoration` | furniture, hides and rugs, tree stump tables, pots, crates, stalls, bushes, straw, campfires, shadows of these | Could someone take it away? |
| `sprite` | people and animals painted as background: guards, goats, chickens, market people | Is it alive? |

The first question answered with yes decides, from bottom to top: `sprite`, then `canopy`, `decoration`, `fixture`, and what is left is `ground`.

**The skin of the ground stays ground:** grass, sprouts and flowers in the undergrowth, stains, cobbles, roots, moss. They have no outline of their
own and no height worth showing. A bush or plant counts as a thing when it stands free and is a tile high or more.

A thing of two classes is two entries: a palm's crown is `canopy`, its trunk `fixture`; a stall's awning is `canopy`, its counter `decoration`,
the seller `sprite`, the wares `decoration`.

## The layers are a hint, never the answer

BG1 is drawn in front, so artists put things there. But a tile is a block of 16 x 16 and has one layer, so BG1 also carries whatever else
was convenient. Seen so far:

| BG1 or BG2 holds | Where | Really |
|---|---|---|
| a patch of undergrowth on BG1, amid the canopy | `0x5C` at 192,0 | ground |
| rounded edges of the clearing's floor on BG1 | `0x36` | ground: two floors had to meet inside one tile |
| the outer ring of a hut on BG1, its middle on BG2 | `0x25` | ground, both |
| lower halves of baskets, carts and counters on BG2 | `0x0A` | decoration |
| dark patches on BG2 below beds, stalls and crates | `0x0C`, `0x0A` | their shadow, decoration |
| water on BG1 beside water on BG2 | `0x4C` at 240,320 | fixture, both |

Hints that add up: BG1 whose colours and pattern run on into BG2 beside it is a technical patch. BG1 with its own dark outline is a thing. BG1 over
*walkable* dots that hides the player is canopy, or the upper part of something standing further south. Leaves over blocked ground are canopy when BG2
goes on beneath them. An outline that stops dead at a tile's edge goes on in the other layer.

So the tool asks about **every** BG1 dot that lies over painted BG2: an entry has to claim it, even if only to say `ground`.

## The result

`build` writes one picture per class, `layer-canopy.png` to `layer-sprite.png`: the size of the room, transparent where the class is not.
`layer-ground.png` has no holes; what was behind things is filled. All five over each other are the room again.
