# Secret of Evermore Recomp

A native recompilation of **Secret of Evermore** (SNES, USA), built on
[snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp).

> **You must own the game.** No ROM data is distributed with this project, in the repository or in any release. The C code
> is generated on your machine from your own copy and is never committed.

## Progress

The game runs natively and plays exactly as the reference emulator over the replays recorded so far; turning it into
readable C has begun. There is no release yet. From easiest to hardest (2026-12-09, replay 01 / replay 02 where a share
depends on the run):

| Goal | Done | What it counts |
|---|---|---|
| Native | **99.91 % / 99.86 %** | Instructions run compiled or as C, not in the interpreter |
| ROM recorded | **90 %** | ROM bytes seen as code or data while the game was played; the seeds for the recompiler come from it |
| Instructions run as C | **75.35 % / 54.69 %** | Instructions run inside reconstructed C; most of it the two loops that wait for the next frame |
| Routines written in C | **≈ 36 %** | 529 files of reconstructed C in everscript-vscode against the 1,448 routines the game was seen running (309 ready to bind, the rest sketches) |
| C bindings | **23.2 %** | 336 of the 1,448 routines run as reconstructed C instead of compiled code |
| Proven C | **6.8 %** | 99 routines bound, run, both replays in sync, and a deliberate bug in their C caught by the tests |
| Whole game proven | **≈ 9 min** | Two replays, power-on through the attract demo and a new game to Prehistoria; the rest of the game not yet |

Each goal rated, with what is missing: [docs/progress.md](docs/progress.md); the open work: [docs/roadmap.md](docs/roadmap.md).

## Mods

Built in (`mods/preloaded/packages/`), all off by default.

| Mod | What it does | Changes the game |
|---|---|---|
| Widescreen | Shows more of each room to the sides. *Vanilla*: the room's map in the margins; *vanilla extended*: also the characters and projectiles the game already holds; *experimental*: the whole room alive | vanilla modes no, experimental yes |
| Adaptive HUD | Moves the HUD to the top, to the screen edges of a wide picture, or hides it | no |
| 3D maps | Draws rooms as 3D models from the game's own tiles; so far Strong Heart's hut, inside and outside | no |
| Convenience | *Instant loads* (black screens and music uploads take no time), *run without mashing* (with the Jaguar Ring), *hold to talk* through text boxes | loads no, run and talk yes |
| God mode | The Atlas glitch with its invincibility, all alchemy, weapons, items and money, level 99; each part can be switched off | yes |
| Practice hotkeys | Start + a direction: no clip, the Atlas glitch, all items, weapon levels 3 | yes |
| Debug overlay | Draws collision, grass, triggers, map objects, characters and their strikes over the game, as everscript-vscode's map editor does | no |
| Combat RNG | Shows every dice roll of a fight over the character it lands on: hit chance, misses, damage range, knockback | no |

Each mod's page, and whether its MesenCE Lua twin does the same: [docs/mods/README.md](docs/mods/README.md).

## Build

Needs Python 3.9+, Rust (cargo), CMake 3.20+, a C11 compiler, and node 23.6+ for the tests.

```sh
git clone --recursive https://github.com/r-bin/SecretOfEvermoreRecomp && cd SecretOfEvermoreRecomp
bash tools/regen.sh --rom /path/to/rom.sfc      # verifies the ROM, applies the framework patch, generates src/gen/
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

`tools/regen.sh` refuses any ROM but the one below. Instead of `--rom` you can set `SNESRECOMP_ROM`. Re-run it after
anything under `recomp/` changes. Details and troubleshooting: [docs/setup.md](docs/setup.md).

| ROM | |
|---|---|
| Title | Secret of Evermore (USA), headerless, HiROM, 3 MB |
| CRC32 | `a5c0045e` |
| SHA-256 | `17c864a76d498feb6479eee8e7d6807b951c66225033228622bb66754baab1db` |

## Test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSOE_TEST_ROM=/path/to/rom.sfc
cmake --build build -j
ctest --test-dir build --output-on-failure
```

The replay tests check the recomp against stored MesenCE runs, so MesenCE is not needed; each replay runs twice, once
plain and once with widescreen, the adaptive HUD, the debug overlay and 3D maps on, which may change only the picture. To compare
against MesenCE itself (the 2.2.1 release, nesdev-org/MesenCE commit `20ba206c`), and for what each test proves:
[docs/testing.md](docs/testing.md).

## Run

```sh
./build/SecretOfEvermoreSNESRecomp                    # the launcher picks the ROM
./build/SecretOfEvermoreSNESRecomp /path/to/rom.sfc   # or name it
```

The launcher checks the ROM against the digests above before anything boots. Saves, `config.ini` and `keybinds.ini` live
beside the executable and survive rebuilds.

## Layout

| Path | What |
|---|---|
| `src/` | Our glue: `game_rtl.c` (hooks, save states, compare harness), `soe_frame_driver.c` (frame and interrupt timing, free time), `soe_ppu_fixes.c` (PPU and register behaviour the framework lacks), `soe_bindings.c` (routines run as C), the mods (`soe_widescreen.c`, `soe_hud.c`, `soe_maps3d*.c`, `soe_cheats.c`, ...), `main.c` |
| `src/bound-c/` | Reconstructed C of the bound routines and its manifest, imported from [everscript-vscode](https://github.com/r-bin/everscript-vscode) |
| `src/gen/` | Generated C, never committed |
| `recomp/` | Analysis input: `bank*.cfg` (seeds), `seed-exclusions.txt`, `symbols.toml`; `bindings.txt` (which routines run as C) |
| `framework/snesrecomp.patch` | Our snesrecomp changes, applied by `tools/regen.sh` ([docs/framework.md](docs/framework.md)) |
| `snesrecomp/`, `recomp-ui/` | Submodules at the commits in `framework_pins.txt` |
| `mods/` | `preloaded/packages/` (the mods the build ships), `mesen/` (their MesenCE Lua twins) |
| `tools/` | `regen.sh` (ROM to C), `compare/` (MesenCE against the recomp, replays, probes), `import.mts` (new seeds and C), `bindings.mts` (the generated bindings), `mods/`, debugging helpers |
| `tests/` | ctest scripts and the stored MesenCE runs (CRCs only) |
| `scripts/`, `.github/workflows/` | Release packaging; `release.yml` runs only by hand and builds the setup host, never the game |
| `docs/` | Status, setup, testing, debugging, the framework PRs, mods: [docs/README.md](docs/README.md) |

The seeds and the bound C come from everscript-vscode, which records the running game. Build and test need nothing but
this repository; only new seeds need an everscript-vscode checkout ([docs/setup.md](docs/setup.md) §4).

## Sync with MesenCE

"Correct" here means identical to MesenCE 2.2.1 (nesdev-org/MesenCE commit `20ba206c`) at every NMI from power-on: on both
committed replays (8,592 and 23,756 NMIs) WRAM, VRAM, CGRAM, OAM, SRAM, ARAM, the S-DSP state and the rendered picture
(with MesenCE's brightness rule) match byte for byte, with nothing copied in or masked, natively and fully interpreted
alike; the audio sample stream is not compared yet. Since 2026-12-22 this runs on
plain upstream snesrecomp: our changes are merged there, `framework/snesrecomp.patch` is empty, and what main still lacks is made
up in our glue ([docs/snesrecomp-bugs/](docs/snesrecomp-bugs/progress.md)). Per memory region: [docs/progress.md](docs/progress.md); the PRs:
[docs/pr/README.md](docs/pr/README.md); every difference found and fixed: [docs/imperfections/](docs/imperfections/README.md).

## Thanks

This recomp is only possible thanks to [snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp), its recompiler,
runtime and frame driver, and to its maintainers for reviewing and merging our pull requests.
[MegamanX3SNESRecomp](https://github.com/mstan/MegamanX3SNESRecomp) and
[Lufia2SNESRecomp](https://github.com/Cellenseres/Lufia2SNESRecomp) were the inspiration for how a game is built on it.

## License

This project's own source is under PolyForm Noncommercial 1.0.0 (`LICENSE`). The scaffold and `src/soe_frame_driver.c`
derive from snesrecomp under the same terms. snesrecomp, and `framework/snesrecomp.patch` as changes to it, carry
snesrecomp's terms: `snesrecomp/LICENSE`, `snesrecomp/THIRD_PARTY_ATTRIBUTION.md`. Neither covers the game, which is not
distributed here.

This is an unofficial fan project. It is not affiliated with, endorsed by or sponsored by Square Enix. *Secret of Evermore*
is a trademark of Square Enix; all rights to the game belong to their owners. This repository contains no part of the game.
To play, you need your own legally obtained copy of the ROM.
