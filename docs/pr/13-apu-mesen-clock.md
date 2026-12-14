# 13. MesenCE's master clock rate with `SNESRECOMP_APU_REFERENCE=mesen`

**Status:** **not upstream** (2026-12-14): planned as #401's third commit, never pushed; #401 went into #450 without it. Problem A of [../todo/upstream-main-79a2afb4.md](../todo/upstream-main-79a2afb4.md#state-2026-12-14-on-hold-until-450-is-merged), now `75d9c687` on local branch `round3/after-450`. Was: local branch `round3/apu-mesen-clock` `161acf91` in `../snesrecomp`, one commit
on main `79a2afb4` (3 files, +52/-2). Kind: **sync** (APU against MesenCE). In `framework/snesrecomp.patch` with #401 and #405.
Pushing to the fork and opening the PR wait for the owner's OK.

## Which problem on main it fixes

Main has two APU conventions behind one switch since 14dadb65: bsnes' port edges and a 0-cycle SPC reset by default, MesenCE's
half-cycle edges and 3-cycle reset with `SNESRECOMP_APU_REFERENCE=mesen`. c665594c moved the master-clock APU timeline to
bsnes' rate, 21,477,272 master clocks per 2,050,560 SMP half-cycles, in **both** modes. MesenCE counts 21,477,270. A port
compared with MesenCE in mesen mode therefore drifts by 9.3e-8 against it, and a sound handshake lands elsewhere within
seconds.

## The change

`runner/src/common_rtl.c`: `RTL_MASTER_PER_SEC` follows `apu_reference_mesen()`: bsnes' 21,477,272 by default, MesenCE's
21,477,270 in mesen mode. Default builds are unchanged.

## Measured

Secret of Evermore on main `79a2afb4` + #401 + #405, glue with `SNESRECOMP_APU_REFERENCE=mesen` (2026-12-09,
`compare.mts mesen recomp --verbose`, WRAM, VRAM, CGRAM, OAM, ARAM, S-DSP, sound):

| | replay 01 |
|---|---|
| without this commit | WRAM and sound part at NMI 320 |
| with it | identical at every NMI to 9,000 |

## Tests, no ROM needed (snesrecomp root)

`tests/apu_master_rate_test.c`, in `tests/run_c_tests.sh` ("master clock rate follows SNESRECOMP_APU_REFERENCE"): both rates,
and that a day of MesenCE's clock is a whole number of SMP half-cycles in mesen mode and falls short of it with bsnes' rate.
`apu_master_rate_test bsnes` and `mesen` pass on the branch (2026-12-09).

## Doubts

- A second switch on one environment variable: a port that wants MesenCE's edges with bsnes' rate cannot have it. No one is
  known to want that.
- Measured on one game.

## PR title

Take MesenCE's master clock rate with SNESRECOMP_APU_REFERENCE=mesen

## PR text

## Summary

`SNESRECOMP_APU_REFERENCE=mesen` gives MesenCE's port edges and SPC reset, but since c665594c the master clock rate stays
bsnes' 21,477,272 in both modes, while MesenCE counts 21,477,270. A port compared with MesenCE in mesen mode drifts by
9.3e-8 and parts from it within seconds. This makes the rate follow the same switch. Default builds are unchanged.

## Evidence

Secret of Evermore, replay 01 against MesenCE 2.2.1 on main `79a2afb4` in mesen mode: WRAM and sound part at NMI 320
without this commit; with it every memory (WRAM, VRAM, CGRAM, OAM, ARAM, S-DSP, sound) is identical at every NMI to 9,000.
`tests/apu_master_rate_test.c` checks both rates.

## Merge Danger

Low. Only `SNESRECOMP_APU_REFERENCE=mesen` changes; the default path computes the same constant as before.
