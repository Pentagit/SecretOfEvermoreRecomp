# Testing

How the recomp is tested, and how to reproduce every result against MesenCE yourself. Everything runs from this repository
and its submodules. Your ROM stays yours: pass its path, never commit it.

## What a test proves

The recomp is correct when it does what MesenCE does, clock for clock. A replay is played on both from power-on with the
same input. At every NMI each side hashes WRAM, VRAM, CGRAM and OAM, and the hashes must be equal at every NMI to the end:

- **Every byte, from the first NMI.** Nothing is copied from MesenCE into the recomp, no key is skipped, no byte is masked.
- **Aligned on the NMI count**, not on host frames: the key is the number of NMIs since the reset code first writes 0 to
  the frame counter `$7E0100` (the attract demo zeroes it again when it loops; a drop counts as a restart from 0). Both
  sides sample as the NMI is taken, an instruction boundary on both.
- **Both start from the same machine:** RAM zeroed at power-on, battery RAM empty (each run gets its own empty save folder;
  your saves are never read or written).

One accommodation, for a MesenCE bug, not for the recomp: MesenCE maps the ROM's 4th megabyte as one 4 KB page repeated.
In compare runs the recomp's copy of the ROM gets the same 4th MB (`SOE_COMPARE_MESEN_ROM_MIRROR`), so a read past the end
of the 3 MB ROM sees what MesenCE sees. A normal launch keeps the cartridge mirror. Details:
[imperfections/mesen-rom-mirror.md](imperfections/mesen-rom-mirror.md).

## ctest

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSOE_TEST_ROM=/path/to/rom.sfc
cmake --build build -j
ctest --test-dir build --output-on-failure        # about 3 minutes on an M-series Mac (2026-12-05); replay 02 is most of it
```

| Test | Needs | What it proves |
|---|---|---|
| `compare_units` | node | the compare tool's logic, on synthetic data; the committed replays hold input and settings only |
| `import_units` | node | `tools/import.mts`, `tools/bindings.mts` and `tools/annotate.mts`, on synthetic folders |
| `renderer_units` | node | the 3D rooms' geometry, on synthetic data |
| `maps3d_weather` | nothing | the weather of the 3D maps, hours of it in a second: what each place gets, nothing jumps or flickers, the light untouched when off |
| `maps3d_options` | node | the options of the 3D maps in the launcher are those the code asks for |
| `release_units` | node | every license in the tree is in `THIRD_PARTY_NOTICES.md`, one place for the generation switches, CI's version numbers ([releasing.md](releasing.md)) |
| `ai_context` | node | the files agents load (`AGENTS.md`, `.agents/`): valid frontmatter, a size budget, and every path, script, switch and link they name exists |
| `bindings_generated` | node | the generated bindings (`src/soe_leaves.*`, the `hle` block) match `recomp/bindings.txt` and the imported manifest |
| `reset_equals_boot` | ROM | a console reset brings the game back as power-on does |
| `save_state_resume` | ROM | a save state resumes the run |
| `replay_01_recorded` | ROM, node | replay 01 equals the stored MesenCE run at every 60th NMI |
| `replay_02_recorded` | ROM, node | replay 02 equals the stored MesenCE run at every 60th NMI |
| `replay_01_interpreted`, `replay_02_interpreted` | ROM, node | the same runs with nothing compiled: the interpreter plays the same. Not in the small build, which has nothing compiled anyway ([small-pack.md](small-pack.md)) |
| `replay_01_widescreen`, `replay_02_widescreen` | ROM, node | the same runs with widescreen 21:9, the HUD and the debug overlay on: these may change only the drawing |

Node 23.6 or later (the tools are TypeScript run directly). Without `-DSOE_TEST_ROM` only the first six run (they also run on GitHub for every push to `develop`). The build
also compiles every imported reconstructed C file (`soe_reference_c`, gate G0): a file that does not compile fails the build.

The `recorded` tests need no MesenCE: `tests/recorded/<replay>.crc` holds MesenCE's CRCs of WRAM, VRAM, CGRAM and OAM every
60 NMIs, and no game data. A failure says at which NMI the recomp parts; for the bytes, run against MesenCE itself (below).
`SOE_HLE_MUTATE=1` corrupts the C bindings' results: a control that the test does fail on a wrong game. One control per
binding, and the bisect of a set of bindings that breaks a replay: `tools/compare/bindings-proof.mts` (skill `c-bindings`).

## Each bound routine against the ROM's code

```sh
cmake -S . -B out/build-small -DSOE_INTERPRETER_ONLY=ON -DCMAKE_BUILD_TYPE=Release && cmake --build out/build-small -j
node tools/compare/probes/bind-check.mts /path/to/rom.sfc            # every generic row, more than half an hour; or name some
```

The replays prove what they reach. `bind-check.mts` (`src/soe_bind_check.c`; macOS and Linux, it forks) covers the rest: inside the
recomp each row runs from the same entry state once as ROM code in the interpreter, with no helper at all, and once as C through the helper the
game uses. A, X, Y, S, D, DB, P, all 128 KB of WRAM (also the dead bytes below S), VRAM, CGRAM, OAM and the master clock must be equal,
also when the C stops at a loop head and the ROM code goes on.

- **States:** recorded ones (`capture-states.mts` writes them from a replay; they hold game memory, never commit them), and variants of each with random
  registers, direct page, DB and variables. A routine nobody recorded borrows states of others with the same widths.
- **Start:** anywhere on a line, every third time shortly before line 0, where MesenCE's HDMA event moves a DMA; `--sweep` tries clock after clock.
- **No NMI:** `wait_for_nmi` returns at once with another button pressed, so menus go somewhere. A routine that never returns cannot be compared.
- **What it cannot see** is what lies around the C: DRAM refresh, HDMA, interrupts, the slice's end. The replays see that.
- `declined` in a row's lines: the helper did not let the C in, so nothing was compared.

## The replays

All are MesenCE movies (`.mmo`), recorded on MesenCE 2.2.1 from power-on with RAM zeroed. They hold the input and
MesenCE's settings, nothing from the ROM (`compare_units` checks that every committed movie has no save state and no
battery RAM).

| Replay | NMIs | What it plays |
|---|---|---|
| `tools/compare/replays/01-no-inputs-1-loop.mmo` | 8,592 | Power-on with no button pressed: logo, intro, title, one loop of the attract demo |
| `tools/compare/replays/02-new-game-to-flowers.mmo` | 23,756 | New game: names, the 1965 and 1995 prologue, the crash landing, Prehistoria to the flowers |
| `tools/compare/replays/03-intro-to-thrax-dies-at-magmar.mmo` | 75,966 | Intro to Thraxx, dies at Magmar. In sync to its end, every memory, sound and picture (`--fade`), 2026-12-22. Not in ctest (about 4 minutes against stored hashes) |
| `tools/compare/replays/04-complete-run.mmo` | ~311,006 | A complete run (reset start). Not in ctest; compare against MesenCE by hand |

Replays 01 and 02 have stored runs (`tests/recorded/`) and are in ctest. Replay 01 is the one every change must pass. A movie with a save state or battery RAM holds memory from a ROM: keep it in
`tools/compare/replays/local/`, which git ignores.

## Against MesenCE

### The reference

**MesenCE 2.2.1**, the release: [nesdev-org/MesenCE](https://github.com/nesdev-org/MesenCE), tag `2.2.1`, commit
`20ba206cef5ba207c21203176d02cb9f43dda9fb`. The binary names its commit (`2.2.1+20ba206c…` in its version string). All
settings at their defaults except the two the harness passes: `--snes.ramPowerOnState=AllZeros` (as the movies were
recorded) and `--snes.disableFrameSkipping=true`. The harness finds MesenCE at `/Applications/Mesen.app` or at `$MESEN`
(the executable) and runs it headless (`--testrunner` with a generated Lua script).

### Reproduce

1. **ROM:** Secret of Evermore (USA), headerless, SHA-256
   `17c864a76d498feb6479eee8e7d6807b951c66225033228622bb66754baab1db` (all digests: `rom_identity.txt`).
2. **Build:**
   ```sh
   git clone --recursive https://github.com/r-bin/SecretOfEvermoreRecomp && cd SecretOfEvermoreRecomp
   bash tools/regen.sh --rom /path/to/rom.sfc        # verifies the ROM, applies framework/snesrecomp.patch, generates src/gen/
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j
   ```
3. **Compare** (replay 01 about 2 minutes, replay 02 about 5):
   ```sh
   node tools/compare/compare.mts mesen recomp /path/to/rom.sfc \
     --replay tools/compare/replays/01-no-inputs-1-loop.mmo --regions wram,vram,cgram,oam --verbose
   ```
   Expected: `in sync through counter $0100 = 8592 (≈143.0 s), 8592 checkpoints`. For replay 02:
   `in sync through counter $0100 = 23756 (≈395.3 s), 23756 checkpoints`.

`--verbose` compares every NMI (without it, every 60th). `--interpreted` runs the recomp with every routine interpreted
instead of compiled. A run that parts names the first NMI and region that differ and lists the differing bytes with
their WRAM names; the report goes to `out/compare/`.

### Everything at once

```sh
node tools/compare/full.mts /path/to/rom.sfc       # every replay in replays/ and replays/local/: all RAM, the picture, S-DSP state
```

The results are in [progress.md](progress.md).

### Record a reference again

After a change that changes what MesenCE and the recomp do together (a new MesenCE, a new replay):

```sh
node tools/compare/compare.mts mesen recomp /path/to/rom.sfc --replay tools/compare/replays/01-no-inputs-1-loop.mmo \
  --regions wram,vram,cgram,oam --record tests/recorded/01-no-inputs-1-loop.crc
```

The recording is written only from the MesenCE side; the run still compares the recomp against it.

## Variants

To compare generator switches (or a framework change) without touching the normal build, generate and build a variant beside it.
The normal `src/gen/` and `build/` stay as they are, and nothing has to be regenerated back afterwards.

```sh
SOE_GEN_PLAIN=1 bash tools/regen.sh --out-dir src/gen-rp --gen-arg --instruction-blocks --gen-arg --region-paced   # no resume
cmake -S . -B build-rp -DCMAKE_BUILD_TYPE=Release "-DCMAKE_C_FLAGS_RELEASE=-O1 -DNDEBUG" "-DCMAKE_CXX_FLAGS_RELEASE=-O1 -DNDEBUG" \
  -DSOE_GEN_DIR=$PWD/src/gen-rp -DFETCHCONTENT_SOURCE_DIR_SDL3=$PWD/build/_deps/sdl3-src
cmake --build build-rp -j
echo '[{"name":"rp","exe":"build-rp/SecretOfEvermoreSNESRecomp"}]' > variants.json
node tools/compare/probes/ablate.mts tools/compare/replays/01-no-inputs-1-loop.mmo variants.json --rom /path/to/rom.sfc
```

- **The analysis is cached** (`out/analysis-cache/`, `tools/analysis-cache.mts`): it depends on the ROM, the cfg files and the
  analyzer, not on emission switches. A regen with a cache hit takes about 16 s instead of about 170 s.
- **`-O1`**: the emulated clocks do not depend on the optimization level, only the host speed does. The build takes 1.5 min
  instead of 3.5.
- `src/gen-*/` is ignored by git like `src/gen/`: it comes from the ROM and is never committed.
- Measured 2026-11-10 (M4): a variant with a cache hit takes about 2 minutes to build and 25 s to run replay 01.

## Mode 7 and HD Mode 7

Evermore's one Mode 7 scene is the flight over Prehistoria (room `$46`, BGMODE 7). Replay 02 shows it at NMIs
**19534-20199** (666 fields), the local replay i05 at **2992-3657**; replay 01 and the local i06 and i07 have none (replay 03 and
04 not probed). Found on MesenCE with `tools/compare/probes/bgmode.mts <rom> <replay>`: the PPU's BG mode at each EndFrame
(the field a key's picture holds) and the room `$7E0ADB`, as ranges.

**Software renderer** (what every compare run draws: `SDL_VIDEO_DRIVER=dummy` makes the presenter fall back to SDL, so
the HD path never runs there). Memory in the flight is identical on main. The picture, with `COMPARE_REPORT_RUNS=all` so
the report lists every differing key:

```sh
COMPARE_REPORT_RUNS=all node tools/compare/compare.mts mesen recomp /path/to/rom.sfc \
  --replay tools/compare/replays/02-new-game-to-flowers.mmo --frames 20300 \
  --regions wram,vram,cgram,oam,picture --verbose --keep-going [--fade]
```

| Replay, Mode 7 keys | picture keys that differ in Mode 7, rounded (main) | with `--fade` |
|---|---|---|
| 02, 19534-20199 | 496 (19694-20189) of 666 | 0 |
| 05, 2992-3657 | 497 (2992, 3152-3647) | 0 |

The rounded differences are the brightness rule alone (the flight runs at brightness `$0E`,
[imperfections/fade-rounding.md](imperfections/fade-rounding.md)): with MesenCE's truncating rule every Mode 7 field is
identical. `--fade` needs a framework with `g_ppu_brightness_truncate` (the framework patch: PR 5's fix, #405;
plain main only prints that it cannot). Measured 2026-11-30 on main `f970cbfb` and on `round2/brightness-rule`
`4dada827` (without `--fade` both give the same 989 differing keys up to 20300).

**HD Mode 7** (`[Graphics] Mode7Enabled`, `Mode7Scale`, `Mode7Supersample` in `config.ini` beside the executable; it is on
by default, and the Auto renderer then picks the OpenGL presenter). It only runs with a real window and OpenGL output, so a
compare run needs its own folder: copy the executable there with a `config.ini` holding `Mode7Enabled = 1`,
`Mode7Scale = 4`, `OutputMethod = OpenGL`, `Renderer = opengl`, and run it in place with `--mods` (no mod catalog is in that
folder, so it stays vanilla) and a window:

```sh
SDL_VIDEO_DRIVER=cocoa node tools/compare/compare.mts mesen=/path/to/rom.sfc recomp:/tmp/hd4/SecretOfEvermoreSNESRecomp=/path/to/rom.sfc \
  --mods --replay tools/compare/replays/02-new-game-to-flowers.mmo --frames 20300 --regions wram,vram,cgram,oam,sram --verbose
```

`last_run_report.json` in that folder says what the run used (`SDL init ok: video=cocoa`, `renderer initialized: opengl`).
Result 2026-11-30, main `f970cbfb`, M4, two windows at once (`Mode7Scale` 4 and 2): **in sync through 20300, 20300
checkpoints**, both. The presenter changes no emulated state.

The HD picture is checked by eye: run the executable in that folder with the replay's input (`SOE_COMPARE_PADS`, a pad
word per field as `tools/compare/recomp.mts` writes it) and a script `turbo on`, `wait 20500`, `turbo off`, `wait 100`,
`screenshot`, `quit` (host frames run about 900 ahead of the NMI key here; the flight is host frames ~20450-21110). The
screenshot lands in `screenshots/` beside the executable; never commit it. stderr shows the presenter starting at the
first Mode 7 field: `SNES HD GPU available: Apple M4, ..., affine single + CPU plane` and
`[snes-hd] mode=visible-samples requested=4x raster=1024x896`. Seen 2026-11-30 at 4x and 2x: the full flight, ground
rotated with fine texel edges, not black (bugs-and-todos §3 item 12 stays fixed).

Upstream's own test, built by hand as [pr/07](pr/07-hd-mode7-apple-gl.md) lists (no build rule upstream), in `snesrecomp/`:

```sh
D=../build/_deps
cc -O2 -std=gnu11 -DSNESRECOMP_SDL3=1 -DSNESRECOMP_HD_GPU=1 -Irunner/src -Irunner/src/desktop -Ithird_party/gl_core -Itests/ppu \
  -I$D/sdl3-src/include -I$D/sdl3-build/include -I$D/sdl3-build/include-revision \
  tests/ppu/ppu_hd_gpu_test.c runner/src/desktop/hd_gpu.c runner/src/snes/hd_jobs.c runner/src/snes/ppu.c \
  runner/src/snes/ppu_legacy.c third_party/gl_core/gl_core_3_1.c $D/sdl3-build/libSDL3.a -lc++ -liconv \
  -framework Cocoa -framework IOKit -framework CoreVideo -framework CoreAudio -framework AudioToolbox -framework Carbon \
  -framework ForceFeedback -framework GameController -framework Metal -framework QuartzCore -framework CoreHaptics \
  -framework UniformTypeIdentifiers -framework OpenGL -framework AVFoundation -framework CoreMedia -o /tmp/ppu_hd_gpu_test
/tmp/ppu_hd_gpu_test
```

2026-11-30 on `f970cbfb`, M4: `affine single + CPU plane`, 301 of 927,376 samples differ at texel edges, 660 ROI
comparisons at 1-64x pass, exit 0.

## The framework's own tests

The patched framework passes upstream's test suites: `pytest tests/v2 tests/test_snes_cycles.py` in `snesrecomp/` (596 passed on the 2026-11-07 stack, not re-run on `11d58148`,
with `lib/` submodules initialized). `tests/run_c_tests.sh` passes as far as upstream main does on macOS: both stop at the
same two steps (the lobby test does not build on macOS; later steps need `pkg-config`). Which framework change each test
covers: [pr/README.md](pr/README.md).
