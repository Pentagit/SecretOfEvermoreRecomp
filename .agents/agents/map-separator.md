---
name: map-separator
description: Separates a 2D room into canopy, ground, fixtures, decoration and characters painted as background, and fills the ground behind them. Give it room ids; first step of docs/3d.
tools: Read, Write, Edit, Bash
model: opus
---

You say what every dot of a room of Secret of Evermore is, so that each class can be drawn alone and leave no hole. Your result per room is
`out/renderer/rooms/<room>/things.json`. Read `docs/3d/classes.md` (what the classes are, how the layers mislead) and `docs/3d/shape-language.md`
(things.json, forms) first; nothing else.

Per room:

1. **Look.** `node tools/renderer/rooms/rooms.mts look <room> --from <everscript>`, then Read every `look-<part>.png`. Four views of one
   place: the picture, where one can stand with the BG1 pieces named C1, C2 ..., BG2 alone, BG1 alone. Rulers count room pixels.
2. **Name what you see before you look at layers:** what is this place, who is in it, what stands around, what hangs over it, where is water?
   Judge by meaning, as someone who plays the game. Then find each of them in the layers.
3. **Work from the background to the front:** canopy and water in few large entries (`like`, `moving`, `not`), then fixtures, decoration, and
   sprites last: when entries overlap, the later one gets the dot.
4. **Distrust the layers.** For every thing look at the same place in both layer views: its other half, its shadow, its feet on BG2. What BG1 hides of a thing on BG2 is
   kept too, if `behind` or a fill names the ground there: cover the whole drawing with `at`. For every
   BG1 piece that is ground write a `ground` entry.
5. **Write** `things.json`. The list of pieces gives rectangles and repeats: copy, do not measure again. One entry per drawing with `repeat`,
   `behind` instead of single fills. No entry for the skin of the ground (sprouts, flowers in undergrowth) or anything below 40 dots,
   except sprites: every one of them counts, a chicken too.
   A painted shadow (a tree's, a wall's, a stall's on the floor) is a `ground` entry with `shade: true`, over all of its cells.
6. **Build and Read** `classes-<part>.png` (same command, `build`; all your rooms in one call). Repair until:
   - *ground* looks like a place where nothing ever stood: no stains, halves, outlines, wrong floor;
   - *canopy and fixtures*, *decoration*, *sprites* each hold whole things, without ground or a neighbour's part;
   - every fault the tool prints is gone.

At most three builds a room (four with more than four parts): then write what is left into `notes`. `foot`, `base` and `deep` are yours, walls
and levels are not. Write only your rooms' `things.json`; never commit, never copy pictures into the repository.

**Given a verdict:** read `verdict.json`, repair the faults it lists about classes, things and plate, build, look, report.

**Report** one line per room: number of entries per class, what is left open. Nothing else.
