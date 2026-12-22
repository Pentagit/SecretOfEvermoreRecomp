#!/usr/bin/env bash
# The version of a CI build. VERSION names the next release; a tag vX.Y.Z says it is out.
#   version.sh dev <run number>   a build of develop: X.Y.Z-dev.<run>.g<commit>, X.Y.Z being the next release (VERSION, or
#                                 the patch after it once VERSION is tagged), so it always sorts after the last release
#   version.sh release [branch]   a release: VERSION itself. Fails when VERSION is no plain X.Y.Z, is below the latest tag,
#                                 is tagged on another commit, has no CHANGELOG section, or branch is not release/VERSION
#   version.sh notes              VERSION's section of CHANGELOG.md
# Tests: tests/release.test.mts.
set -euo pipefail

fail() { echo "::error::$*" >&2; exit 1; }
VER="$(tr -d '[:space:]' < VERSION)"
[[ "$VER" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || fail "VERSION is '$VER', want X.Y.Z"
notes() { awk -v v="$VER" '/^## /{on = ($2 == v); next} on' CHANGELOG.md; }
tagged() { git rev-parse -q --verify "refs/tags/v$VER^{commit}" || true; }

case "${1:-}" in
  dev)
    if [[ -n "$(tagged)" ]]; then VER="${VER%.*}.$(( ${VER##*.} + 1 ))"; fi
    echo "$VER-dev.${2:?run number}.g$(git rev-parse --short=7 HEAD)" ;;
  release)
    [[ -z "${2:-}" || "$2" == "release/$VER" ]] || fail "branch $2, but VERSION is $VER: they must name the same version"
    at="$(tagged)"
    if [[ -n "$at" && "$at" != "$(git rev-parse HEAD)" ]]; then
      fail "v$VER is already released from ${at:0:7}: raise VERSION and add its CHANGELOG.md section"
    fi
    latest="$(git tag -l 'v[0-9]*.[0-9]*.[0-9]*' --sort=-v:refname | head -n1)"
    if [[ -z "$at" && -n "$latest" && "$(printf '%s\n' "${latest#v}" "$VER" | sort -V | tail -n1)" != "$VER" ]]; then
      fail "VERSION $VER is below the latest release $latest"
    fi
    [[ -n "$(notes | tr -d '[:space:]')" ]] || fail "CHANGELOG.md has no text under '## $VER'"
    echo "$VER" ;;
  notes) notes ;;
  *) echo "usage: version.sh dev <run number> | release [branch] | notes" >&2; exit 2 ;;
esac
