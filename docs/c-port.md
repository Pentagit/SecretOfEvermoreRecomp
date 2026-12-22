# Porting the Whole Recomp to C

How the recomp gets from "snesrecomp's generated C plus 19 bound routines" to "every routine of Secret of Evermore runs as
readable, reconstructed C", without losing what the recomp has now: identical to MesenCE at every NMI. It is the plan behind
the roadmap's third goal, **100 % C** ([roadmap.md](roadmap.md), "How we got here", §7). It builds on the bindings we
already have ([game-rtl.md](game-rtl.md) §4b, skill `c-bindings`) and on what Lufia II Recompiled did with 2,307 bound
routines.

The work list: [todo/readable-c.md](todo/readable-c.md). Since 2026-12-08 P1 is done (all 321 rows bound, 299 of 302 run
as C); the order for the other ~1,125 routines (waves, batches, census by heat and call layer) is everscript-vscode's
`docs/recomp/c-strategy.md`, where the C is written.

Written 2026-12-05. Numbers carry their source and date; a plan does not stay current, so check the sources before
acting on one.

---

## 1. What "the whole recomp in C" means

Today three kinds of code run the game:

| Kind | Where it comes from | Readable | In git |
|---|---|---|---|
| Generated C | snesrecomp, from the user's ROM (`tools/regen.sh` → `src/gen/`) | no: one C statement block per 65816 instruction | never |
| Interpreted | snesrecomp's interpreter, for what is not compiled | no | — |
| Bound C | everscript-vscode's `reconstructed-c/`, imported to `src/bound-c/`, bound by `hle` lines | yes | yes |

**The goal** is that the game's own logic runs as bound C. Each routine is written as a person would write it: names,
structs, enums, no register shuffling (everscript-vscode skill `c-style`). Generated C and the interpreter stay as the
fallback and the oracle, and are no longer how the game normally runs.

There are three levels, each a release-worthy state of its own:

| Level | Game logic | Generated C | Contract | Model |
|---|---|---|---|---|
| **L1: every routine has proven C** | bound C wherever it is admitted (§4.4); generated C where it is not | compiled in, needed | identical to MesenCE at every NMI | Lufia II today |
| **L2: the game runs from our C** | bound C, always admitted | not compiled into the release; the interpreter remains a safety net that is counted and logged | identical to MesenCE at every NMI on every proven replay | zelda3, smw (C plus emulated PPU/APU) |
| **L3: semantic C** | bound C without the 65816's leftovers (stack bytes, dead flags, register widths) wherever no reader exists | gone | an owner decision (§10, Q1) | none of the SNES ports claims this with a proof |

**Stays emulated at every level:** the PPU, the APU (SPC700 and S-DSP: the sound driver is a program in ARAM, not CPU
code) and DMA/HDMA, which is snesrecomp's hardware with our timing (PR 6, [framework.md](framework.md)). A native renderer
or audio is a host feature on top (§9), not part of the port.

**Stays the user's:** the ROM. Data (tables, scripts, graphics, music) is read from the user's ROM at runtime, as the
bound C already does (`ROM8`/`ROM16`). Nothing extracted goes into git (AGENTS.md rule 1).

**Not a goal:**
- **Improving the game.** Reconstructed C documents what the ROM does and is never changed to be faster or nicer
  (everscript-vscode AGENTS.md rule 11). Lufia II's default build fixes original bugs (its README, "Bug fixes"); ours does
  not. Fixes and enhancements are mods ([mods/README.md](mods/README.md)), and with every mod off the game is vanilla.
- **A matching decompilation.** The C has to behave like the ROM, not reassemble to it. The Calypsi build
  (everscript-vscode `docs/reverse-engineering/c-to-rom.md`) is a test of the C, not a goal.
- **PAL or other releases.** Everything here is the US ROM (`rom_identity.txt`). Addresses do not carry over
  (everscript-vscode `docs/evermore-releases.md`).

---

## 2. Where we are (2026-12-05)

### 2.1 Numbers

| What | Count | Source |
|---|---|---|
| Roots / variants snesrecomp generates (with the CDL seeds) | 4,126 / 5,875 | `src/gen/program_manifest.json`, regenerated 2026-12-05 |
| Generated C | 318 files, about 8.3 M lines | `src/gen/`, same build |
| Routines recorded running, one file each in Open Evermore's code kind | 1,448 | everscript-vscode `docs/open-evermore/code.md` (2026-11-28) |
| Routines run by the old replay 01 / holding 50 % / 90 % / 99 % of its instructions | 664 / 9 / 76 / 233 | [roadmap.md](roadmap.md) §7 (2026-11-04) |
| Reconstructed C files in everscript-vscode | 519: 292 with `SOE_BIND` (321 bindings), 224 sketches without `soe.h`; 128 still use the `soe_regs` register struct | `reconstructed-c/`, counted 2026-12-05 |
| Bindings everscript-vscode's manifest admits as they stand | 136 of 321 (165 need `SOE_AT` marks, 46 I/O through `soe_io_*`, a few C dependencies, 1 `STP`, 1 8-bit X) | `src/bound-c/bindings.json`, 2026-12-05 |
| Routines bound here | 135 that can run as C: 18 hand-written helpers and 117 generated rows; 90 proven (C ran on 01 or 02, both in sync, mutation caught); `anim_start_record`'s helper never runs its C | [progress-internal.md](progress-internal.md), "Bound C" |
| `hle` lines in `recomp/seed-exclusions.txt` | 146: 19 hand-written C helpers, `entity_sleep_wake` (ROM, a mod hook), 9 mod hook points, 117 generated | counted 2026-12-05 |
| Native share (compiled + C) | 99.81 % of replay 01, 99.73 % of 02 | [progress.md](progress.md), "Shares" (the most recent figures live there) |
| C share of the instructions | 52.70 % of replay 01, 47.74 % of 02, mostly the two NMI waits | [progress.md](progress.md), "Shares"; why that flatters: [research/bound-c-on-main.md](research/bound-c-on-main.md) |

**Which counts count.** everscript-vscode's dashboard claimed "315 bound under G1" and "403/403 clean C" with nothing behind
them; since its 0.497.0 it points at the manifest and at this repository instead. G1 still keeps no per-routine record.
**The only counts this plan trusts are the ones a build here measures**: a routine counts as C when this repository runs it
as C on a replay that stays in sync, with the mutation control caught.

### 2.2 How one routine becomes C today

The full rules are in [game-rtl.md](game-rtl.md) §4b and the `c-bindings` skill. In short:

1. everscript-vscode: C in `reconstructed-c/<bank>/`, `SOE_AT(pc)` marks on its basic blocks, G1 against the ROM
   (`tools/c-to-rom/g1.mts`: captured and fuzzed entry states, registers, flags, S, WRAM, mutation caught).
2. Here: `tools/import.mts` copies it to `src/bound-c/`, an `hle <pc24> <Helper> body=<pc24>` line binds it, a
   hand-written helper in `src/soe_bindings.c` adapts `CpuState` to the C.
3. The helper **admits** the C only when it can prove nothing observable happens inside: the routine ends before the
   slice's deadline (DRAM refresh stops aside), no IRQ is possible, and it charges exactly the clocks bus-exact code would
   (`src/soe_cost.c` walks the ROM's bytes between marks). Otherwise the first instruction runs and the compiled code
   takes over at `body`.
4. Proof: replay 01 identical to MesenCE at every key, `SOE_HLE_STATS=1` shows the C path ran, and
   `SOE_HLE_MUTATE=<name>` is caught. A row goes into [progress-internal.md](progress-internal.md), "Bound C".

### 2.3 What stops the next routine (2026-12-05)

Solved on 2026-12-05, in the glue, with no framework change: C calls ROM code (`soe_call_rtl/rts`), C reaches I/O
(`soe_io_*`), and a binding is generated from everscript-vscode's manifest (one name in `recomp/bindings.txt`, skill
`c-bindings`). What still stops a routine:

| Blocker | Effect | Where recorded |
|---|---|---|
| No `SOE_AT` marks, or branch targets without one | the routine cannot be charged exactly: the generator refuses it (165 of 321 bindings) | the manifest's blockers; everscript-vscode `tools/c-to-rom/check-marks.mts` |
| I/O written as plain memory in the C | not timed on the bus: refused (46) | the manifest's blockers |
| A loop | no static bound: needs a measured `bound=` (`SOE_HLE_MEASURE`) | `recomp/bindings.txt` |
| 8-bit X at the entry | the generic helper binds 16-bit X only (1 routine) | the manifest's blockers |
| Admission is all or nothing per call | a long routine runs as C only if it fits a slice; the raycast had to be split into steps | [game-rtl.md](game-rtl.md) §4b |
| The first instruction at a deadline is interpreted | the largest interpreted item left (about 0.2 M of 0.3 M on 01); generic rows have no `first` at all | [roadmap.md](roadmap.md) §6 |
| G1 has no per-routine record | "G1-rated" in a file header is not proof; only the replays here are | everscript-vscode `docs/disassembly/PROGRESS.md` |

---|---|---|
| C cannot call ROM code (`soe_call_rts`/`soe_call_rtl` missing) | any routine with an unbound callee stays ROM code (`entity_sleep_wake`, the scheduler tick) | [roadmap.md](roadmap.md) §7, [widescreen/bindings.md](widescreen/bindings.md) |
| Bound C may touch only WRAM and registers | the multiplier, divider, DMA and PPU registers need modeled wrappers (`soe_multiply`), or the routine is not bindable (`map_tile_collision_probe`, 3.03 M interpreted instructions on 01) | `c-bindings` skill §2, [research/bound-c-on-main.md](research/bound-c-on-main.md) (b) |
| One hand-written helper per binding | the glue, not the C, is the cost of each binding | `src/soe_bindings.c` |
| Admission is all or nothing per call | a long routine runs as C only if it fits a slice; the raycast had to be split into steps | [game-rtl.md](game-rtl.md) §4b |
| The first instruction at a deadline is interpreted | the largest interpreted item left (about 0.2 M of 0.3 M on 01) | [roadmap.md](roadmap.md) §6 |
| Only replay 01 is a mandatory proof | a routine replay 01 never calls cannot be proven by the usual loop | AGENTS.md rule 5, `c-bindings` skill §3 |

---

## 3. What Lufia II Recompiled does

Read 2026-12-05: [Cellenseres/Lufia2SNESRecomp](https://github.com/Cellenseres/Lufia2SNESRecomp) at `833d876` and its
library [Cellenseres/Lufia2Decomp](https://github.com/Cellenseres/Lufia2Decomp) at `9104165`. The recomp is PolyForm
Noncommercial and the library has no license file at its root. This section describes their ideas in our own words. No code,
cfg lines, tables or file layouts are copied, here or anywhere in this repository. Our earlier reading (2026-10-21) is
[research/lessons-from-mmx-and-lufia2.md](research/lessons-from-mmx-and-lufia2.md) §3.

### 3.1 The shape

| | Lufia II | Us |
|---|---|---|
| Reconstructed C | a separate repository, a static library built on its own with no ROM, warnings as errors in CI | everscript-vscode's `reconstructed-c/`, copied in by `tools/import.mts` |
| Size | 2,307 functions, all marked verified; 611 `.c` files, about 164 k lines, one folder per subsystem (actor, battle, field, menu, party, spc, text, title, world, ...) | 519 files, one per routine, by bank |
| Function state | one metadata file per function: address, symbol, source file, entry/exit M/X, status (draft, verified, ...) | the `hle` line, the C file's header, progress-internal.md |
| WRAM names | a catalog file that generates the C header | everscript-vscode's knowledge entries generate `soe_ram.h` |
| Binding table | a TOML list, address → bridge function, 2,307 entries | `hle` lines |
| Glue | a bridge per function (about 560 bridge files) | a helper per binding in `src/soe_bindings.c` |
| Switches | decomp on/off, reference-only (compiled but never selected); every build writes which routines ran as C, which stayed on recomp code, which are host overrides | `SOE_RECONSTRUCTED_C` present or not; no build report yet |
| Proof | captured entry states (a capture build records entry/exit state, WRAM snapshots and bus traces for chosen PCs), differential test of CPU, WRAM, MMIO and ordered accesses, mutation controls, no-access guards; **private**, not reproducible by others | G1 in everscript-vscode (reproducible from the user's ROM), replay 01 against MesenCE, `SOE_HLE_MUTATE` here, all committed |

### 3.2 Ideas worth taking

1. **Two layers of C.** Their code style knows a "CPU-helper dialect" (instruction-shaped C that keeps M/X widths, flags,
   DB/DP and the stack visible through a CPU-state struct and a byte-level memory interface) and a "semantic layer"
   (ordinary C, real return values, no emulated flags). A routine is converted to the semantic layer only when no caller
   depends on leftover register or flag state; otherwise **caller and callee are converted together**. That is the rule we
   need for leaving `soe_regs` behind (§4.1).
2. **Continuation boundaries.** A C routine may stop at an exact ROM PC and hand the rest to the original code. Our
   raycast does this at `$9F43`. As a general mechanism it lets a long routine be C up to the part that cannot be proven yet.
3. **Admission, measured.** Their runtime audit counts every call to a bound routine and why it was not admitted. In a
   battle replay all rejections of their biggest loops were the clock window, the same thing as our slice deadline. Their
   conclusion: the remaining interpreted work "is not missing C", and binding more short pieces made the game slower.
   They prefer "larger coherent native operations over more short hooks". For us that means binding whole subsystems,
   not single instructions, and measuring the admission rate, not only the binding count.
4. **Coverage is not runtime share.** They state that 2,305 of 2,568 known entries bound (89.76 %) is neither
   decompilation coverage nor a share of runtime work. We need the same three numbers kept apart (§8).
5. **A reference-only mode.** The C is compiled and linked but never selected. Every routine of `reconstructed-c/` can be
   compiled here (G0) long before it is bound.
6. **Their open gaps are ours too.** Save states are disabled "until the hybrid CPU resume context is serialized"; soft
   reset is disabled (their ISSUES.md). Our save states already serialize the resume context (the `SEXC` chunk); keep them
   working at every phase (§7).

### 3.3 Where SoE differs

- **Time-sliced engine.** How much work SoE does per frame depends on cycle counts: the spare-time loop runs tasks until
  the NMI (everscript-vscode `c-to-rom.md` §7a). C that does not charge the ROM's clocks changes the game, not just its
  speed. Lufia II admits C under clock windows too, but our proof is stronger: identical to MesenCE at every NMI, every
  byte (AGENTS.md rule 4).
- **Public proof.** Their differential tests are private. Ours must stay reproducible by anyone with the ROM: G1 from
  the user's ROM, replays as input only, MesenCE runs as CRCs.
- **One owner of the C.** The C is written and G1-proven in everscript-vscode, where the VFS, the knowledge entries and the
  Calypsi gate live. Their library is its own repository; whether ours should be is open (§10, Q4).

The zelda3 / smw lineage (C running beside the original in lockstep, RAM compared every frame) is summarized in
everscript-vscode `docs/reverse-engineering/c-to-rom.md` §1. Its "compare after each frame" works because those engines
finish a frame's work before the NMI. SoE's does not always, which is why §4.5 exists.

---

## 4. Architecture of the C port

### 4.1 CPU state: from registers to arguments

| Stage | What a routine's C looks like | When |
|---|---|---|
| `soe_regs` shell | takes and returns the register struct; 132 files today | allowed for imported C, not for new C |
| Native signature + thin shell | `uint16_t direction_index_from_signed_byte_pair(int8_t dx, int8_t dy)`, and a generated adapter that reads A/X/Y from `CpuState`, calls it, writes the results back with the flags the caller reads | **the default for every binding** |
| Pure C call | a C caller calls the C callee directly; no `CpuState` in between | when caller and callee are both C and no ROM code reads the registers between them |

The adapter is the only place that knows about the 65816. It writes back exactly what the asm leaves, and only that:
registers, flags, S and the open bus where a reader exists (game-rtl §4b, "Same state"). **Which outputs have readers** is
a fact about the callers, recorded once per routine (everscript-vscode `tools/c-to-rom/check-callers.mts` checks this) and
not guessed. A flag nobody reads is still written while generated code may be the caller. It is dropped only at L3.

### 4.2 Memory: WRAM as names, the rest through the bus

- **WRAM:** named accessors and record structs from `soe_ram.h` (generated from everscript-vscode's knowledge entries;
  `EntityRecord` from `data/types.json`). A raw address in bound C is a missing name: fix it in the knowledge entries.
- **ROM data:** `ROM8`/`ROM16` (store the index in a local first: the macros evaluate arguments twice, `c-bindings` §2).
- **Stack bytes that are observable:** a `JSL` leaves its return address below S and the replays hash it, and `PHB`/`PEA`
  leave bytes too. The adapter or the cost walk writes them (today `soe_cost.c` writes the `JSL` frames). They are part
  of the contract until L3.
- **I/O (new):** a bus interface for bound C: `soe_io_read8/write8(addr)` at the current virtual clock, routed to
  snesrecomp's bus and charged as the bus charges. The multiplier, divider, DMA and PPU registers then need no
  per-routine wrapper. The ordered list of I/O accesses becomes part of G1 (it already is: "I/O writes in order",
  `c-to-rom.md` §4). This removes the WRAM-only rule of `c-bindings` §2.4. It needs no framework change if the bus entry
  points snesrecomp exports are enough; if not, it is a framework PR (§4.7).

### 4.3 Calls: C to C, C to ROM, ROM to C

| Direction | Today | Needed |
|---|---|---|
| ROM (generated) → C | `hle_func` stub → helper → C | the same, with a generated adapter (§4.1) |
| C → C | only inside one file | direct calls; the callee's adapter is skipped when the caller is C |
| C → ROM | `soe_call_rtl/rts` (2026-12-05) | `soe_call_rtl(pc24, &regs)` / `soe_call_rts`: push the return frame the `JSL`/`JSR` would push, run the callee as generated code until it returns to that frame, give the registers back. Under admission (§4.4), the callee's whole path must fit, or the C stops at a continuation boundary before the call |

**Order follows the call graph, bottom-up.** If callees become C first, `C → ROM` is needed only at the frontier, and
the frontier shrinks as the port goes on. The call graph comes from the generated program (`program_manifest.json`
nodes and their call edges) and from everscript-vscode's CDL library.

**Indirect control flow** (jump tables, `jsr (abs,x)` dispatchers, the script VM's opcode table, the `jml [$0125]` NMI
hook, stack-resident loops) becomes a `switch` or a function-pointer table in C, built from the same table in the ROM at
runtime (no ROM bytes in git). The dispatcher is bound only after all its targets are C or reachable through `C → ROM`.

### 4.4 Admission: when C may run

Bound C runs in one host step, so it may run only when nothing observable can happen inside it (game-rtl §4b). The
port keeps this rule and makes it cheaper to satisfy:

1. **Charge from marks, always.** Every bound routine charges what the ROM would, from its `SOE_AT` marks, so the clock
   stays exact whether or not anyone watches. The walk needs the ROM's bytes, which the user's ROM supplies at startup.
   A cost table per mark pair, computed once at load, would make the walk free at runtime. That is a speed change of the
   glue, not of the C.
2. **Admit by the worst case, decide by the path.** The helper's `fits(cpu, bound)` uses an upper bound; a tighter bound
   per routine (the longest path between marks) admits more calls. Measure each binding's admission rate (`SOE_HLE_STATS`).
   A rate under about 90 % on the replays is a reason to split the routine at a continuation boundary, not to drop the
   rule.
3. **Continuation boundaries for long routines.** A routine that cannot fit a slice is written as steps (the raycast's
   `raycast_start` / `raycast_step`): everything carried over lives in WRAM and on the stack where the asm keeps it, so the
   compiled code can take over between any two steps.
4. **Interrupts.** The NMI and IRQs are taken between slices, so admitted C never sees one. §4.5 is what this costs for
   a C-only build.

### 4.5 The hard part: interrupts in a C-only build (L2)

At L1 every non-admitted call falls back to generated code, so exactness is free. At L2 there is no generated code to
fall back to, and three things become visible:

- **Where an interrupt lands.** The NMI pushes the interrupted PC and flags onto the stack, and the replays hash that
  stack. So the C must be at a state equal to the ROM's state at an instruction boundary, at the exact clock.
- **What the handler sees.** The NMI handler reads WRAM the interrupted code may be halfway through writing.
- **Lag frames.** In a normal field frame, all work ends before the NMI and the CPU waits in `wait_for_nmi` or
  `field_spare_time_loop`, both already bound at their loop heads. In a lag frame, the NMI lands inside arbitrary game
  logic.

Proposed path:
1. **Measure first (P0):** an NMI/IRQ landing census over replays 01, 02, i04, i05 and i06: per interrupt, the interrupted
   PC and routine. Unverified expectation: almost all NMIs land in the two wait loops.
2. **Wait loops at instruction granularity.** The two loops are a few instructions each. Their C can run per instruction
   (or per pass with an exact clock per instruction), so an interrupt can be taken at any instruction inside them, with
   the PC the stack needs.
3. **Elsewhere, interrupt points at marks.** In a C routine where the census shows interrupts land, put a mark at every
   instruction boundary an interrupt can reach. When the clock crosses the interrupt's time, the C calls the handler
   (itself C) at that mark, with the mark's PC pushed. This is exact, and it costs one clock check per mark only in
   those routines.
4. **What is left runs on the interpreter**, counted. L2 is reached when that count is zero on every proven replay.

This is the part with the most risk (§10, Q2). MMX's lesson applies: do not turn the task scheduler into C fibers.
MMX did, then went back to running the real scheduler with compiled task bodies
([research/lessons-from-mmx-and-lufia2.md](research/lessons-from-mmx-and-lufia2.md) §2.9). SoE's script threads already
keep their resume PC in WRAM (entity record `+$0B`/`+$0D`, everscript-vscode's WRAM map). In C a thread step is a
`switch` on that stored PC, so the WRAM stays what the game writes and no host stack is kept between frames.

### 4.6 The hardware layer

The PPU, APU, DMA/HDMA and the frame driver stay snesrecomp's, with our hooks (`src/soe_frame_driver.c`,
`src/soe_ppu_fixes.c`). Bound C reaches them only through the bus interface (§4.2), so the per-access timing of PR 6
holds for C too. The C never writes to a PPU structure directly.

### 4.7 What the framework needs

The framework is never edited by hand (AGENTS.md rule 2). The port needs from it, in the order the phases reach them:

| Need | Phase | Likely form |
|---|---|---|
| Call generated code from C and get control back at a frame (`C → ROM`) | P1 | done in the glue (2026-12-05: `cpu_dispatch_call_pc_pushed`), no PR |
| A bus access from host C at the current clock | P1 | done in the glue (2026-12-05: `soe_io_*` on the paced bus), no PR |
| An hle stub that resumes compiled at its own address (the first-instruction problem) | P1 | glue first ([roadmap.md](roadmap.md) §6); a PR if the glue cannot |
| Interrupt delivery inside host C (§4.5 step 3) | P5 | a PR; design with upstream before writing |
| A build without generated bodies for bound entries | P5 | a generator option, or our own CMake filter on `src/gen/` |

Each goes upstream as a PR first ([pr/README.md](pr/README.md)).

---

## 5. Phases

Each phase has an entry condition, the work, and an exit condition a build here can measure. A phase may overlap the next
one. P2 and P3 run side by side.

### P0: Inventory and measurement

- **Entry:** now.
- **Work:**
  - A **build report**, written by every build: for each routine (`program_manifest.json` node), whether it ran as C,
    compiled or interpreted on a given replay, with call counts and admission rate (roadmap §7, "A build report").
  - **Reference-only build:** compile every file of the imported `reconstructed-c/` (G0) without binding it, as Lufia II
    does. A file that does not compile is reported, not skipped.
  - **Reconcile the counts** of §2.1 with everscript-vscode's dashboard. The dashboard is wrong where it differs from
    the build report (fix it there).
  - **NMI/IRQ landing census** (§4.5).
  - **Call graph and frontier:** for each routine, its callees and whether they are C; the list of routines whose callees
    are all C ("ready").
- **Exit:** the report exists and progress-internal.md cites it; the census is written down in a research note.

### P1: Make a binding cheap

- **Entry:** P0's report.
- **Work:**
  - **Generated adapters.** The `hle` line (or a binding table next to it) names the C function and its signature; a tool
    writes the helper: admission, marshalling, the stats entry, the mutation hook, the fallback at `body`. Hand-written
    helpers stay only for loop heads and stepped routines.
  - **`C → ROM` calls** (§4.3) and the **bus interface** (§4.2).
  - **The first-instruction problem** (roadmap §6).
  - **Batch proof tooling:** bind N routines, run replay 01 once; on a desync, bisect the set (`tools/bisect.js`). Run the
    mutation controls one routine at a time, at most four jobs, under `npm run govern` (everscript-vscode
    `test-discipline` §4).
- **Exit:** a new routine with G1 in everscript-vscode needs one `hle` line and no C in `src/soe_bindings.c`;
  `entity_sleep_wake` and `map_tile_collision_probe` are bound and proven.

### P2: The hot set

- **Entry:** P1.
- **Work:** bind the routines that run most, from the build report, bottom-up: 76 routines held 90 % of old replay 01's
  instructions and 233 held 99 % (roadmap §7). The decompressors, the room tilemap loader and the collision unpacker are
  already next (roadmap §7).
- **Exit:** at least 90 % of replay 01's instructions run as C **not counting the two NMI waits** (§8, M2), replay 01 in
  sync, every binding's mutation caught.

### P3: Subsystems

- **Entry:** P1. It runs beside P2.
- **Work:** one subsystem at a time, every routine of it, including the cold ones. "Cold" here means a routine no
  committed replay calls; it needs a replay or a headless script that reaches it
  ([headless-exploration.md](headless-exploration.md)).

| Subsystem | Banks (main code) | Bound now | Knowledge | Notes |
|---|---|---|---|---|
| Boot, hardware helpers, RNG, DMA queues | `$80` | 5 | good | the multiplier/divider wrappers move to the bus interface |
| NMI / vblank handler | `$80` | 0 | partial | its own phase (P4): it is the interrupt |
| Main loop, field tick, spare time | `$80`, `$8E`, `$8F` | 2 (loop heads) | good | P4 |
| Entities: pool, planes, depth, sleep/wake, companion | `$8F` | 7 | good | `entity_sleep_wake` needs its marks |
| Collision, elevation, raycast | `$8F`, `$90` | 5 | good | |
| Sprites and OAM | `$80`, `$8F` | 3 | good | |
| Map loading, decompressors, animated tiles | `$80`, `$8C`, `$90` | 1 | good (everscript-vscode map-format docs) | roadmap §7's next targets |
| Animation VM | `$90` | 1 (falls back) | good (skill `animation-script`) | a dispatcher: §4.3 |
| Event script VM | `$8C`, `$8D` (unverified) | 0 | good (everscript-vscode `docs/scripts/`) | the largest dispatcher; opcode handlers first |
| Enemy AI, spawner | `$8F` | 0 (4 mod hook points) | partial | the widescreen hooks move from `hle` points to C hook points (§9) |
| Combat, alchemy | `$C4` tables; code banks unverified | 0 | partial (skill `alchemy-spell-mechanics`) | |
| Menus, ring menu, HUD | unverified | 0 | partial | |
| Sound driver interface (CPU side) | `$8E` | 1 | partial | the SPC700 program itself stays emulated |

  The bank and knowledge columns come from the bound routines' addresses and everscript-vscode's skills and docs. The
  "unverified" cells need P0's report before they are planned.
- **Exit per subsystem:** every routine the build report attributes to it is bound; every replay that reaches it is in
  sync; every binding's mutation is caught; its admission rates are recorded. A subsystem doc in everscript-vscode
  links its C.

### P4: Engine core

- **Entry:** the subsystems that the scheduler and the NMI handler call are done.
- **Work:** the NMI handler, the main loop, the field tick, the script thread scheduler (threads as a `switch` on the
  stored resume PC, §4.5), the boot path. MMX's lesson: prove the C scheduler against the ROM scheduler with compiled
  task bodies before it replaces it.
- **Exit:** every replay in sync with the engine core as C, and save states and soft reset still work (§7).

### P5: C only (L2)

- **Entry:** the build report shows no routine running compiled on any proven replay, outside the frontier list.
- **Work:** interrupt landing (§4.5), a build option `SOE_C_ONLY` that leaves bound entries' generated bodies out of the
  build, and the interpreter as a counted, logged safety net.
- **Exit:** replays 01, 02, i04, i05 and i06 in sync with `SOE_C_ONLY`. The interpreter count is zero on all of them. A long
  playthrough (see §6) logs every interpreter entry.

### P6: Semantic C and host features (L3, optional)

- **Entry:** P5, and the owner's answer to §10 Q1.
- **Work:** convert the remaining `soe_regs` and dialect C to the semantic layer, caller and callee together (§3.2).
  Under the owner's chosen contract, drop stack bytes and flags no reader sees. Mods move to C hook points (§9).
- **Exit:** defined by the owner's answer.

---

## 6. The per-routine workflow at scale

| Step | Where | Tool | Gate |
|---|---|---|---|
| 1. Pick | here | build report: "ready" routines (all callees C), sorted by instructions | — |
| 2. Read | everscript-vscode | `soe://rom/code/<name>/` (asm, info, existing C), knowledge entries (skill `code-vfs`) | — |
| 3. Write C | everscript-vscode `reconstructed-c/` | skill `c-style`: names, structs, native arguments, `SOE_AT` marks at every block, branch target and fall-through | G0 |
| 4. Prove per routine | everscript-vscode | `node tools/c-to-rom/g1.mts <name>`: captured and fuzzed states, mutation caught | G1 |
| 5. Record | everscript-vscode | knowledge entry for every fact learned (its AGENTS.md rule 2) | — |
| 6. Import and bind | here | `node tools/import.mts --from <checkout>`; the `hle` line; generated adapter (after P1) | build |
| 7. Prove in the game | here | `SOE_HLE_STATS=1` (C path ran), replay 01 against MesenCE, `SOE_HLE_MUTATE=<name>` caught | replay 01 |
| 8. Record | here | a row in progress-internal.md, "Bound C"; game-rtl §4b's table | — |

**Batching.** Steps 3–5 run in parallel in the `c-binding` worktree (`c-bindings` skill §4) or by the `c-bindings` and
`decomp-curator` personas. Step 7 runs once per batch, and a failing batch is bisected. Mutation controls are one run
each, at most four in parallel, under `npm run govern`.

**Routines replay 01 does not reach.** Replay 01 stays the mandatory test, and replays 02, i04, i05 and i06 do not block
([testing.md](testing.md)). A binding that only another replay reaches is proven on that replay and marked so in its
row. The local 7-hour replay i03 does not sync and never counts. A routine no replay reaches gets a headless script first. Until then it
stays "bound, unproven" and is not counted in M1.

---

## 7. Verification at whole-game scale

| Check | Proves | When |
|---|---|---|
| G1 (everscript-vscode) | the C equals the ROM routine on captured and fuzzed entry states, I/O order included | every edit of the C |
| Replay 01 against MesenCE, every NMI, every byte | the binding changes nothing the game can see, timing included | every binding batch, every commit that changes timing |
| `SOE_HLE_MUTATE=<name>` | the replay can catch this binding being wrong | once per binding, again when its admission changes |
| Replays 02, i04, i05, i06 | more of the game | at phase exits |
| Native against `--interpreted` | compiled code equals the interpreter (the oracle inside snesrecomp) | at phase exits |
| Save state at launch and mid-game, soft reset | the C keeps no host state outside WRAM and the resume context | at P1, P4 and P5 exits |
| CDL coverage of the bound C | which bound instructions the replays never ran | in the build report |

What this never proves: the whole game. Replays prove their routes
([research/great-recomp-gap-analysis.md](research/great-recomp-gap-analysis.md)). A full playthrough recorded as a replay
that syncs is its own project (roadmap §3).

**Nothing is masked.** A difference found while porting is a bug or an imperfection with a file in
[imperfections/](imperfections/README.md), never an exclusion from the compare (AGENTS.md rules 4 and 6).

---

## 8. Metrics and the tracker

Four numbers, never merged into one, each per replay and written by the build report:

| | Metric | Why |
|---|---|---|
| M1 | **Routines as proven C** / routines the replay runs | the port's coverage |
| M2 | **Instructions as C, the two NMI waits excluded** / all instructions | how much work the C does; the waits flatter the share (bound-c-on-main) |
| M3 | **Admission rate** per binding: calls run as C / calls | finds bindings that exist but rarely run (Lufia II's audit) |
| M4 | **`C → ROM` call sites left** | the frontier; zero at P4's exit |

Tier native (compiled against interpreted) stays as [progress.md](progress.md) reports it.

Proposed table in progress-internal.md, one row per phase or subsystem:

```markdown
| Phase / subsystem | Routines (C / run on 01) | M2 on 01 | Lowest admission | C → ROM left | Replays in sync | Date |
|---|---|---|---|---|---|---|
| P2 hot set | <c> / <run> | <x> % | <y> % (<routine>) | <n> | 01, ... | <date> |
```

---

## 9. What a port in C unlocks

- **Mods without hook points in generated code.** Today a mod needs an `hle` point at a ROM PC (widescreen E6 at the AI's
  exits, the convenience mod at the field tick, `seed-exclusions.txt`). In C, a mod is a hook at a C call boundary,
  compiled in a file of its own. The documented C stays as it is, and with every mod off the game is vanilla
  ([mods/README.md](mods/README.md)). Fixes of original bugs belong here too, as an option, never in the documented C.
- **Widescreen** decisions on named fields instead of addresses ([widescreen/README.md](widescreen/README.md),
  [widescreen/bindings.md](widescreen/bindings.md)).
- **Speed:** C admitted in one step runs at host speed. The emulated hardware is the cost that remains
  ([research/bound-c-on-main.md](research/bound-c-on-main.md)).
- **Other hosts** (handhelds, consoles) once L2 removes the generated program. Lufia II has a Vita port.
- **Back into the ROM:** the same C compiles to 65816 with Calypsi (everscript-vscode `c-to-rom.md`), so a routine that is
  readable here is also moddable in the ROM.
- **Debugging:** everscript `.evs` scripts with a C script VM can be stepped in the native build
  ([research/evs-script-debugging.md](research/evs-script-debugging.md)).

---

## 10. Risks, traps and open questions

### Risks and traps

| Risk | What protects us |
|---|---|
| C that does not charge the ROM's clocks changes the game (time-sliced engine) | marks everywhere, the cost walk, replay 01 at every NMI |
| A missing `SOE_AT` mark charges a path wrong and the desync shows up frames later | `SOE_COST_TRACE=1`; `run_checked` against older hand costs; G1's instruction traces |
| Entries into the middle of a routine, shared tails, code reached by several entries | one `hle` point per entry (loop heads already work this way); the CDL library knows mid-routine entries |
| Data inside code, self-modifying or stack-built code (the `$8F:9F46` stack-resident loop, `$80:84BE` hook) | leave them on the interpreter with the reason written down until a C form is proven ([bugs-and-todos.md](bugs-and-todos.md) §2) |
| Binding many short pieces makes the game slower (Lufia II's rejected consumer) | bind coherent operations; measure speed at phase exits |
| The two repositories drift (C changed there, not imported here) | the import stamps the source version (`src/bound-c/README.md`); the build report names it |
| Counting the wrong thing (§2.1's disagreement) | only this repository's build report counts |
| Legal: other ports' code, ROM bytes, extracted data | ideas only, cited by revision; tables come from the user's ROM at runtime; `src/gen/` never in git |
| Heat and time on a shared machine | `npm run govern --`, `--jobs 4`, replay 01 for iteration |

### Effort

1,448 routines are recorded running and 19 are bound and proven here. 519 have C in some state. How fast the rest goes
depends on P1. Today the glue is written by hand for each binding. After P1, a binding should be a line and a replay run,
and the C (with G1) becomes the cost, which is work in everscript-vscode. No estimate in hours is given: no binding has
been made with generated glue yet, so there is nothing to measure it on. Measure the first 20 after P1 and plan from
that.

### Questions for the owner

1. **Q1, L3's contract.** Once no generated code is left, may the C stop writing state nobody reads (dead flags, stack
   bytes) when this breaks "identical at every NMI" only in those bytes? Or does the port stay byte-exact forever, with
   any semantic simplification only under an `#ifdef` that is off by default?
2. **Q2, L2 at all?** Is L1 (every routine has C, generated C kept as the exact fallback, as in Lufia II) the goal, or is
   L2 (no generated C in the release) wanted? L2 needs §4.5 and at least one framework PR.
3. **Q3, framework work.** May P1 and P5 propose new snesrecomp PRs (calls from host C into generated code, interrupt
   delivery inside host C), or must the port fit the framework as it is?
4. **Q4, where the C lives.** Keep `reconstructed-c/` in everscript-vscode with the import (today), or move it to a
   library repository of its own that both repositories pin, as Lufia2Decomp does? The import keeps this repository
   standalone either way.
5. **Q5, proof per binding.** Is a binding that only replays 02, i04, i05 or i06 reach "proven", given that replay 01 is the
   only mandatory test?
