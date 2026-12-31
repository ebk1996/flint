#!/usr/bin/env bash
set -euo pipefail
readonly repo="https://github.com/quickjs-ng/quickjs.git"
readonly tag="v0.19.0"
readonly expected="1be9d97be830a174ac53ff64fa3d819d264c62df"
readonly target="third_party/quickjs"

if [[ -d "$target/.git" ]]; then
  actual="$(git -C "$target" rev-parse HEAD)"
  if [[ "$actual" == "$expected" ]]; then exit 0; fi
  echo "QuickJS checkout exists at $actual; expected $expected." >&2
  exit 1
fi

mkdir -p third_party
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
git clone --depth 1 --branch "$tag" "$repo" "$tmp/quickjs"
actual="$(git -C "$tmp/quickjs" rev-parse HEAD)"
if [[ "$actual" != "$expected" ]]; then
  echo "QuickJS tag resolved to $actual; expected $expected. Refusing unpinned source." >&2
  exit 1
fi
mv "$tmp/quickjs" "$target"
