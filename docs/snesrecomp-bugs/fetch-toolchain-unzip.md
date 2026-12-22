# fetch_toolchain.sh cannot unpack on a Windows runner without unzip

**Kind:** CI tooling. **Seen:** 2026-12-22, GitHub `windows-2022`, snesrecomp `7ef57e08`.

`tools/ci/fetch_toolchain.sh` unpacks with `unzip`, else `tar -xf`, else Python. The runner's Git Bash has no `unzip`; its `tar` is
GNU tar, which reads no zip: "This does not look like a tar archive", exit 2. The Python branch is never reached, because `tar` exists.

**Our glue:** `.github/workflows/build.yml` puts an `unzip` that calls the runner's 7-Zip on `PATH`.

**Fix upstream:** try `7z` before `tar`, or fall through to the next tool when one fails.
