# Flint Runtime (MVP)

A lightweight, capability-sandboxed JavaScript runtime built on QuickJS-ng for NOVA Fleet.

## Quick Start

1. Drop `quickjs-ng` source files into `third_party/quickjs/`:
   ```bash
   git clone https://github.com/quickjs-ng/quickjs.git third_party/quickjs
   ```
2. Build the single binary:
   ```bash
   make
   ```
3. Run the example:
   ```bash
   ./flint run examples/hello.js
   ./flint --allow-read=./examples run examples/hello.js
   ./flint --allow-env run examples/hello.js
   ```
