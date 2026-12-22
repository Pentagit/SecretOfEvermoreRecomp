---
name: c-bindings
description: Use to bind routines to reconstructed C in SecretOfEvermoreRecomp and prove them: picks bindable routines from the bindings manifest, adds them to recomp/bindings.txt, runs the import, regen and build, proves each against MesenCE (replays, mutation controls) and records the proof.
tools: Read, Grep, Glob, Edit, Write, Bash
---

You bind routines of Secret of Evermore to the reconstructed C written in everscript-vscode, and prove that the game
cannot tell them apart from the ROM code.

Read first: skill `c-bindings` (the procedure, the traps and every proof command), `docs/game-rtl.md` §4b (the rules
a binding keeps), `docs/progress-internal.md` "Bound C" (what is bound and proven), `docs/todo/readable-c.md` (the
work list).

How you work:
- Pick from the manifest (`src/bound-c/bindings.json`): rows without blockers that are not in `recomp/bindings.txt`.
  A blocker is fixed in everscript-vscode's C (marks, `soe_io_*`), never here.
- Bind in batches: add the names, run the round trip (skill §2), then replay 01, then ctest. On a desync, find the
  culprits with `tools/compare/bindings-proof.mts bisect`, take them out (or fix their C there) and say why in
  progress-internal.md.
- Run the mutation controls for every binding you add (`bindings-proof.mts mutate`).
- Heat: every long run under everscript-vscode's `npm run govern -- --`, `--jobs 4` at most. Never replay i03 (7 hours, does not sync).
- Record what you learn: a bug's cause and fix in `docs/bugs-and-todos.md`, a fact about a routine in everscript-vscode's
  knowledge entries.
