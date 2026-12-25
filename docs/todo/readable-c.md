# Todo: Readable C as the Recomp's Base

**Goal (owner, 2026-12-05):** human-readable C is the base of the recomp. Every routine of the game runs as reconstructed
C that a person can read, change and mod, and it stays byte-exact: identical to MesenCE at every NMI, every byte.
Generated C and the interpreter remain only as fallback and oracle.

The plan, its reasons and the open questions: [../c-port.md](../c-port.md). This file is the work list. Tick a box in the
commit that does it, with the evidence (replay, key, count) in the line or in
[../progress-internal.md](../progress-internal.md).

State on 2026-12-05 (evening): 135 routines bound (18 hand-written helpers, 117 generated rows), 90 proven on replays 01 and
02 with their mutation caught (progress-internal.md, "Bound C"); everscript-vscode has 321 C bindings, of which 136 have no
blocker and 185 need `SOE_AT` marks or `soe_io_*` ([../c-port.md](../c-port.md) §2.1).

Legend: `[ ]` open, `[~]` started, `[x]` done.

---

## Rules that hold for every task

- Byte-exact at L1 and L2: replay 01 identical to MesenCE at every NMI; nothing masked (AGENTS.md rules 4, 5).
- Each binding: C path ran (`SOE_HLE_STATS=1`), mutation caught (`SOE_HLE_MUTATE=<name>`), row in progress-internal.md.
- The C is written and G1-proven in everscript-vscode (`reconstructed-c/`, skill `c-style`), never edited here.
- The documented C preserves the game; fixes and enhancements are mods.
- No framework edits by hand; needs go upstream as PRs ([../pr/README.md](../pr/README.md)).

---

## P0: Inventory and measurement

- [ ] **Build report:** every build writes, per routine (`program_manifest.json` node) and replay: C / compiled /
  interpreted, calls, admission rate. Done when progress-internal.md cites it.
- [x] **Reference-only build:** done 2026-12-05: `soe_reference_c` compiles every file the bindings manifest names (299 files,
  `-Wall -Werror`, never linked); all pass after everscript-vscode 0.497.0 fixed `8DB481` and `soe_ram.h`.
- [x] **Reconcile the counts:** done 2026-12-05: everscript-vscode's dashboard no longer claims 315 bound / 403 clean C; it
  points at the manifest (321 bindings, their blockers) and at this repository's proof. G1 still has no per-routine record.
- [ ] **NMI/IRQ landing census** on replays 01, 02, i04, i05, i06: interrupted PC and routine per interrupt. Written down as a
  research note.
- [ ] **Call graph and frontier:** per routine its callees and whether they are C; the "ready" list (all callees C).
- [ ] **Subsystem table:** fill the "unverified" banks of [../c-port.md](../c-port.md) §5 P3 from the report.

## P1: Make a binding cheap

- [x] **Generated adapters:** done 2026-12-05: a binding is one name in `recomp/bindings.txt`; `tools/bindings.mts` writes the
  `SOE_LEAVES` row, the `hle` line and the CMake list from everscript-vscode's manifest and refuses what cannot be exact
  (missing marks, I/O not through `soe_io_*`, 8-bit X, a loop without a bound). Calls, pushes and I/O go through the generic
  helper. Hand-written helpers remain for loop heads, the stepped raycast and the RNG's mod hook.
- [x] **C calls ROM code:** done 2026-12-05 (`soe_call_rtl/rts` in `src/soe_bindings.c`, game-rtl §4b; a yielding callee hands the routine to the ROM).
- [x] **Bus interface for C:** done 2026-12-05 (`soe_io_*`, timed at the asm's instruction; `map_tile_collision_probe` bound, 5 entries).
  Open: `soe_multiply` (the raycast) still sets the multiplier directly.
- [ ] **First instruction at a deadline** runs compiled or as C, not interpreted ([../roadmap.md](../roadmap.md) §6).
- [ ] **Cost table at load:** cost per mark pair computed once from the user's ROM instead of walking per call.
- [x] **Batch proof tooling:** done 2026-12-05: `tools/compare/bindings-proof.mts bisect` (group testing over `SOE_HLE_ONLY`)
  and `mutate` (one control per binding: its C's WRAM writes dropped, A flipped), `--jobs` up to 4, under the governor.
- [~] **Proof of P1:** `map_tile_collision_probe` bound (5 entries, replays 01 and 02 in sync); `entity_sleep_wake` needs its
  marks in everscript-vscode (16 branch targets unmarked) before it can be bound.
- [ ] **Measure the first 20 bindings made with generated glue** and plan the rest from that time.

## P2: The hot set

- [ ] Bind bottom-up the routines that hold 90 % of replay 01's instructions (76 on the old 01, roadmap §7).
- [~] The LZ decompressors: LZSS (`$8C:98C9`) bound 2026-12-24, 7.9 k clocks a stretch; the Markov and dual-stream ones are open.
- [ ] The room tilemap loader and the collision unpacker.
- [ ] `anim_start_record`: its hand-written helper never calls its C (it only hooks the combat-RNG mod); move it to the
  generic helper with the hook kept.
- [ ] **Exit:** at least 90 % of replay 01's instructions as C with the two NMI waits excluded (metric M2).

## P3: Subsystems (beside P2)

Exit per subsystem: every routine the report gives it is bound, every replay reaching it in sync, every mutation caught,
admission rates recorded, a subsystem doc in everscript-vscode links its C.

- [ ] Boot, hardware helpers, RNG, DMA queues (`$80`; 5 bound)
- [ ] Entities: pool, planes, depth, sleep/wake, companion (`$8F`; 7 bound)
- [ ] Collision, elevation, raycast (`$8F`, `$90`; 5 bound)
- [ ] Sprites and OAM (`$80`, `$8F`; 3 bound)
- [ ] Map loading, decompressors, animated tiles (`$80`, `$8C`, `$90`; 1 bound)
- [ ] Animation VM (`$90`; dispatcher as `switch` from the ROM's table at runtime)
- [ ] Event script VM (opcode handlers first, then the dispatcher)
- [ ] Enemy AI and spawner (move the widescreen hook points from `hle` lines to C hooks)
- [ ] Combat and alchemy
- [ ] Menus, ring menu, HUD
- [ ] Sound driver interface, CPU side (the SPC700 program stays emulated)
- [ ] **Cold routines:** a headless script or replay for each routine no committed replay reaches
  ([../headless-exploration.md](../headless-exploration.md)); until then "bound, unproven", not counted.

## P4: Engine core

- [ ] NMI / vblank handler
- [ ] Main loop and field tick
- [ ] Script thread scheduler: a `switch` on the resume PC the game keeps in WRAM; proven against the ROM scheduler with
  C task bodies first (MMX's lesson, [../research/lessons-from-mmx-and-lufia2.md](../research/lessons-from-mmx-and-lufia2.md) §2.9)
- [ ] Boot path
- [ ] **Exit:** every replay in sync; save state at launch and mid-game and soft reset still work.

## P5: C only (L2)

- [ ] Wait loops (`wait_for_nmi`, `field_spare_time_loop`) at instruction granularity, so an NMI can land on any of
  their instructions with the right PC on the stack.
- [ ] Interrupt points at marks in the routines the census names; design the framework side with upstream first.
- [ ] `SOE_C_ONLY` build option: bound entries' generated bodies left out; the interpreter counted and logged.
- [ ] **Exit:** replays 01, 02, i04, i05, i06 in sync with `SOE_C_ONLY`, interpreter count zero; a long playthrough logs
  every interpreter entry.

## P6: Semantic C (optional, after the owner answers c-port.md Q1)

- [ ] Convert the 132 `soe_regs` files and other instruction-shaped C to native signatures, caller and callee together.
- [ ] Mods on C hook points instead of `hle` points.

## Owner decisions (from [../c-port.md](../c-port.md) §10)

- [ ] Q1: may L3 drop state nobody reads, or byte-exact forever?
- [ ] Q2: L1 enough, or L2 (no generated C in the release) wanted?
- [ ] Q3: may the port propose new snesrecomp PRs?
- [ ] Q4: `reconstructed-c/` stays in everscript-vscode, or a library repository of its own?
- [ ] Q5: does a binding proven only on 02/04/05/06 count as proven?
