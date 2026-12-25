# The Small Pack: the Game Without Generated Code

`secretofevermore-<version>-<system>.zip` is about 4 MB: unpack, start, choose the ROM, play. Nothing is built or downloaded, and
the pack holds no ROM byte and no code generated from one. Built with `-DSOE_INTERPRETER_ONLY=ON`.

## Who runs the game

The native build compiles C that was generated from the ROM. We may not ship that C or a program made from it, so each player
would have to make it: the 5 GB and 20 minutes of the `selfbuild` pack. The small pack leaves it out. snesrecomp's interpreter reads the
game's code from the player's ROM while it plays, and wherever a routine is bound to our own C, that C runs instead.

| Replay 01 (2026-12-25, Apple M4) | Native build | Small pack |
|---|---|---|
| Our C | 77.16 % | 80.91 % |
| Generated code | 22.60 % | none (0.81 % counted as compiled: the entry stubs) |
| Interpreter | 0.25 % | 18.28 % |
| Program | 180 MB (2026-12-23) | 10 MB |
| Speed | about 720 frames/s, 12x real time | about 405 frames/s, 6.7x real time; 285 without our C |
| Against MesenCE | in sync | in sync |

Every routine the game was recorded running is bound now. What the interpreter still runs is mostly the rest of routines whose C handed over
around an interrupt ([native-and-c.md](native-and-c.md) §3).

## How our C is entered

`src/no_generated_code.c` stands in for the generated `dispatch_v2.c`. Its list, `src/soe_entries.inc`, is written by
`tools/bindings.mts` from the `hle` lines; after a change to the bindings, run that and nothing else.

- **A call** finds the routine in the dispatch table, as it would find compiled code.
- **A jump, a branch or a slice that starts there** finds it in the resume table. No caller waits, so the return address the C popped is
  handed back for the interpreter to go on at.
- **A binding that declines** (an interrupt too close) hands the entry back, and the interpreter runs that one instruction. It
  must not name its own entry as the place to resume: the table would find the same C again, for ever.
- **C that calls a routine without a binding** leaves, and the scheduler's interpreter runs the callee and what follows. A nested
  interpreter would ignore the slice's deadline and miss NMIs.
- **Only with the verified ROM.** If a mod patched the ROM image, everything is interpreted, since our C describes the original.

## Mods

Checked 2026-12-23, native build against small, every 60th NMI, WRAM, VRAM, CGRAM, OAM, S-DSP and picture: God mode, practice hotkeys, combat RNG,
widescreen, the whole room alive, HUD, debug overlay and 3D maps are identical over replay 02 (cheats and God mode with their input from `tools/mods/`).
Convenience's *instant loads* skips black frames for at most 250 ms of real time, so a slower program shows the picture after a load
a moment later; memory was identical at every NMI to 8,000 of replay 01.

## Build and test

```sh
mkdir -p out/build-small/no-gen
cmake -S . -B out/build-small -DCMAKE_BUILD_TYPE=Release -DSOE_INTERPRETER_ONLY=ON \
  -DSOE_GEN_DIR="$PWD/out/build-small/no-gen" -DSOE_TEST_ROM=/path/to/rom.sfc
cmake --build out/build-small -j4 && ctest --test-dir out/build-small --output-on-failure
bash scripts/package_game.sh out/build-small macos-arm64
python3 tools/ci/check_pack.py dist/secretofevermore-<version>-macos-arm64.zip
```

CMake refuses a `SOE_GEN_DIR` that holds C, `package_game.sh` refuses a build without the option, and `check_pack.py` refuses a
program that carries a generated routine's name or is larger than 40 MB.

`SOE_HLE_ONLY=none` turns our C off, so the interpreter runs everything: the first step when the small build parts from the native one.
