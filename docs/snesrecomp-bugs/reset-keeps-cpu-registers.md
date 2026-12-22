# A Console Reset Does Not Reset the CPU's Registers

**Kind:** bug. **Where:** `runner/src/common_rtl.c`, `RtlReset`.

**What main does:** resets the machine and the legacy core (`SnesEnterNativeMode`), not `g_cpu`, which the bridge and the
compiled code run on: the game's register widths, D, DB and S survive a reset. **Hardware:** the 65816's reset state
(emulation mode, M=X=1, D=0, DB=0, S=$01FF, I set, decimal clear).

**Our glue:** the `hardware_reset` callback in `src/game_rtl.c` sets them (test `soft_reset`).

**Proposal:** put `g_cpu` into the reset state before `hardware_reset` is called. **Glue goes when** main does.
