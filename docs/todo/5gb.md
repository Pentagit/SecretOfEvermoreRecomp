# Todo: get rid of the 5 GB

**Goal:** a player downloads a few MB, chooses the ROM and plays. No compiler, no 5 GB of free disk, no 20 minutes of
building. And still no ROM byte and no generated C in a pack ([releasing.md](../releasing.md), Rules).

**In one sentence:** the 5 GB exist only because each player generates and compiles the game's code; let snesrecomp's
interpreter run that code from the player's ROM, and there is nothing left to build.

Legend: `[ ]` open, `[~]` started, `[x]` done. All measurements: 2026-12-22, Apple M4, macOS arm64.

## Why it takes 5 GB today

A 0.1.0 pack is a setup program. It cannot start the game, because the game's code is missing: that code is C generated
from the ROM, which we may not ship. So the player's machine makes it:

| Step on the player's machine | Cost |
|---|---|
| Download the pack | 26-27 MB |
| Download the build tools (Clang, CMake, Python) | 90-800 MB, by system |
| Generate C from the ROM | about 0.7 GB in `src/gen/`; about 7 minutes here |
| Compile it | about 0.6 GB in `build/`; about 8 minutes here |
| Result | a 180 MB program |

The README asks for 5 GB and the pack's `README.txt` for 2 GB; the real peak has not been measured
([release-0.1.1.md](release-0.1.1.md)).

Part of the bulk is waste: 233 of the 317 bank files are HiROM mirror copies that never ran on replays 01 and 02
([bugs-and-todos.md](../bugs-and-todos.md) §3.7). Leaving them out would shrink the build by roughly 70 %, but needs a
change in snesrecomp, and players would still have to build.

## What replaces it

The interpreter is already in every build: it runs whatever has no compiled code. With no generated code at all, it runs
everything. The graphics, sound, frame timing, launcher and mods are our own and the framework's code, so CI can
compile them without a ROM.

| | Today (0.1.0) | Stage 1: interpreter only | Stage 2: interpreter + our C |
|---|---|---|---|
| Who runs the game's code (replay 01) | our C 64.87 %, generated C 34.99 %, interpreter 0.14 % | interpreter 100 % | our C up to about 65 %, interpreter the rest |
| The player needs | ROM, build tools, 5 GB, about 20 minutes | the ROM | the ROM |
| Pack | 26-27 MB | about 5 MB (estimate) | about 5 MB (estimate) |
| Program | 180 MB | 5.9 MB | about the same |
| Speed on replay 01 | 862 frames/s | 380 frames/s (6.3x real time) | unknown |
| Generated C on the player's disk | yes | none | none |
| State | released | prototype runs | not tried |

- **100 % C is not needed for this.** The interpreter fills whatever our C does not cover yet. 100 % C
  ([c-port.md](../c-port.md), L2) removes the interpreter, not the 5 GB.
- **Stage 1 is a step back in kind:** its CPU side works like an emulator's. The release text has to say so. Stage 2 is
  what makes the small pack more than that, and every newly bound routine then improves it.
- **Not an option: ship the compiled game**, as [Lufia2SNESRecomp](https://github.com/Cellenseres/Lufia2SNESRecomp) does.
  Its CI fetches the ROM from a private repository and publishes the finished program (5-6 MB packs), which contains the
  game's code translated to machine code. Our rules exclude that.

## What the prototype showed

The normal build's objects, linked without those from `src/gen/`. The rest of the program needs six symbols from there, all
of them tables: `g_dispatch_table`, `g_ram_routine_guards`, `g_aot_resume_table` and their counts. A small file
defines them empty (as `snesrecomp/runner/src/setup_host_dispatch.c` does for the setup program).

| Test | Result |
|---|---|
| Size | 5.9 MB stripped, 2.6 MB zipped; launcher assets and mods add 3.4 MB unzipped |
| `replay_recorded.sh`, replay 01 | in sync to its end, key 8,592 (every 60th NMI compared) |
| `save_state_resume.sh`, `reset_equals_boot.sh` | pass |
| `replay_recorded.sh`, replay 02 | **differs at key 5820**, last good 5760 |
| Our C (`run-stats.mts --stats`) | never called: 0 % |

The difference on replay 02 is not the prototype's: the normal build gives the same result with `--interpreted`, and so does the
prototype with `SOE_HLE_ONLY=none`. The normal build run natively is in sync.

## Stage 1: the small pack

**1. The interpreter in sync again** (the only step whose size is unknown)
- [ ] Bracket replay 02 between keys 5760 and 5820 against MesenCE, frame by frame (skill `replay-testing`): the first
      differing key, its bytes, the instruction.
- [ ] Fix the cause. Ours: in the glue. snesrecomp's: a ticket in [snesrecomp-bugs/](../snesrecomp-bugs/README.md), and made
      up for in our glue; the framework itself stays untouched.
- [ ] Until then the README's "natively and fully interpreted alike" is not true for replay 02: correct it.
- [ ] Add interpreted runs of 01 and 02 to ctest. Nothing noticed this difference because nothing runs them.

**2. A build without generated code**
- [ ] A CMake option of ours, for example `SOE_INTERPRETER_ONLY`, that adds a source file with the six empty tables instead of
      calling `snesrecomp_target_generated_code()`. That function knows two cases only: generated C, or the setup program
      (`SNESRECOMP_SETUP_HOST`), which refuses to start a game (`common_cpu_infra.c`).
- [ ] Refuse the option when `SOE_GEN_DIR` holds C, so a pack can never carry any by accident.
- [ ] Check what the generated `module_v2.c` registers (ROM size, digests) and who reads it: save states, netplay and mods
      may want it.

**3. The launcher and the pack**
- [ ] Launcher: choose the ROM, check it, play. No "Generate & rebuild" in this build.
- [ ] `scripts/package_release.sh` stages through snesrecomp's `stage_setup_host.sh`, which insists on a setup program. The small pack
      needs its own staging: program, `assets/`, `mods/`, README, licenses. No source, no analyzer, no build tools.
- [ ] `tools/ci/check_pack.py`: a second list of required files. The ban on ROMs and generated C stays; also check that the
      program itself holds no compiled game code (an upper limit on its size catches it).
- [ ] `develop.yml` and `release.yml` build the small pack for all four systems, `publish.yml` publishes it.
- [ ] Decide: keep today's pack as a second download for players who want the native build? Suggested: yes.

**4. Tests**
- [ ] ctest on the small build, then the longer replays; the complete run last.
- [ ] Every mod, one by one. Those that hook into our C bindings (Combat RNG) probably do nothing before stage 2: hide them
      in this build or wait for stage 2.
- [ ] Speed with widescreen, whole room alive and 3D maps, and on a slow machine. Only an M4 has been measured.
- [ ] A person plays the pack on Windows, Linux and Intel macOS. CI can build there, not play.

**5. Documents**
- [ ] README (Play: no build tools, no 5 GB), `CHANGELOG.md`, [releasing.md](../releasing.md) ("What a pack is").
- [ ] The release text says that this build interprets the game's code.

**Done when** a pack from CI starts on a machine without build tools, asks only for the ROM, and replays 01 and 02 match
MesenCE on it.

## Stage 2: our C without generated code

Our C is in the program but only generated code calls it. The interpreter can enter compiled code itself: at a call it looks the target up in
`g_dispatch_table` (`cpu_dispatch_has_entry`, `interp_bridge.c`). A table of our own, listing only our bindings,
might therefore be enough. Untested.

- [ ] Try it with one routine (`random_number_generator`) on replay 01, then with all.
- [ ] A binding that declines (too close to an interrupt) continues in the routine's generated body, `HleLeaf_*_body_*`. Without
      generated code it must hand back to the interpreter.
- [ ] The interpreter looks up calls only. Find the bindings that are entered by a jump or in mid-routine.
- [ ] `tools/bindings.mts` writes the table from `recomp/bindings.txt`, sorted by address, for each bank and register width.
- [ ] Replays 01 and 02 in sync; the C share close to today's 64.87 % on 01; mutation controls still fail
      (`tools/compare/bindings-proof.mts`).

**Done when** the small pack runs our C and stays in sync. From then on each new binding makes it faster or more our own, without
costing the player anything.

## Order

Stage 1 step 1 comes first: both stages rest on the interpreter. Then try stage 2 with one routine, since that result decides
whether to publish stage 1 on its own or go straight to stage 2.
