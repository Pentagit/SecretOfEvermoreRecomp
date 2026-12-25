# Native, Interpreted, C: What Runs the Game

Four kinds of code can run a routine of Secret of Evermore here, and "native", "generated", "bound" and "C" are easily mixed up.
This page explains them, the steps from one to the next, what we have researched, what is still worth researching, and what is
not. How far each number is: [progress.md](progress.md).

**In short:** every recorded routine has C, and the game plays exactly like the reference with it. The goal "everything in C" is
reached as far as it is useful. What is left is making that C readable and proving more of it, not raising a percentage.

## 1. The four kinds of code

| Kind | What it is | Where it comes from | May we ship it? | A person can read it? |
|---|---|---|---|---|
| **ROM code, interpreted** | snesrecomp reads the 65816 instructions from the player's ROM one by one while playing | the player's ROM | yes, the ROM bytes are not in it | as assembly |
| **Generated C** ("compiled") | snesrecomp translates the ROM into C before the build, one block per instruction | `tools/regen.sh` → `src/gen/`, from the player's ROM | **no**, it is the ROM in another form; never in git | no |
| **Bound C, drafted** | our C for one routine, written by a tool from the assembly: exact, with names where memory has one | everscript-vscode `tools/c-to-rom/draft.mts` → `src/bound-c/` | yes | hardly |
| **Bound C, written by hand** | our C for one routine, as a person would write it | everscript-vscode `reconstructed-c/` → `src/bound-c/` | yes | yes |

- **Native** means "not in the interpreter": generated C plus bound C. It says nothing about readable.
- **Bound** means the routine's entry is connected to our C (one name in `recomp/bindings.txt`). When the game calls the
  routine, our C runs *if it may* (§3); otherwise the ROM's code does.
- **Decompiled** is the word others use for C that a compiler turns back into the original ROM. We do not do that (§6).

The PPU, the sound chip and DMA are emulated in every case. Graphics, maps, text and scripts always come from the player's ROM.

## 2. The two builds

| | Native build | Small pack |
|---|---|---|
| Runs | generated C, bound C, a trace of interpreter | bound C, and the interpreter for everything else |
| Who can have it | whoever builds it from their own ROM (5 GB, 20 minutes) | everyone: a 4 MB download |
| What bound C is good for | readable, moddable code; speed hardly changes | **speed too:** each routine in C is work taken from the interpreter |

On replay 01 the small pack runs at 405 frames/s with our C and at 285 without it. That is the one place where a player
notices the C. How it is built: [small-pack.md](small-pack.md).

## 3. When bound C runs, and why it never reaches 100 %

The engine does as much work per frame as fits, so C that takes a different time changes the game. Two rules follow
([game-rtl.md](game-rtl.md) §4b):

1. **C charges the ROM's exact time.** Marks in the C (`SOE_AT`) say which instructions it stands for, and their clocks are added up.
2. **C runs only where nothing can interrupt it.** It is one step for the emulated machine. If the frame interrupt, a DMA halt or the
   end of a time slice would fall inside, the ROM's code runs instead.

So every call of a bound routine ends in one of three ways (small pack, 2026-12-25, without the two wait loops):

| | Replay 01 | Replay 02 |
|---|---:|---:|
| ran to its end as C | 62 % | 70 % |
| started as C, handed over to the ROM's code at a call inside it | 26 % | 18 % |
| not started: too little time before the next stop | 12 % | 11 % |

`per_frame_field_tick` shows it best: it starts as C in 95 % of the frames and never ends as C, because the frame's interrupt always
comes inside it. A higher C share now needs C that can be interrupted (§5), not more C.

## 4. The steps

For one routine:

| Step | What is gained | Where it stands |
|---|---|---|
| 1. Recorded: the game was seen running it, with its register widths | it can be translated correctly | 1,448 routines, 90 % of the ROM |
| 2. Generated C | it runs without the interpreter, in a build from one's own ROM | done |
| 3. Drafted C, bound | it runs in the small pack without the interpreter; it is ours to publish | done: with step 4, every recorded routine but the first five instructions after power-on |
| 4. Readable C | people can understand, change and mod it | 28 % is written by hand, the rest is drafts; how much of the 28 % reads well has not been rated |
| 5. Proven: a deliberate bug in it is caught by a replay | the tests are known to look at it | 9 % |

For the whole game:

| Level | Meaning | State |
|---|---|---|
| **L1** Every routine has C, the ROM's code steps in where C may not run | what we have | **reached** for binding; steps 4 and 5 are open |
| **L2** Nothing but C runs | needs C that an interrupt can enter (§5) | not started; needed only for a port to a system where the interpreter is too slow |
| **L3** C without the 65816's leftovers (flags, stack bytes nobody reads) | the C reads like a new program, but memory is no longer equal byte for byte | owner's decision (§7) |

How to bind, prove and rewrite a routine: skill `c-bindings` here, `docs/recomp/c-strategy.md` and skill `c-style` in everscript-vscode.

## 5. Research

### Answered

| Question | Answer | More |
|---|---|---|
| Can the recomp play exactly like an accurate emulator? | Yes: every memory, picture and sound state equals MesenCE at every frame of the committed replays | [progress.md](progress.md), [research/mesence-parity-lessons.md](research/mesence-parity-lessons.md) |
| Can all code run without the interpreter? | 99.75 %. When last broken down (2026-11-04) the rest was mostly single instructions at the entries of bound routines | [progress-internal.md](progress-internal.md), "Native share" |
| Can C replace a routine without anyone noticing? | Yes, with the ROM's time charged from marks. C may call ROM code and do I/O | [game-rtl.md](game-rtl.md) §4b |
| Can a tool write that C? | Yes, exact but unpolished. It closed the gap from 435 to 1,128 generic bindings in one go | everscript-vscode `docs/reverse-engineering/c-to-rom.md` §10a |
| Can we ship the game without generated code? | Yes, the small pack | [small-pack.md](small-pack.md) |
| Does C make it faster? | The small pack 1.4 times. The native build hardly: in the profile of 2026-11-03 half its time went into drawing the picture, a few percent into game code | [progress-internal.md](progress-internal.md), "Speed" |
| Can our C be compiled back into a SNES ROM? | It builds, but it is another program: a routine takes 7 to 60 times the instructions, and any difference in time makes the game drift from the original for good | everscript-vscode `docs/reverse-engineering/c-to-rom.md` §7a, §10b |
| Do others have a better way? | Lufia II Recompiled binds 2,307 routines and met the same limit: what stays interpreted "is not missing C". Mega Man X Recompiled tried to run the game's threads as C and went back | [research/c-port-design.md](research/c-port-design.md) §3, [research/lessons-from-mmx-and-lufia2.md](research/lessons-from-mmx-and-lufia2.md) |

### Worth doing, in this order

| | What | Why | Done when |
|---|---|---|---|
| 1 | **Reach the 20 bindings nothing has tested:** loading a save, shop prices, script calls with arguments ([list](progress-internal.md#every-recorded-routine-in-c-2026-12-24-1128-generic-rows)) | a mistake there would reach players unseen | a replay from power-on that saves, loads and shops is in sync; each row ran or was compared |
| 2 | **Three drafts that differ from the ROM on made-up inputs** (`entity_collision_check`, `cgram_animated_palette_timer_tick_and_step`, `projectile_particle_frame_tick_or_expire`) | the hand-written C before them did not; recorded inputs are all equal | explained as impossible inputs, or fixed in the generator |
| 3 | **Readable C, one subsystem at a time**, starting with what modders ask for | the only step that makes the C useful to people | a subsystem has no draft left and is still in sync |
| 4 | **Profile the small pack, also on a slow machine** | only an Apple M4 was measured. If it is fast enough everywhere, nothing below is needed | numbers for one weak PC, and where the time goes |
| 5 | **C that can stop and go on at a mark**, first for the routines that hand over most (`sub_8FA162`, `sub_8FA0FB`, `sub_8F9F49`, `entity_anim_frame_advance_step`) | the one lever left for the small pack's C share, and the way to L2 | only if step 4 shows a need; design: [research/c-port-design.md](research/c-port-design.md) §4.5 |
| 6 | **Code the recording never saw** (about 10 % of the ROM, assets included) | it runs in the interpreter, correct but untested | new recordings; never a goal of its own |

Smaller open work: a build report (per routine: C, generated or interpreted, how often), and `anim_start_record`, whose helper never runs its C.

### Not worth researching

| Goal | Why not |
|---|---|
| **100 % of the instructions as C, for the number** | the rest is C that hands over around interrupts, not missing C; and the share counts loops that only wait (§3, [progress.md](progress.md)) |
| **The last 0.25 % interpreted in the native build** | no player and no test sees it; the interpreter is exact |
| **C that compiles to the original ROM, byte for byte** | no compiler produces these routines (§6), so the C would have to be bent until it is assembly again. The assembly export already rebuilds the ROM byte for byte |
| **The whole game as compiled C on a real SNES** | several times too slow, and it drifts from the original. Single routines for ROM hacks remain useful |
| **The game's script threads as threads of the host** | Mega Man X Recompiled built that and removed it. The game keeps each thread's position in its own memory; a `switch` on it does the same |
| **Making the documented C faster or nicer than the ROM** | it documents the original; changes are mods |

## 6. Why not a "real" decompilation

A matching decompilation (as for some N64 games) recovers the C the developers compiled. Evermore's engine
looks written in assembly: its routines jump into each other, share endings and return past their callers. We know of no C source
to match, so our C is judged by behaviour: same memory, same time.

## 7. Open decisions (owner)

| | Question | Suggested |
|---|---|---|
| Q1 | May C one day stop writing bytes nobody reads (L3), or does it stay equal byte for byte? | stay equal: it is what makes every check possible |
| Q2 | Is L1 enough, or is a build of nothing but C wanted (L2)? | L1, until step 4 shows a machine that needs more |
| Q4 | Does the C stay in everscript-vscode, or get a repository of its own? | stay |
| Q5 | Does a binding count as proven when only a local recording reaches it? | yes, with the recording named |

Settled: the framework is taken as it is, changes go upstream (Q3); drafts may be bound before anyone has made them readable (Q6,
2026-12-24).
