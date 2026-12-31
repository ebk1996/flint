#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp="$(mktemp)"
trap 'rm -f "$tmp"' EXIT
./flint run examples/hello.js >"$tmp" 2>&1
grep -q "PermissionDenied: env.get requires --allow-env" "$tmp"
grep -q "PermissionDenied: fs.readText requires --allow-read" "$tmp"
./flint --allow-read=./examples run examples/hello.js >"$tmp" 2>&1
grep -q "Read own source length:" "$tmp"
grep -q "PermissionDenied: env.get requires --allow-env" "$tmp"
./flint --allow-env run examples/hello.js >"$tmp" 2>&1
grep -q "ENV HOME:" "$tmp"
grep -q "PermissionDenied: fs.readText requires --allow-read" "$tmp"
echo "Flint smoke tests passed."
