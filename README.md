# Secret of Evermore Recomp

A native recompilation of **Secret of Evermore** (SNES, USA), built on
[snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp).

> **You must own the game.** No ROM data is distributed with this project, in the repository or in any release. C code
> generated from the game is never committed or shipped.

The game runs natively and plays exactly as the reference emulator, MesenCE 2.2.1, on every recorded replay, the longest a complete
run of 86 minutes. Version 0.1.0 is an early preview: [CHANGELOG.md](CHANGELOG.md) names what works and what is untested.

## Play

1. Get `secretofevermore-<version>-<your system>.zip` from [Releases](https://github.com/r-bin/SecretOfEvermoreRecomp/releases)
   (about 4 MB) and unpack it to a folder you can write to.
2. Start `SecretOfEvermoreSNESRecomp`. The programs are not signed, so the first start needs a yes:

   | System | Needs | First start |
   |---|---|---|
   | Windows x64 | Windows 10 or later | "Windows protected your PC": *More info*, *Run anyway* |
   | macOS 11 or later, Apple Silicon (`macos-arm64`) or Intel (`macos-x64`) | nothing | in Terminal: `xattr -dr com.apple.quarantine <the unpacked folder>`, then start it |
   | Linux x64 | glibc 2.35 (Ubuntu 22.04, SteamOS 3) and OpenGL | start it from a terminal if nothing happens, it prints why |

3. Choose your ROM and play. Nothing is built or downloaded.

This pack runs the game's code from your ROM as you play: about two thirds of the instructions as our own C, the rest in an
interpreter ([how](docs/small-pack.md)). Version 0.1.0 does not have it yet.

**The native build** has everything compiled and is faster; it plays the same. Take the `selfbuild` pack (0.1.0 has only this kind), let the launcher download
the build tools (90 to 800 MB; on macOS first `xcode-select --install`), choose your ROM and press *Generate & rebuild*. That takes
about 20 minutes and 5 GB of free disk; use a short path. From then on run the game from `build/`. Or [build it](#build) from the source.

The ROM must be *Secret of Evermore* (USA), 3 MB without a copier header; the launcher checks it:

| | |
|---|---|
| CRC32 | `a5c0045e` |
| SHA-256 | `17c864a76d498feb6479eee8e7d6807b951c66225033228622bb66754baab1db` |

Default keys (change them in the launcher or in `keybinds.ini` and `config.ini`; a game controller works at once):

| SNES | Key | | Program | Key |
|---|---|---|---|---|
| D-pad | arrow keys | | Load, save state 1 to 10 | F1 to F10, Shift+F1 to F10 |
| A, B, X, Y | X, Z, S, A | | Save-state browser, rewind | F11, F12 |
| L, R | C, V | | Turbo (hold) | Tab |
| Start, Select | Return, right Shift | | Pause | Shift+P |
| | | | Full screen | Alt+Return |

Saves, `config.ini` and `keybinds.ini` live beside the executable.

**Something wrong?** [Open an issue](https://github.com/r-bin/SecretOfEvermoreRecomp/issues) with the version, your system, what you did, and
`last_run_report.json` or the newest `crash_report_*.json` from beside the executable. Never attach a ROM or a save state.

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

## Progress

From easiest to hardest (2026-12-25, replay 01):

| Goal | Done | What it counts |
|---|---|---|
| Native | **99.75 %** | Instructions run as generated C or our C, not in the interpreter |
| ROM recorded | **90 %** | ROM bytes seen as code or data while the game was played; the seeds for the recompiler come from it |
| Same as MesenCE | **a complete run, ≈ 86 min** | 311,006 frames from power-on, every memory and the picture at every frame |
| Instructions run as C | **77 %**, small pack **81 %** | Instructions run inside our C; without the two loops that wait for the next frame 72 % and 76 % |
| Routines written in C | **all but five instructions** | The 1,448 routines the game was seen running; about three quarters of that C is generated from the machine code, exact but not yet pleasant to read |
| C bindings | **all of them** | Each of those routines is bound: its C runs instead of the ROM's code whenever it fits before the next interrupt |
| Proven C | **9 %** | 132 routines whose C runs, stays in sync, and in which the tests caught a deliberate bug |

All metrics, and what each leaves out: [docs/progress.md](docs/progress.md). What native and C mean here, and what is left to do:
[docs/native-and-c.md](docs/native-and-c.md). The open work: [docs/roadmap.md](docs/roadmap.md).

## Build

Needs Python 3.11+, Rust (cargo), CMake 3.20+, a C11 compiler, and node 23.6+ for the tests.

```sh
git clone --recursive https://github.com/r-bin/SecretOfEvermoreRecomp && cd SecretOfEvermoreRecomp
bash tools/regen.sh --rom /path/to/rom.sfc      # verifies the ROM, generates src/gen/
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

`tools/regen.sh` refuses any ROM but the one [above](#play). Instead of `--rom` you can set `SNESRECOMP_ROM`. Re-run it after
anything under `recomp/` changes. Details and troubleshooting: [docs/setup.md](docs/setup.md).

## Test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSOE_TEST_ROM=/path/to/rom.sfc
cmake --build build -j
ctest --test-dir build --output-on-failure
```

The replay tests check the recomp against stored MesenCE runs, so MesenCE is not needed; each replay runs three times:
plain, all interpreted, and with widescreen, the adaptive HUD, the debug overlay and 3D maps on, which may change only the picture. To compare
against MesenCE itself (the 2.2.1 release, nesdev-org/MesenCE commit `20ba206c`), and for what each test proves:
[docs/testing.md](docs/testing.md).

## Run

```sh
./build/SecretOfEvermoreSNESRecomp                    # the launcher picks the ROM
./build/SecretOfEvermoreSNESRecomp /path/to/rom.sfc   # or name it
```

## Layout

| Path | What |
|---|---|
| `src/` | Our glue: `game_rtl.c` (hooks, save states, compare harness), `soe_frame_driver.c` (frame and interrupt timing, free time), `soe_ppu_fixes.c` (PPU and register behaviour the framework lacks), `soe_bindings.c` (routines run as C), the mods (`soe_widescreen.c`, `soe_hud.c`, `soe_maps3d*.c`, `soe_cheats.c`, ...), `main.c` |
| `src/bound-c/` | Reconstructed C of the bound routines and its manifest, imported from [everscript-vscode](https://github.com/r-bin/everscript-vscode) |
| `src/gen/` | Generated C, never committed |
| `recomp/` | `generate.toml` (how the C is generated), analysis input: `bank*.cfg` (seeds), `seed-exclusions.txt`, `symbols.toml`; `bindings.txt` (which routines run as C) |
| `framework/snesrecomp.patch` | Empty: snesrecomp runs as upstream has it ([docs/framework.md](docs/framework.md)) |
| `snesrecomp/`, `recomp-ui/` | Submodules at the commits in `framework_pins.txt` |
| `mods/` | `preloaded/packages/` (the mods the build ships), `mesen/` (their MesenCE Lua twins) |
| `tools/` | `regen.sh` (ROM to C), `compare/` (MesenCE against the recomp, replays, probes), `import.mts` (new seeds and C), `bindings.mts` (the generated bindings), `mods/`, debugging helpers |
| `tests/` | ctest scripts and the stored MesenCE runs (CRCs only) |
| `scripts/`, `tools/ci/`, `.github/workflows/` | The packs: built for every push to `develop`, tested on `release/X.Y.Z`, published from `main` ([docs/releasing.md](docs/releasing.md)) |
| `licenses/`, `THIRD_PARTY_NOTICES.md` | Everything here that others wrote, and its license |
| `docs/` | Status, setup, testing, debugging, the framework PRs, mods: [docs/README.md](docs/README.md) |

The seeds and the bound C come from everscript-vscode, which records the running game. Build and test need nothing but
this repository; only new seeds need an everscript-vscode checkout ([docs/setup.md](docs/setup.md) §4).

## Sync with MesenCE

"Correct" here means identical to MesenCE 2.2.1 (nesdev-org/MesenCE commit `20ba206c`) at every NMI from power-on: on
replays 01 and 02 (8,592 and 23,756 NMIs) and the complete run (311,006) WRAM, VRAM, CGRAM, OAM, SRAM, ARAM, the S-DSP state and the rendered picture
(with MesenCE's brightness rule) match byte for byte, with nothing copied in or masked, natively;
interpreted runs and the small pack are checked on 01 and 02; the audio sample stream is not compared yet. Since 2026-12-22 this runs on
plain upstream snesrecomp: our changes are merged there, `framework/snesrecomp.patch` is empty, and what main still lacks is made
up in our glue ([docs/snesrecomp-bugs/](docs/snesrecomp-bugs/progress.md)). Per memory region: [docs/progress.md](docs/progress.md); the PRs:
[docs/pr/README.md](docs/pr/README.md); every difference found and fixed: [docs/imperfections/](docs/imperfections/README.md).

## Thanks

This recomp is only possible thanks to [snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp), its recompiler,
runtime and frame driver, and to its maintainers for reviewing and merging our pull requests.
[MegamanX3SNESRecomp](https://github.com/mstan/MegamanX3SNESRecomp) and
[Lufia2SNESRecomp](https://github.com/Cellenseres/Lufia2SNESRecomp) were the inspiration for how a game is built on it.

## License

Copyright 2026 [r-bin](https://github.com/r-bin) and contributors, under the [PolyForm Noncommercial License 1.0.0](LICENSE): use, change and
share it for any noncommercial purpose. The project scaffold and the frame driver derive from snesrecomp, copyright Matthew
Stanley and contributors, under the same terms. Every other component and its license:
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). None of it covers the game.

This is an unofficial, noncommercial fan project. It is not affiliated with, endorsed by or sponsored by Square Enix or Nintendo.
*Secret of Evermore* is a trademark of Square Enix; all rights to the game belong to their owners. This repository and its releases
contain no part of the game. To play, you need your own legally obtained copy.
