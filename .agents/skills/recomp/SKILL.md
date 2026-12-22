---
name: recomp
description: Build and run the Secret of Evermore recompilation. Use to regenerate the C from the ROM, build, run ctest, import seeds or bound C from everscript-vscode, build a variant, or run the game headless.
---

# Skill: build and run the recomp

## Build

```sh
bash tools/regen.sh --rom <rom>                 # ROM -> src/gen/, 2-3 min (16 s when the analysis is cached)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSOE_TEST_ROM=<rom>
cmake --build build -j
ctest --test-dir build --output-on-failure      # about 3 min, most of it replay 02
```

What to repeat after a change:

| Changed | Repeat |
|---|---|
| `src/`, `src/bound-c/` | build |
| anything in `recomp/`, the framework pin | regen, build |
| `recomp/bindings.txt` | skill `c-bindings`: its import runs twice |
| `<everscript>` seeds, names, C | the import below, regen, build |

Generation switches live only in `recomp/generate.toml`, because the player's launcher reads that file and not `regen.sh`. To try
other switches, build a variant beside the normal one (docs/testing.md "Variants"). Setup errors: docs/setup.md §5.

## Import from everscript-vscode

```sh
(cd <everscript> && npm run recomp)             # exports to its out/recomp/, writes nothing here
node tools/import.mts --from <everscript>
```

A routine the compiler gets wrong is excluded with a line in `recomp/seed-exclusions.txt`, which the export reads (docs/setup.md §4).

## Run headless

`build/` holds the player's `saves/`, `config.ini`, `keybinds.ini` and mod selection
(`build/mods/preloaded/state.toml`), and they may be playing. Copy it to a scratch folder and run the copy:

```sh
SNESRECOMP_DUMP_DIR=<dir> ./SecretOfEvermoreSNESRecomp --no-launcher --script s.txt <rom>
```

- Script commands: docs/debugging.md §5.1. Reaching a room, a fight or a save: docs/headless-exploration.md.
- For a walking test, turn on God mode's no-clip and invincibility in the copy's mod selection.
- No display or audio device: `SDL_VIDEO_DRIVER=dummy SDL_AUDIO_DRIVER=disk SDL_AUDIO_DISK_OUTPUT_FILE=/dev/null`.
- macOS has no `timeout`: `perl -e 'alarm 900; exec @ARGV' <command>`.

Done when the test that rule 5 of `AGENTS.md` asks for passes; which one, and at what cost: skill `replay-testing`.
