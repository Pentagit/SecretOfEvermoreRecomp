# A DMA Started through the Compiled I/O Window Waits for a Fetch

**Kind:** contract to document, not a wrong result in generated code. **Where:** `runner/src/cpu_state.h` (`cpu_aot_fetch`),
`interp_bridge_aot_io_begin` / `_end`, `snes_grant_dma`; since `dc473ae0`.

**What main does:** a `$420B` write inside the I/O window only sets `g_cpu_dma_pending`; the transfer starts at the next guest
bus cycle, which generated code reports with `cpu_aot_fetch`. A host function bound with `hle_func` that writes `$420B` in the
window has no such fetch: its DMA started at its next register access, with the registers already changed.

**Evidence:** our bound `vram_dma_stream_rectangular_tile_matrix` (a loop of DMAs) parted replay 01 at NMI 38 on every main since
2026-12-10; in sync with `SOE_HLE_ONLY=none`. We had taken it for a framework bug until 2026-12-22.

**Our glue:** `src/soe_bindings.c`, `io_end`: starts a pending DMA when the instruction ends. Correct as it is, so it stays.

**Proposal:** say so beside `interp_bridge_aot_io_end`, or let it grant what is pending. Ask first.
