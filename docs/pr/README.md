# Changes to snesrecomp, on the way upstream

Every change we made to snesrecomp, as the pull requests they should become. One file per PR: its title, its text, what is
required and how to reproduce it. A change stays only if it is required, not game specific and useful to future games; the
rest is in [Not proposed](#not-proposed).

Upstream: https://github.com/RetroPortingToolKit/snesrecomp. Measured 2026-11-07 on main `816bc5ac` plus our stack; pinned on main `e9c20732` (2026-11-10), then `80a41241` (2026-11-11), since 2026-11-28 on main `4175d146` (which includes #278, #279, #284, and #296), since round 2 (2026-11-29) on main `f970cbfb`, since 2026-12-05 on main `11d58148`, and since 2026-12-09 on main `79a2afb4` (which includes #402, #403 and #404, merged as they were in the burndown merge #437; patch = #401 + #405 + PR 13; [../todo/upstream-main-79a2afb4.md](../todo/upstream-main-79a2afb4.md)); on hold since 2026-12-14 until [#450](https://github.com/RetroPortingToolKit/snesrecomp/pull/450) (#401 and #405 merged as-is) is on main: branch `hold/pr-450`). Round 2 (PRs 09-12 and #281): the state of every PR and the next steps are in [round2-progress.md](round2-progress.md#state-2026-12-05).

## Tracker

| # | File | PR | State | Depends on | Next step |
|---|---|---|---|---|---|
| 1 | [01-access-exact-timing.md](01-access-exact-timing.md) | [#241](https://github.com/RetroPortingToolKit/snesrecomp/pull/241) | **merged** 2026-11-09, squashed as `c1f84f61` | — | Trim the [Not proposed](#not-proposed) parts in a follow-up PR |
| 2 | [02-ppu-reads-during-rendering.md](02-ppu-reads-during-rendering.md) | [#278](https://github.com/RetroPortingToolKit/snesrecomp/pull/278) | **merged** 2026-11-21 (`80f6adfb`; test `tests/ppu/ppu_render_reads_test.c` added in `#296` / `fbe18e39`), dropped from `framework/snesrecomp.patch` | 1 (merged) | Done |
| 3 | [03-bus-exact-compiled-code.md](03-bus-exact-compiled-code.md) | — | **obsolete** (2026-11-10): upstream's region-paced emission (#250/#251) keeps both replays in sync | — | — |
| 4 | [04-compiled-resume.md](04-compiled-resume.md) | [#283](https://github.com/RetroPortingToolKit/snesrecomp/pull/283) | **open** (suspended-frame resume adopted in `#296` / `fbe18e39`; frameless entry left out). 2026-11-29: with #296 + PR 8 both replays stay in sync; native 57.88 % / 55.51 %, 392 / 318 frames/s vs 99.51 % / 99.40 %, 471 / 349 with `#283` + PR 8; reply drafted | — | Superseded by 9 (#401, frameless entry as a build option): close #283 after #401's review |
| 5 | [05-brightness-rule.md](05-brightness-rule.md) | [#281](https://github.com/RetroPortingToolKit/snesrecomp/pull/281) | **merged as-is** in [#450](https://github.com/RetroPortingToolKit/snesrecomp/pull/450) (on main since 2026-12-21, `7ef57e08`) as [#405](https://github.com/RetroPortingToolKit/snesrecomp/pull/405) `527158ca` (switch off by default); #281 listed there as superseded | — (picture) | Wait for #450 on main; close #281
| 6 | [06-frame-driver.md](06-frame-driver.md) | [#284](https://github.com/RetroPortingToolKit/snesrecomp/pull/284) | **merged** 2026-11-21 (`b8b55672`, plus short-line field-end fix `402e853f` on 2026-11-23), dropped from `framework/snesrecomp.patch`. 2026-11-29 re-checked on main `f970cbfb`: the review's failing `test_beam_events.py` is green (18 passed; Linux CI green 11-23 to 11-26, red since #332, not ours); replay 01 in sync through 8,592, each switch off parts it by NMI 3; confirmation reply drafted | 1 (merged) | Owner's OK: post the drafted confirmation (file) |
| 7 | [07-hd-mode7-apple-gl.md](07-hd-mode7-apple-gl.md) | [#279](https://github.com/RetroPortingToolKit/snesrecomp/pull/279) | **merged** 2026-11-20 (`3d8f2094`), dropped from `framework/snesrecomp.patch` | — | Done |
| 8 | [08-compiled-io.md](08-compiled-io.md) | — | **draft** 2026-11-12, local fork branch `compiled-io-main` (not pushed) | — (performance, like 4) | Superseded by 9 (2026-11-30): same commit, combined with frameless entry |
| 9 | [09-native-region-paced.md](09-native-region-paced.md) | [#401](https://github.com/RetroPortingToolKit/snesrecomp/pull/401) | **merged as-is** in [#450](https://github.com/RetroPortingToolKit/snesrecomp/pull/450) (on main since 2026-12-21, `7ef57e08`) at `3d2aaafd` (two commits; the prepared update with 13 and two more commits was never pushed); #283 listed there as superseded | — (performance) | Wait for #450 on main; then problems A-C ([../todo/upstream-main-79a2afb4.md](../todo/upstream-main-79a2afb4.md#state-2026-12-14-on-hold-until-450-is-merged))
| 10 | [10-sdsp-sync.md](10-sdsp-sync.md) | [#402](https://github.com/RetroPortingToolKit/snesrecomp/pull/402) | **merged** 2026-12-08 in #437 (`72cecbd6`), but the build option `SNESRECOMP_HLE_DSP_MIX` was reverted there: `cmake/SnesBuildProfile.cmake` forces the sample-level mixer in every native build | — (sync, S-DSP side) | Our CMakeLists sets the per-clock S-DSP on `dsp.c`/`dsp_clock.c` itself (`SOE_PER_CLOCK_DSP`); raise a per-title choice with upstream |
| 11 | [11-register-fidelity.md](11-register-fidelity.md) | [#403](https://github.com/RetroPortingToolKit/snesrecomp/pull/403) | **merged** 2026-12-08 in #437 (`72cecbd6`); 1dd84d2a then renamed `ppu2OpenBus` to `ppu1Mdr`/`ppu2Mdr` (both chips, always on) | — | Done (glue detects `ppu2Mdr`) |
| 12 | [12-vram-word-journal.md](12-vram-word-journal.md) | [#404](https://github.com/RetroPortingToolKit/snesrecomp/pull/404) | **merged** 2026-12-08 in #437 (`72cecbd6`) | — (picture) | Done |
| 13 | [13-apu-mesen-clock.md](13-apu-mesen-clock.md) | — | **not upstream**: meant to ride in #401, which went into #450 without it. Problem A of the todo; local branch `round3/after-450` (`75d9c687`, with B and C) | — (sync, APU side) | In our glue; future tickets: [../snesrecomp-bugs/progress.md](../snesrecomp-bugs/progress.md)

**Why each one, and the doubts:**

| # | Needed for sync? | Doubts |
|---|---|---|
| 1 | Yes, from NMI 1 | Full result needs our frame driver; NTSC only; hooks without a caller; measured on one game |
| 2 | Yes, from NMI 5998 (replay 01 only) | Checked against one game's reads; one CGRAM case not modelled |
| 3 | Compiled code only, from NMI 1 (2026-11-10) | **Replaced** by #250/#251's region-paced emission: both replays in sync with it |
| 4 | **No.** Only the native share: region-paced 13 % → 94 %, replay 02 15 % faster end to end | Measured on one game; region-paced code stays at 94 % (bus-exact had 99.65 %) |
| 5 | **No.** The picture only: 289 (01) and 948 (02) NMIs differ without it, none with it | A switch for parity with one emulator; upstream chose bsnes's rule on purpose |
| 6 | Yes: each switch off alone parts replay 01 by NMI 180 | Measured on one game; a separate exact driver path, so reviewers must accept two paths |
| 7 | **No.** HD Mode 7 on macOS only (black without it) | Single precision is not bit-exact at texel edges (0.03 % of samples); checked on one Mac |
| 8 | **No.** Only the native share: region-paced 94.06 % → 99.51 % on replay 01 (tier statistic), 447 → 471 frames/s | Measured on one game; the I/O window reuses the interpreter's bus, so it is as exact as that bus |
| 9 | **No.** Only the native share: main 38.08 % → 99.51 % on replay 01, 34.50 % → 99.40 % on 02 (99.65 % on 01 with the glue's map anim seed) | Measured on one game; frameless entry is opt-in because it cost FFV 15 % upstream |
| 10 | Yes, for the S-DSP state (`--sound`) and, on some replays, ARAM and the S-DSP registers; never the CPU-side memories | Measured on one game; the access-cycle table is from the documented cycle order; reaches every port (both switches default on) |
| 11 | Yes: replay 04 (reset start) parts at key 2 without the auto-joypad rule; the PPU rules replace what the glue did from outside for DMA | Two timings measured on MesenCE (auto-joypad decision, DMA tie); the CGRAM-write rule is partial; measured on one game |
| 12 | **No.** The picture only: 140 (01) and 58 (02) NMIs drew a word stored with 16-bit `STA $2118` a field late; none with it | Measured on one game; a game relying on the old one-word advance with VMAIN bit 7 clear would change (that mode now does what the hardware and the interpreter do) |
| 13 | Yes, with `SNESRECOMP_APU_REFERENCE=mesen`: replay 01 parts at NMI 320 (WRAM, sound) without it | A second meaning for one switch; measured on one game |

State values: draft, open, changes requested, conflicts, merged, closed, obsolete (upstream solved it another way; never opened). Update this table when a state changes, and the file's Status line with it.

The framework side of all of them is `framework/snesrecomp.patch` in this repository: the tree of `develop` in our fork
https://github.com/r-bin/snesrecomp against main ([../framework.md](../framework.md)). A reviewer needs only this repository.

### History

**2026-11-28:** Bumped the `snesrecomp` pin to upstream `main` `4175d146` (previous `develop` backed up as
`backup/develop-2026-11-28`), dropping the merged PRs #278 (`80f6adfb` + `tests/ppu/ppu_render_reads_test.c` in
`fbe18e39`), #279 (`3d8f2094`), and #284 (`b8b55672` + `402e853f`), plus #283 (whose suspended-frame resume landed in
#296 / `fbe18e39`), from `framework/snesrecomp.patch`. Only three non-merged commits remain in the patch (11 files,
+301/-12): PR #281 (`g_ppu_brightness_truncate`), `SNESRECOMP_TIER_STATS`, and PR 8 (`compiled-io-main`). Adapted
`src/soe_ppu_fixes.c` for upstream `dc60b3e4` per-slot `dma_runDmaTimed` charging (`!snes->cpuClockSyncing`, arming on
`dma_startup` while `dmaBusy` is set). Verified after a fresh regen and Release build: upstream `ppu_render_reads_test.c`
passes (`on` and `off`), replay 01 vs MesenCE 2.2.1 stays in sync through all 8,592 NMIs (`SNESRECOMP_PPU_RENDER_READS=0`
ablation parts WRAM at NMI 5998), `native-vs-interp.mts` matches on all 8,592 NMIs, `ctest` passes 8/8, and `run-stats.mts`
measures 57.88 % native at 383 frames/s on replay 01 (without #283's frameless entry).
**2026-11-12:** `develop` also merges `compiled-io-main` (PR 8, merge `288b7e88`; the previous `develop` is
`backup/develop-2026-11-12`), and the patch was regenerated from it: ctest 8/8 after a fresh regen.
**Since 2026-11-11 (evening)** `framework/snesrecomp.patch` is the local fork branch `develop`, rebuilt from upstream main
`80a41241` (pin, the newest) by merging every open PR branch as it is: `ppu-render-reads-main` (#278), `hd-mode7-no-fp64-main`
(#279), `brightness-rule-main` (#281), `aot-resume-main` (#283), `frame-rules-main` (PR 6; its one conflict with #278 in
`snes_beam_at` resolved as on `pr6-rp`), then the tier stats (`SNESRECOMP_TIER_STATS`, tooling, not a PR). The old `develop` is
`backup/develop-2026-11-11`; `develop-rp` is superseded. Not pushed. Verified after a fresh regen: ctest 8/8, replays 01 and 02
identical to MesenCE at every NMI. `ablation-gates.patch` was written for an older stack and does not apply to it.

The fork also holds one branch per PR: `spc-access-cycles` (1), `ppu-render-reads` (2), `aot-bus-exact` (3), `aot-resume` (4),
`brightness-rule` (5); PR 2 is opened from `ppu-render-reads-main` (main `e9c20732` + `d6e7b60d` + stub `e4001e81`). Each older branch's tip is where its PR is in the stack, so it includes the PRs before it.

## What was tested

The whole stack on current main (the fork's `develop`, `d56d8da9`: main + #241 + the later commits + the PB fix
([04](04-compiled-resume.md)) + test stubs for PRs 2-4; `53406604` adds PR 5, off by default, so the memory results stand). Against MesenCE 2.2.1 at every NMI from power-on, nothing copied in or
masked, native and all-interpreted alike ([../progress.md](../progress.md)):

| Replay | NMIs | WRAM, VRAM, CGRAM, OAM, SRAM |
|---|---|---|
| `01-no-inputs-1-loop.mmo` | 8,592 | identical |
| `02-new-game-to-flowers.mmo` | 23,756 | identical |

**Required** means: with the change turned off, a replay leaves sync. Each PR file lists the first NMI it parts at, on both
replays. Every change was turned off alone, native and interpreted, on both (`tools/compare/probes/ablate.mts`, 2026-11-07).
Replay 01 needs every required change. 02 needs one thing 01 does not: the `$4212` polling tick with compiled resume off
(PR 4, NMI 19685).

Upstream's tests on the fork's `develop`: `pytest tests/v2 tests/test_snes_cycles.py` **596 passed** (with `lib/` submodules
initialized; without them `test_disconnect_diagnostics` cannot build, on plain main too). The three test stubs that made it so are
one commit per PR: `4c10057c` (PR 2), `87961ea1` (PR 3), `d56d8da9` (PR 4); after the 2026-11-10 rebase `cbddf51e`, `0fb786df`, `ac7c172b`. `tests/run_c_tests.sh` passes on macOS as far as plain
main does: both stop at the lobby test, which does not build on macOS, and after it need `pkg-config`; not run on Linux yet.

**After #241 merged (2026-11-10):** upstream squashed it as `c1f84f61` (merged in `7925230a`), with the same code as ours. The
fork's `develop` was rebased onto main `e9c20732` without our copy of #241: the 11 later commits only, conflicts with #250/#251's
region-paced emission resolved by keeping both (both opt-in). `framework/snesrecomp.patch` is now that stack alone. Replay 01,
native, against MesenCE 2.2.1: `in sync through counter $0100 = 8592`, 8592 checkpoints; `replay_01_recorded` passes.
Not re-run since: replay 02, interpreted mode, upstream's pytest.

## Reproduce

Everything is one setup. The ROM stays yours; generated C and ROM bytes stay out of git.

1. **ROM:** Secret of Evermore (USA), headerless, SHA-256
   `17c864a76d498feb6479eee8e7d6807b951c66225033228622bb66754baab1db`, CRC32 `a5c0045e`.
2. **Reference:** MesenCE 2.2.1, the release (nesdev-org/MesenCE tag `2.2.1`, commit `20ba206c`), as `/Applications/Mesen.app` or
   `$MESEN`. Default settings; the harness runs it headless with `--testrunner --snes.ramPowerOnState=AllZeros
   --snes.disableFrameSkipping=true`.
3. **Sources:** this repository with its submodules. Nothing else.
4. **Build:**
   ```sh
   git clone --recursive https://github.com/r-bin/SecretOfEvermoreRecomp && cd SecretOfEvermoreRecomp
   bash tools/regen.sh --rom /path/to/rom.sfc
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j
   ```
5. **Replays** are in the repository: MesenCE movies from power-on, input and settings only.
6. **Compare**, about 2 minutes:
   ```sh
   node tools/compare/compare.mts mesen recomp /path/to/rom.sfc --replay tools/compare/replays/01-no-inputs-1-loop.mmo --regions wram,vram,cgram,oam --verbose
   ```
   Expected: `in sync through counter $0100 = 8592 (≈143.0 s), 8592 checkpoints`.
7. **Turn one change off** with its switch and run the same command. It stops at the NMI its PR file names, for example:
   ```sh
   SNESRECOMP_DMA_ALIGN=0 node tools/compare/compare.mts mesen recomp /path/to/rom.sfc --replay tools/compare/replays/01-no-inputs-1-loop.mmo --regions wram,vram,cgram,oam --verbose
   ```
   Expected: `wram differ at counter $0100 = 26`.

**Switches named `ABL_*`** do not exist upstream. They come from [ablation-gates.patch](ablation-gates.patch), one gate per change
that has no switch of its own; a gate does nothing unless its variable is set, and it is never part of a PR. Build them apart from
your normal build:
```sh
git -C snesrecomp apply ../docs/pr/ablation-gates.patch      # after regen.sh applied the framework patch
cmake -S . -B build-abl -DCMAKE_BUILD_TYPE=Release && cmake --build build-abl -j
git -C snesrecomp apply -R ../docs/pr/ablation-gates.patch   # back to the framework patch alone
```

**All of it at once:** `tools/compare/probes/ablate.mts` runs MesenCE once, keeps its hashes in `out/compare/ablate/`, then runs
each variant alone against them, several at a time. About two minutes per variant on replay 01.
```sh
echo '[{"name":"no DMA alignment","env":{"SNESRECOMP_DMA_ALIGN":"0"}},{"name":"no hold","env":{"ABL_HOLD":"1"},"exe":"build-abl/SecretOfEvermoreSNESRecomp"}]' > variants.json
node tools/compare/probes/ablate.mts tools/compare/replays/01-no-inputs-1-loop.mmo variants.json --rom /path/to/rom.sfc --jobs 6
```
With `"interpreted": true` a variant runs all-interpreted.

**What the comparison holds the recomp to:** every byte of WRAM, VRAM, CGRAM and OAM at every NMI from power-on. Both sides start
with zeroed RAM and empty battery RAM. One accommodation, for a MesenCE bug: in compare runs the recomp's ROM copy has MesenCE's 4th
MB, one page repeated ([../imperfections/mesen-rom-mirror.md](../imperfections/mesen-rom-mirror.md)). The recomp runs snesrecomp's
beam frame driver with its MesenCE rules (PR 6, merged as #284); `src/soe_frame_driver.c` only adds our hooks.

## Not proposed

Tested off, alone, in both modes, on both committed replays (2026-11-07): nothing differed in any region, sound and picture
included (and on the five replays of 2026-11-05 before). They come out
of [#241](01-access-exact-timing.md) and the later commits unless someone brings a test that needs them.

| Change | Switch | From | Why it goes |
|---|---|---|---|
| `$4212` H-blank at the read's clock | `SNESRECOMP_HBLANK_EXACT=0` | #241 | No replay needs it |
| WRIO gates the `$2137` latch | `ABL_WRIO_GATE` | #241 | No replay needs it |
| WRIO reads `$FF` after reset | `ABL_WRIO_POWERON` | #241 | No replay needs it |
| 16-bit port reads sync per byte | `ABL_WORD_PORT` | #241 | No replay needs it |
| DSP key-on delay, per-sample path | `SNESRECOMP_DSP_KON_DELAY=0` | #241 | Unused with the per-clock DSP; without it the run parts at 1492 either way |
| DSP ENDX point, per-sample path | `SNESRECOMP_DSP_ENDX_AT=0` | #241 | Same |
| DSP shared rate counter, per-sample path | `SNESRECOMP_DSP_GLOBAL_COUNTER=0` | #241 | Same |
| Nested interpreter stops at the deadline | `SNESRECOMP_NESTED_DEADLINE=0` | bus-exact | No effect, with or without compiled resume |
| Beam sync when the outermost bridge run returns | `ABL_BEAM_HOST` | compiled interrupts | No effect, with or without compiled resume |
| `SNESRECOMP_TIER_STATS` | — | own commit | Measures, changes nothing. Our Native column uses it, so it stays on our branch |
| Diagnostics and tuning knobs | `SNESRECOMP_PORT_LOG`, `_DMA_LOG`, `_DSP_LOG`, `_SPC_EXEC_LOG`, `_SYNC_WATCH`, `_HV_LOG`, `_PPU_READ_LOG`, `_APU_KR`, `_APU_KW`, `_APU_LEAD`, `_SPC_READ_BIAS`, `_SPC_WRITE_BIAS`, `_DMA_LEAD`, `_DMA_END_SPEED` | #241 | Change nothing by default. `tools/compare/probes/port-handshakes` and `ppu-reads` use some of them |

One exception stays, for a reason replays cannot show: **an access's own lead for port timing** (`ABL_ACCESS_LEAD`). Without it no
replay changes, but ports fall back to a constant 20 clocks, which is right only for an absolute-addressed FastROM access: a
constant fitted to this game.

## Our own code that could follow

The frame driver's hardware rules went upstream with PR 6 (#284, merged 2026-11-21); `src/soe_frame_driver.c` keeps only our
hooks (compare, free time, the C bindings' deadlines).

`src/soe_ppu_fixes.c` changes what the framework's PPU and registers do from outside, for DMA only (open bus, 15-bit CGRAM, writes
during rendering). PR 11 (#403) carries these rules into `ppu.c`; each fix steps aside when the framework has it.
