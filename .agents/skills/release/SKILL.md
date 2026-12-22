---
name: release
description: Use when the owner asks to release a version, or to prepare, test, publish or repair one: the release/X.Y.Z branch, moving to snesrecomp's main, every test on that commit, main and the GitHub release, merging back.
applyTo: "**"
---

# Skill: release

`develop` → `release/X.Y.Z` (newest snesrecomp, every test, packs) → `main` (publishes those packs) → back into `develop`.
Branches, versions and what a pack is: [docs/releasing.md](../../../docs/releasing.md). Publish only on the owner's word. A
step may be left out only when the owner says so for this version; name it in the report.

## 1. Branch

`git fetch`, `develop` clean and equal to `origin/develop`. `VERSION` is the version to release and `CHANGELOG.md` has its section,
written for players: what is new, known limits, no claim a test below did not show. Then `git switch -c release/X.Y.Z`.
Features stay on `develop`; the branch takes only the framework move and fixes.

## 2. Newest snesrecomp

`git -C snesrecomp fetch origin && git -C snesrecomp log --oneline HEAD..origin/main`. Nothing new: go on. Otherwise follow "Moving to
a new framework state" in [docs/framework.md](../../../docs/framework.md) and commit pins, submodule, dropped glue and ticket states
together. If it parts from MesenCE and no glue fixes it in reasonable time, keep the old pin, write the ticket and tell the owner.
Done when the pin is upstream's main, or the reason it is not is written down.

## 3. Every test, on the commit to release

A fix restarts this step. `<rom>` is the USA ROM. Long runs go under everscript-vscode's governor
(`node <everscript-vscode>/tools/heat/govern.mts -- <cmd>`); one compare per build folder at a time, so copy `build/` to run two.

1. `bash tools/regen.sh --rom <rom>`, build, `ctest --test-dir build --output-on-failure`. Regenerate even if `src/gen/` exists: one
   older than the framework proves nothing.
2. Replay 01 against MesenCE itself, every key (docs/testing.md "Reproduce").
3. The complete run, every key and memory, against MesenCE's kept hashes; it must say `in sync through counter $0100 = 311006`:
   ```sh
   node tools/compare/compare.mts "recomp:build/SecretOfEvermoreSNESRecomp=<rom>" --rom <rom> --verbose --fade \
     --replay tools/compare/replays/04-complete-run.mmo --regions wram,vram,cgram,oam,sram,picture,aram,dsp,sound \
     --reference tests/recorded/local/final/04-complete-run.crc
   ```
   `--fade` is required: without it the picture parts at key 365, a known rounding (docs/imperfections/fade-rounding.md). Then the
   same for `03-intro-to-thrax-dies-at-magmar` with `03.crc` (no `sram` in its regions; ends at 75966). The `.crc` files exist
   only on the owner's machine (gitignored); without them run against `mesen` and `--record` them again.
   Try `--frames 20000` first.
4. Every mod's parity check (skill `mods`) if a mod or the framework changed since the last release.
5. Push the branch and wait for the Release run: checks, four packs, `Checksums and attestation`, all green.
6. The player's path with this machine's pack ("The player's path" in docs/releasing.md). Take it from the run
   (`gh run download <id>`, needs a login); else build one from the same clean commit with `scripts/package_release.sh`.

Done when each has a result written down, failures included.

## 4. Publish

First the persona `release-manager` inspects the release branch as an independent reader; a finding that blocks goes back to step 3.

Only with the owner's go. The tested commit itself must become `main`, no merge commit, or its packs are not found:

```sh
git push origin release/X.Y.Z:main        # a fast-forward; the Publish run tags vX.Y.Z and releases the branch's packs
```

Look at the release page: four zips, `SHA256SUMS`, the right text; one downloaded zip matches its checksum. A failed Publish
run has published nothing: fix and re-run it. A bad release is never replaced, it gets the next patch version.

## 5. Back to develop

```sh
git switch develop && git merge release/X.Y.Z          # fast-forward, or a merge if develop moved on
git push origin develop && git push origin --delete release/X.Y.Z && git branch -d release/X.Y.Z
```

Raise `VERSION` to the next patch, add its `CHANGELOG.md` section, update docs/progress.md, commit, push.

**Hotfix:** the same from `main` instead of `develop`: `git switch -c release/X.Y.Z+1 origin/main`, without step 2.
