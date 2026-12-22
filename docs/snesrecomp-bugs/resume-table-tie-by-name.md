# Function Names Decide Which Compiled Variant Resumes

**Kind:** generator bug (output depends on names). **Where:** `recompiler/v2/program_emit.py`, `emit_aot_resume_table`.

**What main does:** sorts the variants that hold an instruction by size, then by function **name**. Renaming a routine
changes which one resumes. **Evidence (2026-11-03):** with our names added, all 315 bank files were identical after
normalising the names, but 312 resume entries moved between equal-sized variants (`$0C:D224`: `$0C:D20F` or `$0C:D217`).

**Our glue:** nothing; an A/B of names must compare `dispatch_v2.c` too.

**Proposal:** break the tie by entry address. One line and a test.
