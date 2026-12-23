# Releasing

Gitflow. The steps, with every test: skill [`release`](../.agents/skills/release/SKILL.md).

| Branch | What it is | What a push does | Workflow |
|---|---|---|---|
| `develop` | where the work happens, pushed after every commit | checks without a ROM and the packs, two kinds for each of Linux x64, Windows x64, macOS arm64 and macOS x64, as `X.Y.Z-dev.<run>.g<commit>`, 14 days as artifacts of the run; a newer push replaces a running one | `develop.yml` |
| `release/X.Y.Z` | one version being tested: `develop`, the newest snesrecomp main, fixes | the same packs under their final version `X.Y.Z`, `SHA256SUMS`, build attestation, kept 90 days. These are tested; nothing is published | `release.yml` |
| `main` | released versions only | tags the commit `vX.Y.Z` and publishes the packs the release branch built from that same commit; builds nothing | `publish.yml` |

`main` only fast-forwards to a tested release commit. `publish.yml` finds the packs by that commit, checks them against
`SHA256SUMS`, and publishes nothing if there are none. So what players download is, byte for byte, what was built for the test.

## Version

`VERSION` is the only place the number is set and names the next release. `tools/ci/version.sh` refuses a release whose branch
name, `VERSION` and `CHANGELOG.md` section do not agree, whose version is tagged on another commit, or is below the latest
tag. Patch for fixes, minor for features and mods, 1.0.0 when a person has played the whole game on a release.

## What a pack is

There are two for each system:

- **`secretofevermore-<version>-<system>.zip`, the game.** Program, launcher assets, mods, licenses; about 4 MB, plays at once. CI can
  build it whole because it holds nothing generated from the ROM ([small-pack.md](small-pack.md)). Made by `scripts/package_game.sh`.
- **`secretofevermore-selfbuild-<version>-<system>.zip`, the native build,** made by the player. The rest of this section is about it. Made by
  `scripts/package_release.sh`.

CI cannot build the native game: its C is generated from the ROM. The selfbuild pack holds the setup program, the launcher's assets, the mods, the
ROM analyzer and the source tree. The launcher downloads the build tools, generates with `recomp/generate.toml` (the same
switches as `tools/regen.sh`) and builds. The build tools are not in the pack: it stays small, and we need not redistribute
Clang, CMake and Python with their licenses.

`tools/ci/check_pack.py` opens each finished pack: licenses, mods, analyzer and program present and executable; no ROM, generated
C, save state or file of one machine; every mod off by default.

## The player's path, by hand

CI has no ROM, so test the game's pack by hand: unpack it, start it, choose the ROM, play; then run the tests below on that program.
For the selfbuild pack, after a change to `recomp/`, `tools/regen.sh` or the framework, build once as a player does: unpack a pack into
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

## Exceptions the owner allowed

| Version | What was left out | Why |
|---|---|---|
| 0.1.0 | the move to snesrecomp's newest main (#478 had landed there two hours before; #480, the bulk of the 71 commits counted afterwards, came after the release), a fresh round of every test on the release commit | so much had just been tested (2026-12-22) |

## Not done

- **Signing.** Windows (Azure Trusted Signing, about 10 $ a month; SignPath's free offer needs an OSI license, PolyForm is
  none) and macOS (Apple Developer ID, about 99 $ a year, then `codesign` and `notarytool`). Until then the README explains the
  warnings. Signing would cover the setup program only: the game is built, unsigned, on the player's machine.
- **More proof that a pack is clean** (attestation, checksums and "built from" are there): actions pinned to commit hashes, a
  VirusTotal report linked in the release text, a `SECURITY.md` with a contact, every network call listed in the README. The build tools
  the launcher downloads are binaries we do not build; their source is named in the notices.
- **Signing, when it comes:** in `release.yml` before the pack is made (checksums and attestation follow it), secrets in a GitHub
  environment that only release branches reach, a timestamp on each signature, never on develop builds.
- **A played-through pack on Windows, Linux and Intel macOS.** CI builds and checks them; no one has generated and played there.
- **Ask snesrecomp's author** whether they want anything beyond the license (a credit line, a notice in the release text). The license does
  not require it; it is polite in a small community.
