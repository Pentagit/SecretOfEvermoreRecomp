#!/usr/bin/env python3
"""Check a finished setup pack: what must be in it is, and nothing that comes from a ROM or one machine.

Usage: python3 tools/ci/check_pack.py dist/secretofevermore-<version>-<platform>.zip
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
FORBIDDEN = [r"\.(sfc|smc|srm|fig|mss|spc|sav)$", r"^src/gen(-[^/]*)?/", r"^recomp/funcs\.h$", r"^imported/", r"^out/",
             r"^build[^/]*/", r"^saves/", r"^\.cache/", r"/replays/local/", r"^tests/recorded/local/",
             r"(^|/)(rom\.cfg|config\.ini|state\.toml|last_run_report\.json|\.DS_Store)$", r"(^|/)crash_report_"]


def main() -> int:
    path = Path(sys.argv[1])
    errors = []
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
        for need in [*REQUIRED, *manifests, *texts, exe, analyzer]:
            if need not in files:
                errors.append(f"missing: {need}")
        if not windows:
            for name in (exe, analyzer):
                if name in files and not pack.getinfo(files[name]).external_attr >> 16 & 0o111:
                    errors.append(f"not executable: {name}")
        for name in files:
            if any(re.search(pattern, name, re.I) for pattern in FORBIDDEN):
                errors.append(f"must not ship: {name}")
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
