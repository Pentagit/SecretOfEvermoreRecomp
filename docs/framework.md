# The framework

`snesrecomp/` is a submodule on public upstream, at the commit in `framework_pins.txt`: main `7ef57e08` since 2026-12-22.
`framework/snesrecomp.patch` is empty and stays empty (owner's decision): main is taken as it is. What it lacks for this game is
made up in our glue, one ticket each in [snesrecomp-bugs/](snesrecomp-bugs/README.md). `tools/regen.sh` still applies the file when
it is not empty, for an experiment.

To run on another checkout of the framework, set `SNESRECOMP_ROOT` for `regen.sh` and pass `-DSNESRECOMP_ROOT=...` to CMake. It
is used as it is, unpatched.

## Moving to a new framework state

1. Read [snesrecomp-bugs/progress.md](snesrecomp-bugs/progress.md): a bug the new state fixes means its glue goes in the same commit.
2. Set `snesrecomp` in `framework_pins.txt`, and the submodule, to `<upstream commit>`; set `recomp-net` and `retcomm-rbengine` to the
   commits of snesrecomp's `lib/` submodules at that commit (`recomp-ui` is pinned on its own).
3. `git -C snesrecomp checkout -f <upstream commit> && git -C snesrecomp clean -fd`, then `bash tools/regen.sh` and build.
4. Run replay 01 ([testing.md](testing.md)). When it parts, run it with `SOE_HLE_ONLY=none` before suspecting the framework: the
   move to `7ef57e08` parted at NMI 38 because of a bound C routine, and that was taken for a framework bug for two weeks. When a state changes what the replays measure, record the reference again.

What was in the patch and how it went upstream: [pr/README.md](pr/README.md).
