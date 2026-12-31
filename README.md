# Flint Runtime (MVP)

Flint is an early C-based JavaScript runtime built on QuickJS-ng. This repository contains the MVP source snapshot and a reproducible script to fetch the exact upstream QuickJS-ng revision expected by the build.

## Current status

- Source tree: extracted from the original MVP archive and under active review.
- Runtime build: CI compiles against QuickJS-ng v0.19.0 at commit 1be9d97be830a174ac53ff64fa3d819d264c62df.
- Release binaries: none are published yet.
- Security status: experimental. Do not use to execute untrusted scripts or claim full sandbox isolation.

## Capabilities currently implemented

- Run a JavaScript entry script using QuickJS.
- Optional Flint.fs.readText access controlled by --allow-read.
- Optional Flint.env.get access controlled by --allow-env.
- Optional canonical directory scope for Flint.fs.readText via --allow-read=PATH.
- 64 MiB JavaScript runtime memory limit and 512 KiB stack limit.
- File input and Flint.fs.readText are capped at 16 MiB.

The CLI does not currently implement filesystem writes or network APIs. Those permission flags have therefore been removed rather than advertised as working features.

## Important security limitation

Flint's permission flags guard the custom Flint.fs and Flint.env helpers only. The current QuickJS standard-library helper setup is not a complete operating-system sandbox; it does not isolate processes, enforce CPU deadlines, or prevent all possible host API access. Never run untrusted code in this MVP. Use a separate unprivileged OS account, container or VM with no secrets and strict network/filesystem limits for experiments.

The --allow-read=PATH check canonicalizes both the requested file and scope with realpath and enforces a directory boundary. This prevents simple path-prefix and symlink traversal mistakes in the custom file-read helper. It does not replace OS-level isolation.

## Requirements

- Linux or another POSIX-like host with a C compiler and Make.
- Git for fetching the pinned QuickJS-ng source.
- Network access for the first dependency fetch.
- QuickJS-ng v0.19.0 at the pinned commit above.

## Build

```bash
git clone https://github.com/ebk1996/flint.git
cd flint
make
```

The Makefile runs scripts/fetch-quickjs.sh. The script clones the upstream v0.19.0 tag and verifies the exact commit before the compiler uses it. If a different checkout is already present, the script stops instead of silently building against it.

## Run

```bash
./flint run examples/hello.js
./flint --allow-read=./examples run examples/hello.js
./flint --allow-env run examples/hello.js
```

Without explicit flags, the custom Flint.fs.readText and Flint.env.get helpers deny access. A scoped read example should only access files below the resolved scope directory.

## Tests

```bash
make test
```

The smoke test verifies the example runs, that filesystem and environment access are denied by default, and that the opt-in helpers work as expected.

## Project layout

- src/main.c — runtime entry point, CLI parsing and QuickJS lifecycle.
- src/flint_fs.c — custom filesystem/environment helpers.
- src/permissions.h — permission state passed to the helpers.
- examples/hello.js — smoke-test example.
- scripts/fetch-quickjs.sh — pinned upstream dependency fetcher.
- tests/smoke.sh — runtime behavior checks.
- Makefile — build and test entry points.

## NOVA links

- [NOVA Fleet](https://fleet.novacode.win/)
- [Flint product page](https://fleet.novacode.win/flint/)
- [NOVA Engineering Resource Library](https://fleet.novacode.win/resource-library/)
- [Flint source repository](https://github.com/ebk1996/flint)
- [QuickJS-ng upstream](https://github.com/quickjs-ng/quickjs)

## License

See [LICENSE](./LICENSE). QuickJS-ng is a separate upstream dependency and retains its own license; review its license and notices before redistribution.
