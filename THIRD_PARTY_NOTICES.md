# Third-Party Notices

Everything in this repository and in the release packs that is not this project's own work, with its license. Paths are
relative to this file, in the repository and in a pack alike. A pack holds the setup program, the launcher's assets, the
mods, the ROM analyzer and the whole source tree; the game it builds on your machine links the same components.

`tests/release.test.mts` fails when a license file in the tree or a crate of the analyzer is missing here.

## The game

This project contains no part of *Secret of Evermore*: no ROM, code, graphics, music or text. The game is the property of its
owners; *Secret of Evermore* is a trademark of Square Enix. "Super Nintendo Entertainment System" and "SNES" are trademarks of
Nintendo. This is an unofficial fan project, not affiliated with, endorsed by or sponsored by Square Enix or Nintendo. The names
only say what the software works with. You need your own legally obtained copy of the game.

## This project

| What | License | Text |
|---|---|---|
| Secret of Evermore Recomp, copyright 2026 r-bin and contributors | PolyForm Noncommercial 1.0.0 | `LICENSE` |
| `src/bound-c/`, `recomp/bank*.cfg`, from [everscript-vscode](https://github.com/r-bin/everscript-vscode), copyright 2026 r-bin | licensed here as the rest of the project; also MIT in that repository | `LICENSE` |

## Linked into the program

| What | License | Text |
|---|---|---|
| [snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp) (runtime, desktop host, recompiler), the project scaffold and frame driver derived from it; copyright 2026 Matthew Stanley and contributors | PolyForm Noncommercial 1.0.0 | `snesrecomp/LICENSE` |
| Emulation cores and helpers inside snesrecomp: snesrev zelda3/smw (MIT), LakeSnes (MIT), ares Cx4, DSP-1 and SA-1 (ISC), S-DD1 by Andreas Naive (public domain), PSXRecomp colour LUT (MIT or Apache-2.0, PolyForm Noncommercial), glLoadGen output | as named | `snesrecomp/THIRD_PARTY_ATTRIBUTION.md`, `snesrecomp/third_party/psxrecomp_color_lut/` |
| snesrecomp's shared cores: audio, compression, diagnostics, input, mod, persistence, presentation; copyright 2026 Matthew Stanley, presentation also Alex Vanderveen / TechnicallyComputers | MIT | `snesrecomp/external/shared-cores/` (each core's `LICENSE`, `LICENSE-SCOPE.md` and `licenses/`) |
| [recomp-ui](https://github.com/mstan/recomp-ui) (the launcher), copyright 2026 Matthew Stanley | MIT | `recomp-ui/LICENSE` |
| [Dear ImGui](https://github.com/ocornut/imgui), copyright 2014-2025 Omar Cornut, with its built-in ProggyClean font, copyright 2004, 2005 Tristan Grimmer | MIT | `recomp-ui/src/third_party/imgui/LICENSE.txt`, `snesrecomp/tools/release/licenses/fonts/ProggyClean-MIT.txt` |
| [stb](https://github.com/nothings/stb) (image, image write, TrueType, rect pack, text edit), copyright 2017 Sean Barrett | MIT or public domain; used under MIT | end of `recomp-ui/src/third_party/stb_image.h` |
| [tinyfiledialogs](http://tinyfiledialogs.sourceforge.net), copyright 2014-2025 Guillaume Vareille | zlib | `snesrecomp/tools/release/licenses/static/tinyfiledialogs-3.21.3-notice.txt` |
| [SDL 3](https://www.libsdl.org), copyright 1997-2026 Sam Lantinga | zlib | `licenses/SDL3-zlib.txt` |
| [zlib](https://zlib.net), copyright 1995-2024 Jean-loup Gailly and Mark Adler | zlib | `snesrecomp/external/shared-cores/recomp-persistence-core/third_party/zlib/LICENSE` |
| Windows only, linked statically by llvm-mingw: mingw-w64 runtime, winpthreads, LLVM libc++, libunwind and compiler-rt | Zope Public License 2.1 and others; MIT and BSD; Apache-2.0 with LLVM exceptions | `licenses/mingw-w64-runtime.txt`, `licenses/winpthreads-MIT.txt`, `licenses/llvm-runtimes.txt` |

The program is not built with FreeType or HarfBuzz in a release pack. A rebuild on your machine uses them if your system
has them; they are not in the pack.

## Beside the program (`assets/`)

| What | License | Text |
|---|---|---|
| Lato (`LatoLatin-*.ttf`), copyright 2010-2015 Łukasz Dziedzic, reserved font name "Lato" | SIL OFL 1.1 | `snesrecomp/tools/release/licenses/fonts/LatoLatin-OFL-1.1.txt` |
| Noto Sans Symbols 2, and the country flags drawn from Noto Color Emoji, copyright The Noto Project Authors | SIL OFL 1.1 | `snesrecomp/tools/release/licenses/fonts/Noto-OFL-1.1.txt`, `recomp-ui/assets/common/img/NOTICE.md` |
| [OpenMoji](https://openmoji.org) (`OpenMoji-black-glyf.ttf`), copyright OpenMoji Project | CC BY-SA 4.0 | `snesrecomp/tools/release/licenses/fonts/CC-BY-SA-4.0.txt`, `recomp-ui/assets/common/fonts/NOTICE.md` |
| Shader presets xBRZ (copyright Hyllian and Zenju) and HQ2x/3x/4x, unmodified from [libretro/glsl-shaders](https://github.com/libretro/glsl-shaders); separate GPU programs in source form, not linked into the program | GPL-3.0 with a MIT part; LGPL-2.1 or later | `snesrecomp/runner/assets/shaders/README.md`, `snesrecomp/runner/assets/shaders/_licenses/` |

## The ROM analyzer (`snesrecomp-analyze`)

Part of snesrecomp, a separate program in Rust that runs only while the game is built.

| What | License | Text |
|---|---|---|
| The Rust standard library, copyright The Rust Project Contributors | MIT or Apache-2.0; used under MIT | `licenses/rust-std-MIT.txt` |
| Crates `itoa`, `serde`, `serde_core`, `serde_json`, `zmij`; at build time only `proc-macro2`, `quote`, `serde_derive`, `syn`, `unicode-ident`; by David Tolnay, Erick Tryzelaar and contributors | MIT or Apache-2.0 (`zmij` MIT); used under MIT | `licenses/rust-crates-MIT.txt` |
| Crate `memchr`, copyright 2015 Andrew Gallant | MIT or Unlicense; used under MIT | `licenses/memchr-MIT.txt` |

## In the source tree, not in the program

| What | License | Text |
|---|---|---|
| [recomp-net](https://github.com/RetroPortingToolKit/recomp-net) and [rbengine](https://github.com/RetroPortingToolKit/rbengine) with minicoro: netplay, not built into this game | MIT; minicoro public domain or MIT-0 | `snesrecomp/lib/recomp-net/LICENSE`, `snesrecomp/lib/retcomm-rbengine/` |
| recomp-audio-core's Aurora back end, a build profile this game does not use | GPL-3.0 or later | `snesrecomp/external/shared-cores/recomp-audio-core/backends/aurora/COPYING` |
| recomp-ui's artwork for other consoles | see the notices | `recomp-ui/assets/consoles/` |
| snesrecomp's release tooling: license texts for programs this project does not ship | as named there | `snesrecomp/tools/release/licenses/` |

## Downloaded by the launcher, not distributed here

On the first build the launcher downloads the portable build tools `cmake-clang-v1` from
[RetroPorting-Toolchains](https://github.com/RetroPortingToolKit/RetroPorting-Toolchains) (CMake, Ninja, ccache, Python, and on
Windows and Linux Clang/LLVM with a sysroot). They come from that project under their own licenses, which the download carries.
