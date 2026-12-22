---
name: replay-testing
description: Compare the recomp with MesenCE on a budget. Use before running a replay or sync test, to pick replay, memories and interval, reuse recorded MesenCE hashes, or bracket the first differing frame.
---

# Skill: test sync on a budget

MesenCE is deterministic: its hashes for one ROM, movie and MesenCE build are **truth**. Record them once, keep them, and spend CPU
only on the recomp. Take the cheapest test that answers the question. Every option: `tools/compare/README.md`.

## Steps

1. **Pick the tier.** The user's words decide; otherwise the memory the change can touch does (sound: ARAM, S-DSP, sound; a binding:
   WRAM at every key). A key is one NMI, 60 a second.

   | Tier | Memories | Interval | For |
   |---|---|---|---|
   | scan | WRAM | 60 keys, `--frames N` | first feedback, a new replay |
   | standard | WRAM, VRAM, CGRAM, OAM; add ARAM, S-DSP, sound when touched | 60 keys (the default) | a fix before its commit |
   | detailed | all, picture with `--fade` | every key (`--verbose`, `--full`) | a claim of "identical", a release, a bracket |

2. **Pick the replay.**

   | Replay | Keys | When |
   |---|---|---|
   | `01-no-inputs-1-loop` | 8,592 | every code change (`ctest`); a timing change also against MesenCE itself, about 2 min |
   | `02-new-game-to-flowers` | 23,756 | in `ctest`; against MesenCE about 5 min, for input, field or sound |
   | `03-intro-to-thrax-dies-at-magmar` | 75,966 | releases, combat; about 4 min against its record |
   | `04-complete-run` | 311,006 | releases, last of all, when you expect it to pass: try `--frames 20000` first |
   | `replays/local/i*` | | scenes 01 and 02 miss (ring menu, alchemy, raptors, Mode 7); i03 (7 hours) never syncs, leave it out |

3. **Compare against the record.** Records of 01 and 02 are in `tests/recorded/`; the owner's machine has all others at every key in
   `tests/recorded/local/final/`.

   ```sh
   node tools/compare/compare.mts "recomp:build/SecretOfEvermoreSNESRecomp=<rom>" --rom <rom> \
     --replay tools/compare/replays/<name>.mmo --regions wram,vram,cgram,oam --reference <record>.crc
   node tools/compare/compare.mts mesen recomp <rom> --replay <movie> --regions <widest list> --verbose --record <new>.crc
   ```

   The second line makes a record: at the finest interval and widest list any later run needs, because a record answers only for its own.
4. **Bracket a fault.** A run that parts at checkpoint K was good at K minus the interval: run to K (`--frames`) at every key with every
   memory. In a long movie, start at a MesenCE state just before it: `tools/compare/checkpoints.mts <movie> --every 10000`, then
   `--replay .cache/compare/checkpoints/<movie>/<movie>@<nmi>.mmo` with the same record. Done when the first differing key and its bytes
   are named; the bytes need MesenCE as a setup, a record holds only hashes. Then: skill `recomp-debugging`.
5. **Report** replay, memories, interval, last key, and what was skipped.

Native against interpreted needs no MesenCE: `tools/compare/probes/native-vs-interp.mts`.

## Traps

- **Replays run vanilla.** Compare runs use a copy without mods (`out/compare/vanilla/`) unless given `--mods` or `--mesen-lua`. Outside
  compare, the switches `SOE_WS_ALIVE=0 SOE_CHEATS=0` leave the HUD and debug overlay in the picture.
- Without `--fade` the picture parts in fades, a known rounding (docs/imperfections/fade-rounding.md).
- One compare per build folder at a time, `ctest` included; copy `build/` to run two.
- A record from another MesenCE build or an older harness is not truth: record again.
- Another emulator drifts: compare with it at game events (room change, fight end), never at equal frame numbers.
- MesenCE's testrunner: exit code 255 can be success, read its output; its Lua has no `io`; a callback sees one bank mirror only.

The automatic hash cache and bracket are planned, not built: docs/todo/compare-cache.md.
