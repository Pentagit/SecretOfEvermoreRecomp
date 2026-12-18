# Secret of Evermore Recomp

A native recompilation of **Secret of Evermore** (SNES, USA), built on
[snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp).

> **You must own the game.** No ROM data is distributed with this project, in the repository or in any release. The C code
> is generated on your machine from your own copy and is never committed.

## Status

Two replays, about 9 minutes of play from power-on to Prehistoria, run identically to MesenCE 2.2.1: WRAM, VRAM, CGRAM,
OAM, SRAM, ARAM, the S-DSP state and the picture are equal at every NMI from power-on, with nothing copied in or masked.
Almost everything they execute runs natively, compiled or as C (99.91 % of replay 01, 99.86 % of 02). 336 of the 1,448
routines the game was recorded running are bound to reconstructed C (99 of them proven: both replays in sync and a
mutation caught); 75.35 % of replay 01's instructions and 54.69 % of 02's run as C, most of it the two loops that wait for
the NMI. The whole game has not been proven, and there is no release yet. Per goal, replay and memory region:
[docs/progress.md](docs/progress.md); the open work: [docs/roadmap.md](docs/roadmap.md).

The results need changes to snesrecomp. They are one file, `framework/snesrecomp.patch`, which `tools/regen.sh` applies
to the pinned submodule, and each goes upstream as a pull request ([docs/pr/README.md](docs/pr/README.md)): most are
merged, the last two (#401, #405) are in upstream's integration PR #450. The move to the new upstream main waits for it
([docs/todo/upstream-main-79a2afb4.md](docs/todo/upstream-main-79a2afb4.md)).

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
plain and once with widescreen, the adaptive HUD and the debug overlay on, which may change only the picture. To compare
against MesenCE itself (the 2.2.1 release, nesdev-org/MesenCE commit `20ba206c`), and for what each test proves:
[docs/testing.md](docs/testing.md).

## Run

```sh
./build/SecretOfEvermoreSNESRecomp                    # the launcher picks the ROM
./build/SecretOfEvermoreSNESRecomp /path/to/rom.sfc   # or name it
```

The launcher checks the ROM against the digests above before anything boots. Saves, `config.ini` and `keybinds.ini` live
beside the executable and survive rebuilds.

## Mods

Six mods ship with the build (`mods/preloaded/packages/`), all off by default: widescreen (vanilla modes change only the
picture; the modes that wake more of the room are experiments), an adaptive HUD, convenience (faster loads), practice
hotkeys, a debug overlay and a combat RNG display. What each does and whether its MesenCE Lua twin does the same:
[docs/mods/README.md](docs/mods/README.md); the widescreen research: [docs/widescreen/README.md](docs/widescreen/README.md).

## Layout

| Path | What |
|---|---|
| `src/` | Our glue: `game_rtl.c` (hooks, save states, compare harness), `soe_frame_driver.c` (frame and interrupt timing, free time), `soe_ppu_fixes.c` (PPU and register behaviour the framework lacks), `soe_bindings.c` (routines run as C), the mods (`soe_widescreen.c`, `soe_hud.c`, `soe_cheats.c`, ...), `main.c` |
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

## License

This project's own source is under PolyForm Noncommercial 1.0.0 (`LICENSE`). The scaffold and `src/soe_frame_driver.c`
derive from snesrecomp under the same terms. snesrecomp, and `framework/snesrecomp.patch` as changes to it, carry
snesrecomp's terms: `snesrecomp/LICENSE`, `snesrecomp/THIRD_PARTY_ATTRIBUTION.md`. Neither covers the game, which is not
distributed here.

This is an unofficial fan project. It is not affiliated with, endorsed by or sponsored by Square Enix. *Secret of Evermore*
is a trademark of Square Enix; all rights to the game belong to their owners. This repository contains no part of the game.
To play, you need your own legally obtained copy of the ROM.
