# Todo: GitHub build pipeline (build main on every commit, zip, release)

**Ask (owner, 2026-12-18):** Actions that build `main` on every commit, zip the Windows, Linux and macOS builds and release
them. Is it possible, what must be considered, does it pre-install the mods, how do other projects do it.

Legend: `[ ]` open, `[~]` started, `[x]` done.

## 1. State today

`.github/workflows/release.yml` already exists and does most of this, **by design only on `workflow_dispatch`**
(its header: "HUMAN-TRIGGERED ONLY ... there must never be one [push trigger]"). One run:

1. `preflight`: picks the version (latest `v*` tag bumped, or `VERSION`, or the `version` input), refuses an existing tag.
2. `build` (matrix `ubuntu-24.04`, `windows-2022`, `macos-15` arm64, `macos-15-intel`): fetches the retcomm-toolchains
   `cmake-clang-v1` pack, configures with `-DSNESRECOMP_SETUP_HOST=ON`, builds, runs `scripts/package_release.sh`,
   uploads a zip as workflow artifact (7 days).
3. `release`: collects exactly 4 zips + `SHA256SUMS`, tags the commit, publishes with `softprops/action-gh-release`.

So "possible?" is yes, and the machinery is there. What differs from the ask is the trigger and, more important, **what a zip is**.

## 2. What CI can and cannot build (the big consideration)

- CI cannot build the game. `src/gen/*.c` and `recomp/funcs.h` are recompiler output derived from ROM bytes. They are
  never committed, so a runner has nothing to compile. The workflow asserts this ("Assert no generated C in the tree").
- CI therefore builds the **setup host** (same exe, no recompiled code) and packs it with the recompiler and the source.
  The player's launcher takes their own ROM, generates, rebuilds with the embedded/downloaded toolchain, and relaunches.
- A "build" zip per commit is thus a *setup pack*, not a playable game. Do not promise users more.
- Legal: the zip must never hold a ROM, `src/gen`, `imported/`, saves/states/replays. `package_release.sh` checks most of
  this; the dry-run unpack check is still open in [../release-checklist.md](../release-checklist.md).

## 3. Does it pre-install the mods ("snesmods")?

Yes, the catalog, not a choice. `package_release.sh` passes `--runtime-dir mods` to `snesrecomp/tools/ci/stage_setup_host.sh`,
so `mods/` (including `mods/preloaded/packages/soe.*`: widescreen, hud, convenience, practice.cheats, debug.*) is staged beside
the executable in every zip. The mods need no extra build, they are data + patches applied at the player's rebuild/run time.
Things to check:

- [ ] Open the dry-run zip: `mods/preloaded/packages/*/manifest.toml` present on all four platforms.
- [ ] Which mods are on by default for a fresh player (a release should default to vanilla + safe enhancements; `debug.*`
  and `practice.cheats` off). Ship the choice in the manifests, not in the workflow.
- [ ] `mods/mesen/` (Lua for the MesenCE oracle) is dev-only; decide whether it belongs in a player zip.
- [ ] Mods that touch ROM data must keep the no-ROM-bytes rule (patches as rules/hooks, not byte dumps).

## 4. Per-commit builds: options

The existing release is deliberately manual (studio bulk tool drives releases across ports, per-push runs would compete for
minutes and blur "did CI pass"). Keep that and **add a second, separate workflow**, don't change `release.yml`.

| Option | Trigger | Output | Fits |
|---|---|---|---|
| A. CI only | `push`/`pull_request` on `main` | build the 4 setup hosts, upload artifacts (7-14 days), no release | safe default, shows breakage per commit |
| B. Rolling pre-release | `push` on `main` | A + replace one `nightly` pre-release (delete/recreate tag `nightly`, `prerelease: true`, `make_latest: false`) | what "release every commit" usually means, no tag spam |
| C. Release per commit | `push` on `main` | a new `vX.Y.Z` tag + Release per commit | not recommended: hundreds of releases, version noise, collides with `release.yml`'s bump logic |

Recommended: **A now, B once A is green**, `release.yml` stays the only source of real `vX.Y.Z` releases.

- [ ] Add `.github/workflows/ci.yml` reusing the build job. Best: move the matrix build into a reusable workflow
  (`on: workflow_call`, inputs `version`, `embed_toolchain`) and call it from `release.yml` and `ci.yml`, so there is one build definition.
- [ ] `concurrency: group: ci-${{ github.ref }}, cancel-in-progress: true` (only the newest commit builds).
- [ ] `paths-ignore: ['docs/**', '**.md']` so doc-only commits (frequent here) cost no minutes.
- [ ] Nightly version string: `${VERSION}-nightly.${GITHUB_RUN_NUMBER}+${SHORT_SHA}` (valid for the preflight regex, stays out of `v*` tag sorting).
- [ ] Option B needs `permissions: contents: write` on the publish job only; pre-release flag set, so `latest` still points at the human release.

## 5. Things to consider

- **Cost/time.** Public repo: Actions minutes are free, macOS and Windows are slower (cache toolchain pack and the SDL3 source as `release.yml` does).
  If the repo is private, macOS minutes bill at 10x, Windows at 2x.
- **Zip size.** With `embed_toolchain` the packs are Linux ~800 MB, Windows ~200 MB, macOS ~90 MB. Release assets max 2 GB each,
  but per-commit that is heavy. CI/nightly: `embed_toolchain=false` (lean zips, launcher downloads the pack), real releases: embedded.
- **Submodules.** `snesrecomp` and `recomp-ui` are submodules checked out `recursive`; the `framework_pins.txt` check
  (`verify_pins`) should be on in CI so a drifted submodule fails visibly. `framework/snesrecomp.patch` must apply cleanly.
- **Submodule auth.** Today all are public (RetroPortingToolKit, mstan). If `recomp-net`/`retcomm-rbengine` (named in the pins) are private,
  `actions/checkout` needs a PAT/deploy key and their code must not land in a public zip (open item in the release checklist).
- **Toolchain fetch** depends on retcomm-toolchains releases (`latest` unless pinned): pin `toolchain_tag` for reproducibility; a floating tag can break old commits.
- **Tests in CI?** Replays need the ROM, which CI does not have (and must not). CI can run only ROM-free tests (unit/build/lint, `tests/*.inc` that need no ROM). The byte-exact replay gate stays local.
- **macOS.** Unsigned/un-notarized zips: Gatekeeper quarantine blocks the exe (`xattr -dr com.apple.quarantine`), say so in the release notes. Two zips (arm64, x64), deployment target 11.0.
- **Windows.** Unsigned exe triggers SmartScreen; runtime DLL closure comes from `bundle_runtime_libs.sh` (check on clean PATH, as MMX3 did).
- **Linux.** Built on 24.04, so needs glibc >= 2.39; consider a 22.04 runner for wider reach.
- **Third-party notices and licenses** (PolyForm Noncommercial, MIT parts, SDL3 zlib, toolchain licenses when embedded) before any public binary: [../release-checklist.md](../release-checklist.md). Per-commit publishing makes those items blocking, not optional.
- **Commit identity/hygiene.** Tagging from CI uses the github-actions bot; that is fine for tags, but the repo rule (noreply author on every commit) applies to human commits only.
- **Retention.** Artifacts expire (7 days now); a nightly pre-release keeps only the latest so storage stays flat.

## 6. How others do it

- **mstan/MegamanX3SNESRecomp** (checked 2026-12-18 via the GitHub API): has **no** `.github/workflows` directory. Releases
  (`v0.0.4` ... `v0.1.1`, `snes-unify-20261205`) are built **locally by the maintainer** and uploaded by hand, Windows x86_64 only
  (v0.0.5 notes: "Linux/macOS: not rebuilt for this release"). Each release notes the exact title/engine/UI commits, SHA-256
  checksums and "supply your own ROM"; the ROM is never in the zip. The packaging scripts come from the shared
  snesrecomp tooling, which is what our `release.yml` already reuses (`snesrecomp/tools/ci/*`). So he is *not* an example
  of per-commit CI; we are already ahead with a 4-platform workflow.
- snesrev/zelda3 and similar C ports typically build per push in Actions (artifact only), release by tag. That matches
  Option A + manual `release.yml`.

## 7. Plan

- [ ] Decide A vs B (recommended: A, then B as `nightly` pre-release).
- [ ] Refactor build matrix into a reusable workflow; `release.yml` and `ci.yml` call it.
- [ ] `ci.yml` with `paths-ignore`, concurrency cancel, lean zips, `verify_pins: true`.
- [ ] Run `release.yml` once with `publish_release` off; unpack and verify no ROM data, mods present (section 3), notices present.
- [ ] Close the open items in [../release-checklist.md](../release-checklist.md) before any publishing job (nightly included) is enabled.
- [ ] Optional: nightly publish job, release notes with SHA-256 table and the "setup pack, not the game" disclaimer.
- [ ] Update the `release.yml` header comment ("never a push trigger") to say the per-push job lives in `ci.yml`.

## 8. Proving we ship no malware (owner question, 2026-12-18)

A negative cannot be proven; we make verification cheap and tampering detectable.

- [ ] **Build attestations**: `actions/attest-build-provenance` on every release zip (free on public repos; the job needs
  `id-token: write`, `attestations: write`). Users check with `gh attestation verify <zip> --repo <owner>/<repo>`. It ties a zip to
  the commit and workflow run. Attest after signing (signing changes the hash).
- [ ] Release only from Actions, never from a laptop (the MMX3 project uploads local builds by hand: no such proof).
- [ ] `SHA256SUMS` (exists), also signed with cosign or attested.
- [ ] Pin Actions to commit SHAs; list toolchain tag and submodule SHAs in the release notes (pins are already recorded).
- [ ] The embedded `cmake-clang-v1` pack is a binary we do not build: name its source, attest it upstream, or build it in the open.
- [ ] Submit release zips to VirusTotal, link the report in the notes, explain expected false positives (unsigned exe that compiles code locally).
- [ ] README lists every network call (toolchain download, lobby); no obfuscation or packing; `SECURITY.md` with a contact.
- Limit: users still trust GitHub, our account and the toolchain publisher. Open source and reviewability carry the rest.

## 9. Signing the Windows .exe in the Action

Possible; the signing step is easy, the certificate is the hard part.

| Option | Cost | Action | Notes |
|---|---|---|---|
| SignPath Foundation | free for OSS | `signpath/github-action-submit-signing-request` | needs an OSI-approved license; **PolyForm Noncommercial is not OSI**, so likely rejected |
| Azure Trusted Signing (Artifact Signing) | ~$10/month | `azure/trusted-signing-action` + service principal secrets | no HSM to manage; check individual-developer eligibility by country |
| OV/EV cert (DigiCert, Sectigo, SSL.com) | ~$200-600/year | cloud HSM (SSL.com eSigner, DigiCert KeyLocker) + `signtool`/`osslsigncode` | key must be on an HSM since 2023; EV no longer gives instant SmartScreen trust |
| Self-signed | free | any | no trust, still warns; testing only |

- [ ] Choose a route (suggestion: Azure Trusted Signing if eligible, else ship unsigned with attestations + VirusTotal link).
- [ ] Sign in `release.yml` only, on the `windows-2022` leg (`if: runner.os == 'Windows'`), after build and before `package_release.sh`.
- [ ] Never sign per-commit/nightly builds (quota, reputation).
- [ ] Secrets in a GitHub **environment** restricted to `main` and tags, unreachable from forks/PRs.
- [ ] Sign the exe and every shipped DLL; timestamp the signature (`http://timestamp.digicert.com`).
- [ ] Attest and checksum the zip after signing.
- Limit: only the setup host is signed. The game exe the player rebuilds locally is always unsigned.
- Reputation builds over time; early releases may still show SmartScreen.
- [ ] macOS: Apple Developer ID (~$99/year), `codesign` + `notarytool` on both macOS legs. Linux has no equivalent.
