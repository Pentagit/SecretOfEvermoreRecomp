---
name: rooms-3d
description: Describe rooms of the game for the 3D maps mod, a batch at a time, with the agents map-separator, map-modeller and map-3d-judge. Use to add a room, repair one, or go on with the next.
---

# Skill: describing rooms

A description says what each part of a room is and how high it stands. Two files per room in `out/renderer/rooms/<room>/`: `things.json` (the five classes,
[classes.md](../../../docs/3d/classes.md)) and `shape.json` (floors, walls, roofs, [shape-language.md](../../../docs/3d/shape-language.md)).
They exist on **one machine only** and are not in git (they are traced from the game's maps); two generated tables carry them into the game.

`<everscript>` below is a built everscript-vscode checkout.

## A batch: three rooms

1. **Choose.** `node tools/renderer/rooms/rooms.mts status`, then *Next* in [progress.md](../../../docs/3d/progress.md): what the owner is
   playing first, then the rooms that explain the most tiles. Take rooms that share drawings together.
2. **Pictures.** `node tools/renderer/rooms/rooms.mts look <room ...> --from <everscript>`. It lists what other rooms already described: paste it.
3. **Separate.** Persona `map-separator`, one per room (large rooms alone). Give it the room, the owner's rules that apply, and the names of known things.
4. **Judge.** Persona `map-3d-judge`, always a fresh one. Fails go back to the separator with its list, twice at most.
5. **Model.** Persona `map-modeller`, then `rooms.mts build` and open `player.png` and `model-<part>.png` yourself.
6. **Tables.** In this order; read the diff: a line that vanished is a room that got worse.
   ```sh
   node tools/renderer/rooms/tiles.mts --from <everscript>     # also names drawings that two rooms describe differently
   node tools/renderer/rooms/shapes.mts --from <everscript>
   node tools/renderer/lab.mts build
   ```
7. **In the game.** `lab.mts go`, `look` (three to five places per room: each floor, each house from behind, each shore) and `flat`: skill `maps3d` §3-4.
   Repair the description by hand where it is a few numbers; do not send an agent for them.
8. **Finish.** `rooms.mts archive <topic> <room ...>`, rows in [progress.md](../../../docs/3d/progress.md), commit the two `.inc` files with the docs,
   push, `lab.mts play`.

A batch costs about a quarter million tokens per room for all agents. Say so before starting many, and stop between batches, not inside one.

## What decides whether a room looks right

The owner drew these; the full list with places is [owner-rules.md](../../../docs/3d/owner-rules.md), the recipes with numbers are in the shape language.

- **A walled place is two outlines:** the inner one is the floor, the outer one the walls' top. Side walls are trapezoids between them.
- **The southern wall and every house have `lift`,** so the floor goes on behind and whoever stands there is hidden.
- **Statues stand on solid blocks** (`deep`, `lid`), pits and wells are cylinders from one ellipse, a tree is one thing.
- **A shore is not described.** Only tiles that are all water are `water`; the game finds the shore dot by dot.
- **The same drawing gets the same description** in every room, or the table drops it.
- **The layer proves nothing.** Collision and layer are hints; the picture decides.

## Traps

- **Never edit a `shape.json` that has a generator beside it** (`0x16` `0x17` `0x1A` `0x48`): a program writes it. Change the program, run it, then the tables.
- **Regenerating the tables without all descriptions deletes rooms** from the game. `status` must list every room the progress page lists.
- **BG1 rectangles may be generous, BG2 ones not:** they take the floor along and leave holes.
- **A plain one-coloured tile** is water here and the void there; it counts as water only beside water.
- **An agent calls its own work done.** Both failures of the pilot were found by the judge, most later ones in the game.
- **`go` can land elsewhere:** some rooms' enter scripts send the Boy on (`0x6F` to `0x6E`). `--wait 100` stops before that, but the picture may still
  fade; otherwise use a save state from play.
