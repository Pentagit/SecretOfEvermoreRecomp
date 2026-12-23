#!/usr/bin/env python3
"""Check a finished pack: what must be in it is, and nothing that comes from a ROM or one machine.

Usage: python3 tools/ci/check_pack.py dist/secretofevermore-<version>-<platform>.zip             the game
       python3 tools/ci/check_pack.py dist/secretofevermore-selfbuild-<version>-<platform>.zip   the setup program
"""
import re
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EXE = "SecretOfEvermoreSNESRecomp"
REQUIRED = ["LICENSE", "THIRD_PARTY_NOTICES.md", "README.md", "README.txt", "VERSION", "SOURCE_REVISIONS",
            "CMakeLists.txt", "rom_identity.txt", "recomp/generate.toml", "snesrecomp/snesrecomp_cli.py",
            "snesrecomp/LICENSE", "snesrecomp/THIRD_PARTY_ATTRIBUTION.md", "recomp-ui/LICENSE"]
REQUIRED_GAME = ["LICENSE", "THIRD_PARTY_NOTICES.md", "README.md", "README.txt", "VERSION", "SOURCE_REVISIONS",
                 "snesrecomp/LICENSE", "snesrecomp/THIRD_PARTY_ATTRIBUTION.md", "recomp-ui/LICENSE"]
# The game's pack is for playing: a source file or a build tool in it is a mistake.
FORBIDDEN_GAME = [r"\.(c|h|cpp|py|mts|cfg|rs|cmake)$", r"^toolchain/"]
# Code generated from the ROM names its routines in the program (<routine>_M0X0), and makes it about 180 MB.
GENERATED_NAME = rb"[A-Za-z0-9]_M[01]X[01]\0"
GAME_SIZE_LIMIT = 40_000_000
FORBIDDEN = [r"\.(sfc|smc|srm|fig|mss|spc|sav)$", r"^src/gen(-[^/]*)?/", r"^recomp/funcs\.h$", r"^imported/", r"^out/",
             r"^build[^/]*/", r"^saves/", r"^\.cache/", r"/replays/local/", r"^tests/recorded/local/",
             r"(^|/)(rom\.cfg|config\.ini|state\.toml|last_run_report\.json|\.DS_Store)$", r"(^|/)crash_report_"]


def main() -> int:
    path = Path(sys.argv[1])
    errors = []
    game = "-selfbuild-" not in path.name
    with zipfile.ZipFile(path) as pack:
        roots = {name.split("/", 1)[0] for name in pack.namelist()}
        if roots != {path.stem}:
            errors.append(f"top level is {sorted(roots)}, want only {path.stem}")
        files = {name.split("/", 1)[1]: name for name in pack.namelist() if "/" in name and not name.endswith("/")}
        windows = "-windows-" in path.name
        manifests = [p.relative_to(ROOT).as_posix() for p in (ROOT / "mods/preloaded/packages").glob("*/*/manifest.toml")]
        texts = [p.relative_to(ROOT).as_posix() for p in (ROOT / "licenses").iterdir()]
        analyzer = "snesrecomp/recompiler-rs/target/release/snesrecomp-analyze" + (".exe" if windows else "")
        exe = EXE + (".exe" if windows else "")
        programs = [exe] if game else [exe, analyzer]
        for need in [*(REQUIRED_GAME if game else REQUIRED), *manifests, *texts, *programs]:
            if need not in files:
                errors.append(f"missing: {need}")
        if not windows:
            for name in programs:
                if name in files and not pack.getinfo(files[name]).external_attr >> 16 & 0o111:
                    errors.append(f"not executable: {name}")
        for name in files:
            if any(re.search(pattern, name, re.I) for pattern in FORBIDDEN + (FORBIDDEN_GAME if game else [])):
                errors.append(f"must not ship: {name}")
        if exe in files:
            program = pack.read(files[exe])
            if re.search(GENERATED_NAME, program):
                errors.append(f"{exe} holds code generated from a ROM")
            if game and len(program) > GAME_SIZE_LIMIT:
                errors.append(f"{exe} has {len(program)} bytes, more than a program without generated code can need")
        # The mod catalog the launcher reads beside the executable (every mod is off until the player turns it on).
        staged = [name for name in files if name.startswith("mods/") and name.endswith("/manifest.toml")]
        for name in staged:
            if re.search(rb"^default_enabled\s*=\s*true", pack.read(files[name]), re.M):
                errors.append(f"a mod is on by default: {name}")
    for error in errors:
        print(f"::error::{path.name}: {error}")
    if not errors:
        print(f"{path.name}: {len(files)} files, complete and clean")
    return 1 if errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
