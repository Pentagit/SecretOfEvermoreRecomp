# Design Behind the C Port (2026-12-05)

Background to [../native-and-c.md](../native-and-c.md), which says what holds today. These are the parts of the first plan that
explain *why*: what Lufia II Recompiled does (§3), how C, memory, calls and interrupts fit together (§4) and the traps (§10). "Today"
and every count in here mean 2026-12-05. The section numbers are the old plan's; its phases, numbers and work list are in git history
(`docs/c-port.md`, `docs/todo/readable-c.md`). §4.5, interrupts inside C, is the part nobody has built yet.

---

## 3. What Lufia II Recompiled does

Read 2026-12-05: [Cellenseres/Lufia2SNESRecomp](https://github.com/Cellenseres/Lufia2SNESRecomp) at `833d876` and its
library [Cellenseres/Lufia2Decomp](https://github.com/Cellenseres/Lufia2Decomp) at `9104165`. The recomp is PolyForm
Noncommercial and the library has no license file at its root. This section describes their ideas in our own words. No code,
cfg lines, tables or file layouts are copied, here or anywhere in this repository. Our earlier reading (2026-10-21) is
[lessons-from-mmx-and-lufia2.md](lessons-from-mmx-and-lufia2.md) §3.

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
([lessons-from-mmx-and-lufia2.md](lessons-from-mmx-and-lufia2.md) §2.9). SoE's script threads already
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
| An hle stub that resumes compiled at its own address (the first-instruction problem) | P1 | glue first ([roadmap.md](../roadmap.md) §6); a PR if the glue cannot |
| Interrupt delivery inside host C (§4.5 step 3) | P5 | a PR; design with upstream before writing |
| A build without generated bodies for bound entries | P5 | a generator option, or our own CMake filter on `src/gen/` |

Each goes upstream as a PR first ([pr/README.md](../pr/README.md)).

---

## 10. Risks and traps

| Risk | What protects us |
|---|---|
| C that does not charge the ROM's clocks changes the game (time-sliced engine) | marks everywhere, the cost walk, replay 01 at every NMI |
| A missing `SOE_AT` mark charges a path wrong and the desync shows up frames later | `SOE_COST_TRACE=1`; `run_checked` against older hand costs; G1's instruction traces |
| Entries into the middle of a routine, shared tails, code reached by several entries | one `hle` point per entry (loop heads already work this way); the CDL library knows mid-routine entries |
| Data inside code, self-modifying or stack-built code (the `$8F:9F46` stack-resident loop, `$80:84BE` hook) | leave them on the interpreter with the reason written down until a C form is proven ([bugs-and-todos.md](../bugs-and-todos.md) §2) |
| Binding many short pieces makes the game slower (Lufia II's rejected consumer) | bind coherent operations; measure speed at phase exits |
| The two repositories drift (C changed there, not imported here) | the import stamps the source version (`src/bound-c/README.md`); the build report names it |
| Counting the wrong thing (§2.1's disagreement) | only this repository's build report counts |
| Legal: other ports' code, ROM bytes, extracted data | ideas only, cited by revision; tables come from the user's ROM at runtime; `src/gen/` never in git |
| Heat and time on a shared machine | `npm run govern --`, `--jobs 4`, replay 01 for iteration |
