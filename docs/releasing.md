# Releasing

| Branch | What a pushed commit does | Workflow |
|---|---|---|
| `develop` | nothing; the work happens here, pushed after every commit | — |
| `main` | checks without a ROM and the four setup packs (Linux x64, Windows x64, macOS arm64, macOS x64), 14 days as artifacts of the run, version `X.Y.Z-dev.<run>.g<commit>` | `main.yml` |
| `release` | the same packs as version `X.Y.Z`, then tag `vX.Y.Z` on the commit and the GitHub release with `SHA256SUMS`, build attestation and the changelog's text | `release.yml` |

Both only move forward along `develop` (`--ff-only`); nothing is committed on them directly.

## Version

`VERSION` is the only place the number is set and names the next release. `tools/ci/version.sh` refuses a commit on `release`
whose version is tagged on another commit, is below the latest tag, or has no section in `CHANGELOG.md`. Patch for fixes,
minor for features and mods, 1.0.0 when a person has played the whole game on a release.

## Steps

```sh
ctest --test-dir build --output-on-failure      # with your ROM: CI has none, so the replays only run here
git push origin develop
git push origin develop:main                    # wait for the Main run: all four packs green
git push origin develop:release                 # publishes VERSION; cannot be taken back quietly
```

Afterwards raise `VERSION` on `develop` and add its (empty) `CHANGELOG.md` section with the first change worth naming.

## What a pack is

CI cannot build the game: its C is generated from the ROM. A pack holds the setup program, the launcher's assets, the mods, the
ROM analyzer and the source tree. The launcher downloads the build tools, generates with `recomp/generate.toml` (the same
switches as `tools/regen.sh`) and builds. The build tools are not in the pack: it stays small, and we need not redistribute
Clang, CMake and Python with their licenses.

`tools/ci/check_pack.py` opens each finished pack: licenses, mods, analyzer and program present and executable; no ROM, generated
C, save state or file of one machine; every mod off by default.

## The player's path, by hand

CI has no ROM, so after a change to `recomp/`, `tools/regen.sh` or the framework, build once as a player does: unpack a pack into
an empty folder, start it, *Generate & rebuild*, then run the ROM tests on that program:

```sh
bash tests/replay_recorded.sh <pack>/build/SecretOfEvermoreSNESRecomp <rom> 01-no-inputs-1-loop   # and 02-new-game-to-flowers
bash tests/reset_equals_boot.sh <pack>/build/SecretOfEvermoreSNESRecomp <rom>                    # and save_state_resume.sh
```

A checkout's own `build/` proves less: its `src/gen/` can be older than the framework it stands next to.

## Rules

- No ROM byte, generated C, logo, box art, screenshot or music in the repository, a pack or the release text.
- Every component and its license is in [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md); `tests/release.test.mts` finds a
  license file or crate that is not. A new library linked into the program needs its row in the same commit.
- everscript-vscode's room, enemy, item and flag names that came from third-party tools (its `docs/cleanup.md` D3, D4) are not imported.
- Every commit has the noreply address; no local path in a tracked file.

## Not done

- **Signing.** Windows (Azure Trusted Signing, about 10 $ a month; SignPath's free offer needs an OSI license, PolyForm is
  none) and macOS (Apple Developer ID, about 99 $ a year, then `codesign` and `notarytool`). Until then the README explains the
  warnings. Signing would cover the setup program only: the game is built, unsigned, on the player's machine.
- **A played-through pack on Windows, Linux and Intel macOS.** CI builds and checks them; no one has generated and played there.
