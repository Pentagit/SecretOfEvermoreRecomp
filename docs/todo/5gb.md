# Todo: get rid of the 5 GB

**Done 2026-12-23, both stages:** a player downloads 4 MB, chooses the ROM and plays; the interpreter and our C run the game, nothing is
built. How it works, its numbers and its tests: [small-pack.md](../small-pack.md). Today's build-it-yourself pack stays as `selfbuild`.

## Still open

- [ ] A person plays the small pack on Windows, Linux and Intel macOS. CI builds and checks it there, but has no ROM.
- [ ] Speed on a slow machine, plain and with widescreen, whole room alive and 3D maps. Only an M4 was measured. If it is too slow: the
      routines the interpreter spends most on (`tools/compare/probes/run-stats.mts`) are the next to bind.
- [ ] The complete run (replay 04) on the small build before the release (skill `release`, step 3, with the small program). Replay 03 is in
      sync to its end, 75,966 NMIs, RAM, picture, ARAM, DSP and sound (2026-12-23).
- [ ] The small pack is in no release yet; it goes out with 0.1.1.

## Decided against

- **Shipping the compiled game**, as [Lufia2SNESRecomp](https://github.com/Cellenseres/Lufia2SNESRecomp) does: its CI fetches the ROM from a private
  repository and publishes the finished program, which holds the game's code as machine code. Our rules exclude that.
- **A smaller native build:** 233 of the 317 generated bank files are HiROM mirrors that never ran on 01 and 02
  ([bugs-and-todos.md](../bugs-and-todos.md) §3.7). Leaving them out needs a change in snesrecomp, and players would still build.
