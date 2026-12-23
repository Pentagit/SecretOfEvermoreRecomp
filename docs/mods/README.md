# Mods

Every mod of this recomp, what it does, and whether MesenCE has a matching Lua script that does the same. One page per
mod (this folder); the skill `mods` (`.agents/skills/mods/SKILL.md`) is how to make or change one.

| Mod | Recomp package (`mods/preloaded/packages/`) | Changes the game | MesenCE counterpart (`mods/mesen/`) | Same? | Page |
|---|---|---|---|---|---|
| Practice hotkeys | `soe.practice.cheats` 1.0.0, plugin `soe.cheats` | yes | `soe.practice.cheats.lua` | **same** (2026-11-10, replay 02 + every hotkey) | [cheats.md](cheats.md) |
| God mode | `soe.practice.god_mode` 1.0.0, plugin `soe.god_mode` | yes | `soe.practice.god_mode.lua` | **same** (2026-12-22, replay 02 + strikes and a ring menu) | [god-mode.md](god-mode.md) |
| Room tour | `soe.practice.room_tour` 1.0.0, plugin `soe.room_tour` | yes, from the first press on | none yet | — | [room-tour.md](room-tour.md) |
| Debug overlay | `soe.debug.overlay` 1.0.0, plugin `soe.debug.overlay` | no | none: presentation only, no guest state to compare | — | [debug-overlay.md](debug-overlay.md) |
| Combat RNG | `soe.debug.combat_rng` 1.0.0, plugin `soe.combat_rng` | no | none: presentation only, no guest state to compare | — | [combat-rng.md](combat-rng.md) |
| Adaptive HUD | `soe.enhancement.hud` 1.0.0, plugin `soe.hud` | no | none: presentation only, no guest state to compare; MesenCE cannot take a layer out of its picture | — | [hud.md](hud.md) |
| 3D maps | `soe.enhancement.maps3d` 1.0.0, plugins `soe.maps3d`, `soe.maps3d.debug` | no | none: presentation only, no guest state to compare | — | [maps3d.md](maps3d.md) |
| Convenience | `soe.enhancement.convenience` 1.0.0, plugins `soe.convenience.loads`, `soe.convenience.run`, `soe.convenience.text` | loads no, run and text yes | none: loads is host pacing only; run and text not written yet | — | [convenience.md](convenience.md) |
| Widescreen | `soe.enhancement.widescreen` 1.0.0, plugins `soe.widescreen`, `soe.widescreen.alive` | vanilla modes no, experimental yes | none: MesenCE cannot draw past 256 px | — | [widescreen.md](widescreen.md) |
| Fixes (planned) | `soe.enhancement.fixes`, not built | display items no, game items yes | per item | — | [fixes.md](fixes.md) |

**Same?** means checked, not believed: the MesenCE script and the recomp plugin, given the same input, leave WRAM, VRAM,
CGRAM and OAM identical at every NMI (`tools/compare --mesen-lua`, below). *Same by design* is not a result.

A ROM hack becomes a mod by being reimplemented against the stock ROM, never by recompiling the patched ROM:
[rom-hacks.md](rom-hacks.md). An Everscript hack is mostly data the game's interpreter runs, so the compiler can write
the mod: [evs-to-snesmod.md](evs-to-snesmod.md) (plan, with the practice ROM as the example).

Ideas nobody has started, and what other recomps do about online co-op: [ideas.md](ideas.md).

## Where a mod's parts live

| Part | Where |
|---|---|
| Manifest (features, options, plugin IDs) | `mods/preloaded/packages/<id>/<version>/manifest.toml`; staged beside the game by the build |
| Native code (trusted plugin) | `src/soe_<name>.c` + `.h`, in `CMakeLists.txt`, registered with `SNES_MOD_CONSTRUCTOR` |
| Hook into the game | an `hle` entry of `src/soe_bindings.c` (`recomp/seed-exclusions.txt`), or the host's frame callbacks (`src/main.c`) |
| MesenCE counterpart | `mods/mesen/<id>.lua`: options as locals at the top, everything in one `do ... end` block |
| `.snesmod` archive | `node tools/mods/pack.mts [id]` → `out/mods/<id>-<version>.snesmod` (not committed) |
| Parity input | `tools/mods/<mod>-*.txt`: input appended to a power-on replay by `tools/mods/replay.mts` |
| This page | `docs/mods/<mod>.md`, a row in the table above |

## The parity check

```sh
node tools/mods/replay.mts tools/compare/replays/02-new-game-to-flowers.mmo tools/mods/<input>.txt out/mods/<mod>.evsmv
<KNOB>=1 node tools/compare/compare.mts mesen recomp <rom> --replay out/mods/<mod>.evsmv \
    --regions wram,vram,cgram,oam --mesen-lua mods/mesen/<id>.lua --record out/mods/<mod>.crc     # same?
<KNOB>=0 node tools/compare/compare.mts recomp <rom> --replay out/mods/<mod>.evsmv \
    --regions wram,vram,cgram,oam --reference out/mods/<mod>.crc                                    # did it act?
```

The first run must report no difference to its end. The second, the plugin off against the recorded MesenCE run, must
part at the first frame the mod acts: otherwise the input never reached it and the first result proves nothing.
`<KNOB>` is the mod's environment switch (`SOE_CHEATS`): `1` turns it on with its options' defaults without the
launcher, `0` off; the run must not depend on the launcher's shared `state.toml`:
with `--mesen-lua` the recomp keeps the mods beside its executable, so give it an isolated copy
(`recomp:<copy>/game=<rom>`) whose own `state.toml` has only this mod (widescreen *alive* in the player's selection
parted the runs at NMI 420, 2026-12-22). Replay 02 takes about 7 minutes (MesenCE 1.5, the recomp the rest), the control one.
The NMI counter runs behind the movie's frames (no NMI during loads): input appended after replay 02's 23,756 frames acts
near key 23,000, inside the keys the stored 02 run also covers.

## Page template

```markdown
# <Mod name>
One paragraph: what the player gets. Package, feature(s), off by default, changes the game or not.
## Features and options        what each feature and option does (the manifest says it shorter)
## How it works                hook (address, why there), input, gates, what it writes, kill switch
## MesenCE counterpart         file, how to load it, what differs from the recomp plugin and why (or why there is none)
## Checks                      dated rows: what was run, on which emulator or build, the result
```
