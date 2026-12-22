---
name: replay-testing
description: Use before running a MesenCE replay or any sync test of the recomp: pick the test budget (memories, interval), reuse cached MesenCE hashes, bracket a fault frame by frame.
applyTo: "**"
---

# Skill: test sync on a budget

MesenCE is deterministic: a replay's hashes for one ROM, movie and MesenCE build are the same on every run. Treat every
hash MesenCE has produced as **truth**, keep it, and spend CPU only on the recomp side. A change can break one memory in
one frame, so a test that proves "no difference" must look at every memory at every key; that is the detailed tier, and
it is rarely affordable. The aim is the cheapest test that answers the question asked, so more tests run or feedback comes
quickly. Heavy runs go under everscript-vscode's governor (`npm run govern -- -- <cmd>`).

## Steps

1. **Pick the tier** from what the user asks to test (their words decide memories and interval; ask when they give
   neither and the case is not obvious). Done when memories, interval and replays are named.

   | Tier | Memories | Interval | Use |
   |---|---|---|---|
   | scan | WRAM | 10 s (600 keys) | quick feedback on a change, a first look at a new replay |
   | standard | WRAM, VRAM, CGRAM, OAM, ARAM, S-DSP, sound | 1 s (60 keys, compare's default) | a fix before commit; replay 01 (mandatory) |
   | detailed | all, plus picture where it matters | every key (`--verbose`, `--full`) | before a PR or a claim of "identical", and inside a bracket (step 3) |

   A key is one NMI (60 a second, NTSC). The memory that a change can touch decides the list: a sound change needs ARAM,
   S-DSP and sound; a binding's stack writes need WRAM at every key around its calls.
2. **Run against the reference truth, not MesenCE**, when it is already known: record it once
   (`compare.mts mesen recomp <rom> --replay R --regions … [--verbose] --frames N --record F`), then compare every later
   build with `--reference F` and no MesenCE (replay i05 to key 5,212: 76 s with MesenCE, 10 s against the file). A record
   holds one stride and one region list: record at the finest stride and the widest list any later run needs.
3. **Bracket a fault.** A run parts at checkpoint K; the last good one is K − interval. Run only that span again at every
   key with every memory (the earliest key with a difference, and all memories there, is the fault). In a long movie start
   at the checkpoint before it: `checkpoints.mts <movie> --every 10000` (MesenCE plays it once), then `compare.mts --replay
   .cache/compare/checkpoints/<movie>/<movie>@<nmi>.mmo` with the same `--reference`; the states are MesenCE's and stay
   good after a rebuild. Done when the first differing key and its bytes are named.
4. **Keep what was learned**: a new reference record (another stride, region or range) is kept next to the others, never
   thrown away.

## What the tools do today, and what is planned

`tools/compare/compare.mts` (README there): checkpoints every 60th key (every key with `--verbose`), stops at the first
difference and reruns both sides to that key for the bytes; `--record` / `--reference` keep and reuse MesenCE's hashes in
a file you name; starts from a MesenCE save state for movies that have one (`replays/local/05-08`).

Not built yet ([docs/todo/compare-cache.md](../../../docs/todo/compare-cache.md)): the automatic cache in `.cache/compare/`
(gitignored; looked up and extended by every run), an interval in seconds (`--every`) and the automatic frame-by-frame
bracket. Until then do steps 2 and 3 by hand: `--frames` ends a run at the bracket's end.

Traps: one compare per build folder at a time (two runs, or ctest beside a compare, part replay 02 at 17,109); a reference
record from another MesenCE build or harness change is not truth (record again); `--reference` cannot hand over bytes
(run with MesenCE for the bytes of the one bracketed key).
