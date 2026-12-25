# Rooms in 3D: every room, described once

The mod [3D maps](../mods/maps3d.md) guesses a room's shape while it runs, from collision and layers. A guess cannot know that a grey
rectangle is a wall and the one beside it a crate. Here every room gets a **description**: what is ground, canopy, fixture, decoration or
a painted character, what lies behind each of them, and how high the ground is. Agents write it by looking at the room, a tool turns it into heights, another agent judges the result.

**Where the work stands: [progress.md](progress.md).** To work on it, use the skills: `rooms-3d` (`.agents/skills/rooms-3d/SKILL.md`) describes rooms, `maps3d`
(`.agents/skills/maps3d/SKILL.md`) changes the mod and tests it in the game.

## What happens to a room

```text
 on the desk   room from the ROM ─▶ agents and people describe it ─▶ things.json, shape.json ─▶ two generated tables (src/soe_maps3d_*.inc)
                                                                                                    │
 in the game   room from WRAM and VRAM ─▶ described? the table : a general guess ─▶ heights ─▶ light, water ─▶ the game's picture in 3D
```

The game's own dots are the paint, read anew each frame; nothing of the art is stored. A room nobody described still becomes 3D, by the guess.

| Page | Answers |
|---|---|
| [analysis.md](analysis.md) | Why this way: what the ROM gives, what it does not, what was measured |
| [classes.md](classes.md) | **The five classes** and how to tell them apart; why the layers cannot be trusted. The core of it all |
| [shape-language.md](shape-language.md) | How a room is written down: things, plate, shapes. The reference for whoever describes a room |
| [pipeline.md](pipeline.md) | The three agents, the tool, the files, when a room is done, how to go on after a break |
| [tiles.md](tiles.md) | How the descriptions reach the running game: a table by tile graphic |
| [owner-rules.md](owner-rules.md) | What the owner wants to see, and where each rule lives |
| [bugs.md](bugs.md) | What a tester found wrong, room by room, and which rooms were tested |
| [judged.md](judged.md) | Every room beside the game's own picture: its rating and what is left in it |
| [heights/](heights/README.md) | How high every room lies, one small map each, and the spots that look wrong. `tools/renderer/heights.mts` draws them |
| [lessons.md](lessons.md) | What went wrong before, so that it does not again |

What runs in the game: [the mod, its options and checks](../mods/maps3d.md), [the general rule](../renderer/world.md), [light](../renderer/light.md),
[water](../renderer/water.md), [the prototype and the camera](../renderer/README.md).
