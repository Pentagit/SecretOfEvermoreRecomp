# Rooms in 3D: every room, described once

The mod [3D maps](../mods/maps3d.md) guesses a room's shape while it runs, from collision and layers. A guess cannot know that a grey
rectangle is a wall and the one beside it a crate. Here every room gets a **description**: what is ground, canopy, fixture, decoration or
a painted character, what lies behind each of them, and how high the ground is. Agents write it by looking at the room, a tool turns it into heights, another agent judges the result.

| Page | Answers |
|---|---|
| [analysis.md](analysis.md) | Why this way: what the ROM gives, what it does not, what was measured |
| [classes.md](classes.md) | **The five classes** and how to tell them apart; why the layers cannot be trusted. The core of it all |
| [shape-language.md](shape-language.md) | How a room is written down: things, plate, shapes. The reference for whoever describes a room |
| [pipeline.md](pipeline.md) | The three agents, the tool, the files, when a room is done, how to go on after a break |
| [tiles.md](tiles.md) | How the descriptions reach the running game: a table by tile graphic |
| [progress.md](progress.md) | Which rooms are done, what was learnt, open decisions |

The older pages stay the reference for what runs in the game today: [the prototype and the camera](../renderer/README.md),
[the general rule](../renderer/world.md), [light](../renderer/light.md).
