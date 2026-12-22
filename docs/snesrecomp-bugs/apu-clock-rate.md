# The Sound CPU's Clock Rate Stays bsnes' with the MesenCE Reference

**Kind:** option missing. **Where:** `runner/src/common_rtl.c`, `RTL_MASTER_PER_SEC`.

**What main does:** counts 21,477,272 master clocks per 2,050,560 SPC700 half-cycles, bsnes' rate, also with
`SNESRECOMP_APU_REFERENCE=mesen`, which switches the port edges and the reset to MesenCE's.
**What MesenCE does:** 21,477,270. The difference is 9.3e-8, enough for a sound handshake to land elsewhere in seconds.

**Evidence:** on main `7ef57e08` (2026-12-22) replay 01 parts at NMI 320 (WRAM, sound; `SOE_MESEN_RULES=-`) and is identical
to its end, every memory, the sound and the picture, with MesenCE's rate and nothing else (`SOE_MESEN_RULES=r`).

**Our glue:** `src/soe_mesen_rules.c`, `access_clock_at_mesen_rate`: the CPU access clock hook returns the clock whose
half-cycle at the framework's rate is the one MesenCE has at the true clock.

**Proposal:** the rate follows the switch. Local snesrecomp branch `round4/mesen-parity`, `39e1014c`, with
`tests/apu_master_rate_test.c`. Upstream chose bsnes' rate on purpose, so it is an option for MesenCE users, not a fix
of the default. **Glue goes when** the rate follows the switch: with both, the correction would be applied twice.
