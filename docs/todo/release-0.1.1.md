# Todo: 0.1.1

From the `release-manager` inspection of 0.1.0 (2026-12-22). Tick off in the commit that settles it; delete the page with the release.

**Packs**
- [ ] No pictures of other games: `snesrecomp/docs/assets/` (14 screenshots) and `recomp-ui/assets/consoles/genesis/img/boxart_sonic1.tga` come
  in because upstream's `stage_setup_host.sh` copies every tracked submodule file. Take them out in `scripts/package_release.sh`, refuse them
  in `tools/ci/check_pack.py`, then one player build from such a pack. Look at the other consoles' logos and pads; ask upstream for an exclude option.
- [ ] Nintendo's marks in the launcher itself: `assets/img/pad.tga` (a controller lettered "Super Nintendo") and `brand_mark.tga` (the Super Famicom
  symbol), recomp-ui's defaults; Lufia 2's release ships the same two. Draw our own neutral ones and stage them through `recomp_ui.cmake`'s
  pad and brand options; the launcher's look is then checked by eye. Both also sit in `recomp-ui/assets/`, copied with the source.
- [ ] The pack's `README.txt` says 2 GB of disk, our README 5 GB; it lacks the macOS quarantine command. Measure, then one text.

**Dependencies**
- [ ] snesrecomp `7ef57e08` to main (71 commits: compiled jumps and calls to RAM, PLP widths, PPU writes before a line). It moves the save-state
  keys to F1-F4, F7, F8: README key table and changelog in the same commit. recomp-ui is 67 commits behind.
- [ ] Only upstream can move SDL3 (3.4.10, newest 3.4.22), zlib (1.3.1, security fixes since) and Dear ImGui (1.91.9b): open issues there.

**Credits**
- [ ] README Thanks and a Thanks section in the release text (`publish.yml`): mstan (review and merging), rages4calm (#250, #251: region-paced
  code), pogoflow (#309, notes in #241), TechnicallyComputers (snesrecomp, recomp-ui), the cores inside snesrecomp, MesenCE, the recomps that showed how.
- [ ] Ask Matthew Stanley about the `Required Notice:` line in his name in our `LICENSE`. Name Nintendo in the release text's disclaimer.

**Tests**
- [ ] The complete run on the release commit: for 0.1.0 it ran on `cdfb3b7`, before the last changes to 3D maps and the whole-room mode.

**Docs**
- [ ] README: "on every recorded replay" (i03 does not). `docs/progress.md`: #401-#404 are merged. `docs/roadmap.md` "Where it stands": pin and proof
  are old. `docs/pr/README.md`: #281, #283, #450 are settled. `rom_identity.txt`: its reader is `publish.yml`.
- [ ] `docs/pr/ablation-gates.patch` does not apply any more; `tools/check-obj-tiles.js`: run it or remove it.
