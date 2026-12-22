#!/usr/bin/env bash
# Regenerate src/gen/*.c for Secret of Evermore from a verified ROM.
#
# Generated C is derived from copyrighted ROM data and is never committed;
# every developer regenerates from their own copy. The ROM digests come from
# rom_identity.txt, which the build and the release workflow read too, so
# there is one place to change when a revision changes.
#
# Flags:
#   --rom <path>  ROM to generate from. Defaults to SNESRECOMP_ROM, a known
#                 filename at the repo root, then the path in rom.cfg (which
#                 the setup wizard writes). The ROM does not have to live in
#                 the repo — keeping it on your own drive is the better
#                 habit, and SNESRECOMP_ROM sets it once for a shell.
#   --no-verify   skip the ROM digest check (for a revision this project has
#                 not been pinned to yet — expect the generated C to differ)
#   --out-dir <dir> generate there instead of src/gen, its funcs.h with it: a
#                 variant next to the normal build (docs/testing.md, Variants)
#   --gen-arg <a> pass one more argument to snesrecomp's generate (repeatable),
#                 for example --gen-arg --instruction-blocks
# How the C is generated (CDL seeds as roots, timing, compiled resume) is recomp/generate.toml, not a flag here: the
# launcher's Generate & rebuild on a player's machine reads the same file. SOE_GEN_PLAIN=1 generates without it
# (block-folded charges, no resume: docs/imperfections/compiled-cycle-charges.md); add switches with --gen-arg.
# The native analysis is cached in out/analysis-cache/ (tools/analysis-cache.mts):
# it does not depend on the emission switches. SOE_ANALYSIS_CACHE=0 skips it.
#   -h|--help     this message
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
cd "$ROOT"

VERIFY=1
ROM=""
OUT_DIR=src/gen
EXTRA_GEN=()
while [ $# -gt 0 ]; do
  case "$1" in
    --rom) ROM=$2; shift 2 ;;
    --no-verify) VERIFY=0; shift ;;
    --out-dir) OUT_DIR=$2; shift 2 ;;
    --gen-arg) EXTRA_GEN+=("$2"); shift 2 ;;
    -h|--help) sed -n '2,/^set -euo/p' "$0" | sed -n '/^# /p' | sed 's/^# //'; exit 0 ;;
    *) echo "regen.sh: unknown flag: $1 (try --help)" >&2; exit 2 ;;
  esac
done

SNESRECOMP_ROOT="${SNESRECOMP_ROOT:-snesrecomp}"
CLI="$SNESRECOMP_ROOT/snesrecomp_cli.py"
if [ ! -f "$CLI" ]; then
  echo "regen.sh: $CLI missing — run: git submodule update --init --recursive" >&2
  exit 1
fi

bash "$SCRIPT_DIR/apply-framework-patch.sh"

PYTHON=${PYTHON:-}
if [ -z "$PYTHON" ]; then
  # Windows App Execution Aliases can exist on PATH without running Python.
  for _snes_python in python3 python; do
    if "$_snes_python" -c 'import sys; sys.exit(sys.version_info < (3, 11))' >/dev/null 2>&1; then
      PYTHON=$_snes_python
      break
    fi
  done
fi
if [ -z "$PYTHON" ]; then
  echo "regen.sh: no Python 3.11+ on PATH (recomp/generate.toml needs its tomllib)" >&2
  exit 1
fi

# The framework parses rom_identity.txt (the same parser CI uses), so this
# script carries no copy of a digest to forget on a revision bump.
IDENTITY="$SNESRECOMP_ROOT/tools/rom_identity.py"
EXPECTED_CRC32="${SNESRECOMP_EXPECTED_CRC32:-$("$PYTHON" "$IDENTITY" "$ROOT/rom_identity.txt" --get expected_crc32)}"
EXPECTED_SHA256="${SNESRECOMP_EXPECTED_SHA256:-$("$PYTHON" "$IDENTITY" "$ROOT/rom_identity.txt" --get expected_sha256)}"

# The framework owns the search: --rom, then SNESRECOMP_ROM, then a known
# name at the root, then rom.cfg (the path the setup wizard recorded).
RESOLVE=(resolve-rom --project-root "$ROOT"
         --name "rom.sfc" --name "secretofevermore.sfc" --name "secretofevermore.smc")
if [ -n "$ROM" ]; then RESOLVE+=(--rom "$ROM"); fi
if ! ROM=$("$PYTHON" "$CLI" "${RESOLVE[@]}"); then
  echo "regen.sh: pass --rom /path/to/rom.sfc, set SNESRECOMP_ROM, put it" >&2
  echo "          at the repo root, or record its path in rom.cfg. You must" >&2
  echo "          legally own a copy of Secret of Evermore." >&2
  exit 1
fi
ROM=${ROM%$'\r'}  # Windows Python ends lines with CRLF

VERIFY_ARGS=()
if [ "$VERIFY" -eq 1 ]; then
  VERIFY_ARGS=(--expected-crc32 "$EXPECTED_CRC32" --expected-sha256 "$EXPECTED_SHA256")
  echo "== Verifying $ROM =="
  "$PYTHON" "$CLI" verify-rom --rom "$ROM" "${VERIFY_ARGS[@]}"
else
  echo "== Skipping ROM verification (--no-verify) =="
fi

CFG_DIR=recomp
if [ "${SOE_GEN_PLAIN:-0}" = 1 ]; then
  # The framework applies generate.toml to every generate from its folder: a copy of the seeds without it.
  CFG_DIR=out/plain-cfg
  rm -rf "$CFG_DIR" && mkdir -p "$CFG_DIR"
  cp recomp/bank*.cfg recomp/symbols.toml "$CFG_DIR/"
  EXTRA_GEN=(--cfg-roots "${EXTRA_GEN[@]+"${EXTRA_GEN[@]}"}")
fi

FUNCS_H=recomp/funcs.h
if [ "$OUT_DIR" != src/gen ]; then FUNCS_H="$OUT_DIR/funcs.h"; fi
GEN_ARGS=(--rom "$ROM" --cfg-dir "$CFG_DIR" --out-dir "$OUT_DIR"
          --funcs-h "$FUNCS_H" --project-root "$ROOT")
if [ "$VERIFY" -eq 1 ]; then GEN_ARGS+=("${VERIFY_ARGS[@]}"); fi
if [ ${#EXTRA_GEN[@]} -gt 0 ]; then GEN_ARGS+=("${EXTRA_GEN[@]}"); fi

if [ "${SOE_ANALYSIS_CACHE:-1}" != 0 ] && [ -z "${SNESRECOMP_NATIVE_ANALYZER:-}" ] && command -v node >/dev/null 2>&1; then
  # The framework builds or checks its analyzer first (a stale one is rebuilt, which prints progress first: the
  # path is the last line), then the cache runs it.
  SOE_ANALYZER_REAL="$(cd "$SNESRECOMP_ROOT" && "$PYTHON" -c 'from tools.v2_analyze import ensure_native_analyzer as e; print(e())' | tail -n 1)"
  export SOE_ANALYZER_REAL SNESRECOMP_NATIVE_ANALYZER="$SCRIPT_DIR/analysis-cache.mts"
fi

# snesrecomp reuses published output without looking at the switches above: always generate from nothing.
rm -rf "$OUT_DIR"
echo "== Generating $OUT_DIR =="
"$PYTHON" "$CLI" generate "${GEN_ARGS[@]}"

# Comments from everscript-vscode's ROM and WRAM maps: before each compiled instruction its assembly with
# names, before each function its routine (docs/game-rtl.md, "Names in the generated C"). Only comment lines
# are added. The table comes in with tools/import.mts; without it the C stays as generated.
ANNOTATIONS="$ROOT/imported/annotations.tsv"
if [ -f "$ANNOTATIONS" ] && command -v node >/dev/null 2>&1; then
  echo "== Annotating $OUT_DIR from $ANNOTATIONS =="
  node "$SCRIPT_DIR/annotate.mts" "$OUT_DIR" "$ANNOTATIONS"
else
  echo "== No annotations (node tools/import.mts brings the names for the C) =="
fi

echo
echo "Done. Build with:"
echo "  cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j"
