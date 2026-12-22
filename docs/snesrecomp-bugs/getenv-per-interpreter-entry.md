# `getenv` on Every Interpreter Entry

**Kind:** speed. **Where:** `runner/src/snes/interp_bridge.c`, `_interp_run_core`: `getenv("SNESRECOMP_WLOG_STATE")`.

**What main does:** looks the variable up at each entry; its neighbours keep theirs in a static. **Evidence:** about 1 % of
the main thread in a native run (macOS `sample`, 2026-11-03).

**Our glue:** nothing. **Proposal:** cache it in a static as the others do.
