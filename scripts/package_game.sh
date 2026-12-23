#!/usr/bin/env bash
# Package the game: a zip a player unpacks and starts, with nothing to build (docs/small-pack.md).
#
# It holds the program built with -DSOE_INTERPRETER_ONLY=ON, the launcher's assets, the mods and the licenses. No ROM, no
# code generated from one, no source and no build tools: the interpreter and our own C run the game from the player's
# ROM. The other pack, which builds the native game on the player's machine, is scripts/package_release.sh.
#
# Usage: scripts/package_game.sh <build-dir> [<platform-tag>]      RELEASE_VERSION overrides the VERSION file.
# Writes: dist/secretofevermore-<version>-<platform-tag>.zip
set -euo pipefail
trap 'echo "::error::$(basename "${BASH_SOURCE[0]}") failed at line ${LINENO}: ${BASH_COMMAND}" >&2' ERR

cd "$(dirname "${BASH_SOURCE[0]}")/.."
BUILD_DIR="${1:?usage: scripts/package_game.sh <build-dir> [<platform-tag>]}"
PLATFORM="${2:-$(uname -s | tr '[:upper:]' '[:lower:]')-$(uname -m)}"
EXE_NAME=SecretOfEvermoreSNESRecomp
VERSION="${RELEASE_VERSION:-$(tr -d '[:space:]' < VERSION)}"
NAME="secretofevermore-${VERSION}-${PLATFORM}"
STAGE="dist/${NAME}"

grep -q '^SOE_INTERPRETER_ONLY:BOOL=ON' "${BUILD_DIR}/CMakeCache.txt" || {
  echo "::error::${BUILD_DIR} was not configured with -DSOE_INTERPRETER_ONLY=ON: its program may hold code generated from a ROM" >&2; exit 1; }
# .exe first: under Git Bash a test for the bare name is true for the .exe too
EXE="${BUILD_DIR}/${EXE_NAME}.exe"
[[ -f "${EXE}" ]] || EXE="${BUILD_DIR}/${EXE_NAME}"

rm -rf "${STAGE}" "${STAGE}.zip"
mkdir -p "${STAGE}/mods/preloaded"
cp "${EXE}" "${STAGE}/"
if command -v strip >/dev/null; then strip "${STAGE}/$(basename "${EXE}")"; fi
if [[ "$(uname -s)" == Darwin ]]; then codesign --force --sign - "${STAGE}/${EXE_NAME}"; fi   # strip breaks the linker's ad-hoc signature
cp -R "${BUILD_DIR}/assets" "${STAGE}/assets"
# only the packages: the folder beside a program that ran also holds that machine's mod selection
cp -R "${BUILD_DIR}/mods/preloaded/packages" "${STAGE}/mods/preloaded/packages"
cp README.md CHANGELOG.md THIRD_PARTY_NOTICES.md "${STAGE}/"
printf '%s\n' "${VERSION}" > "${STAGE}/VERSION"
# every license, at the path THIRD_PARTY_NOTICES.md names it by
git ls-files --recurse-submodules | grep -iE '(^|/)(LICEN[CS]E|COPYING|NOTICE|THIRD_PARTY_ATTRIBUTION)[^/]*$|(^|/)_?licenses/' | while IFS= read -r file; do
  mkdir -p "${STAGE}/$(dirname "${file}")"
  cp "${file}" "${STAGE}/${file}"
done
{
  echo "game=$(git rev-parse HEAD)"
  cat framework_pins.txt
} > "${STAGE}/SOURCE_REVISIONS"
identity() { sed -n "s/^$1 *= *//p" rom_identity.txt | tr -d '\r'; }
{
  echo "Secret of Evermore Recomp ${VERSION} (${PLATFORM})"
  echo
  echo "Start $(basename "${EXE}"), choose your own ROM, play. Nothing is built or downloaded."
  echo
  echo "ROM: Secret of Evermore (USA), 3 MB, not included."
  echo "  CRC32   $(identity expected_crc32)"
  echo "  SHA-256 $(identity expected_sha256)"
  echo
  case "${PLATFORM}" in
    windows-*) echo "Windows: at \"Windows protected your PC\" choose More info, Run anyway." ;;
    macos-*|darwin-*) echo "macOS: the program is not signed. Before the first start, in Terminal:"
             echo "  xattr -dr com.apple.quarantine <this folder>" ;;
    linux-*) echo "Linux: glibc 2.35 or newer (Ubuntu 22.04, SteamOS 3) and OpenGL." ;;
  esac
  echo
  echo "This pack holds no part of the game. Its code is read from your ROM while you play: about two thirds of the"
  echo "instructions run as our own C, the rest in an interpreter. The self-build pack compiles all of it instead."
  echo "Source and help: https://github.com/r-bin/SecretOfEvermoreRecomp"
} > "${STAGE}/README.txt"

bash snesrecomp/tools/ci/bundle_runtime_libs.sh --exe "${STAGE}/$(basename "${EXE}")" --build-dir "${BUILD_DIR}"

if command -v zip >/dev/null; then (cd dist && zip -qr -y "${NAME}.zip" "${NAME}")
else (cd dist && 7z a -tzip -bso0 -bsp0 "${NAME}.zip" "${NAME}"); fi
rm -rf "${STAGE}"
ls -l "dist/${NAME}.zip"
