# Todo: a MesenCE hash cache and budgeted compares

**Goal (owner, 2026-12-09):** spend the least CPU per test. MesenCE's result for a replay never changes, so it runs once
per question and its hashes are kept as truth; compares look at memories every N seconds unless something differs, then
only the span between the last good and the first bad checkpoint is checked frame by frame. How to test today:
skill `replay-testing`.

Legend: `[ ]` open, `[~]` started, `[x]` done.

## Design

- **Where:** `.cache/compare/` at the repo root, in `.gitignore`. CRCs of MesenCE's memories: no game data; save states
  (below) hold memory from the ROM and stay local like `replays/local/`.
- **Key of a cache file:** SHA-256 of the ROM, of the movie file, MesenCE's version and the harness's version (a hash of
  `tools/compare/mesen.mts`'s Lua and the compare options that change what is hashed: `--align`, `--fade` is recomp-only).
  One file per key: `<rom8>-<movie8>-<mesen>-<harness8>.tsv`.
- **Contents:** one line per (key, region): `key region crc`. Lines are only added: a run that hashes keys or regions the
  file lacks appends them. A lookup that finds every (key, region) a run needs skips MesenCE.
- **Interval:** `--every <seconds>` (default 1 s = 60 keys; `--every 0` every key), beside the existing `--verbose`.
- **Bracket:** on a difference at checkpoint K with the last good K', rerun the recomp (and MesenCE only for keys the cache
  lacks) from K' to K at every key with every region; report the first differing key and its bytes.
- **Save states:** every M seconds of the movie (`--states <seconds>`), MesenCE saves a state into the cache; the recomp
  starts a bracket from the nearest state before K' through the existing MesenCE-state loader (`src/soe_mesen_state.c`),
  instead of replaying from the movie's start. The recomp's own state at that key must match MesenCE's hashes first.

## Open

- [x] `.cache/` in `.gitignore` (2026-12-09).
- [ ] Cache module (lookup, append, key) beside `recorded.mts`, unit-tested in
      `tests/compare-units.test.mts` (no ROM).
- [ ] compare.mts: use the cache for the `mesen` setup; `--every`; `--no-cache` to force MesenCE.
- [ ] Automatic bracket after a difference (replaces the rerun-to-K that only hands over bytes).
- [x] MesenCE save states every N NMIs, and a compare starting at one: `tools/compare/checkpoints.mts` (2026-12-22). By hand:
      picking the checkpoint before a difference is part of the automatic bracket above.
- [ ] Skill `replay-testing` and tools/compare/README.md updated as each part lands.
