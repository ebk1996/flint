#!/usr/bin/env bash
set -euxo pipefail
cd "$(dirname "$0")/.."
tmp="$(mktemp)"
escape_link="examples/.flint-scope-escape.tmp"
trap 'rm -f "$tmp" "$escape_link"' EXIT

./flint run examples/hello.js >"$tmp" 2>&1
grep -q "PermissionDenied: env.get requires --allow-env" "$tmp"
grep -q "PermissionDenied: fs.readText requires --allow-read" "$tmp"

./flint --allow-read=./examples run examples/hello.js >"$tmp" 2>&1
grep -q "Read own source length:" "$tmp"
grep -q "PermissionDenied: env.get requires --allow-env" "$tmp"

./flint --allow-env run examples/hello.js >"$tmp" 2>&1
grep -q "ENV HOME:" "$tmp"
grep -q "PermissionDenied: fs.readText requires --allow-read" "$tmp"

ln -s ../README.md "$escape_link"
./flint --allow-read=./examples run tests/read-scope-escape.js >"$tmp" 2>&1
grep -q "outside --allow-read scope" "$tmp"

echo "Flint smoke tests passed."
