# Flint Runtime

Flint is a NOVA runtime MVP. The current repository contains flint-runtime-mvp.zip, a source snapshot that must be reviewed before describing Flint as a reproducible install or production runtime.

## Current status

- Source archive: [flint-runtime-mvp.zip](./flint-runtime-mvp.zip)
- Build/install status: not verified from a clean checkout.
- Versioned release: not currently asserted.
- NOVA relationship: tracked as a standalone NOVA system and discoverable from Fleet.

## Review and extraction

The **Inspect and package source archive** workflow validates the ZIP, rejects path traversal, extracts the snapshot into a temporary directory, and publishes it as a GitHub Actions artifact. Archive contents are never executed.

After review, promote the real source into a maintainable project tree. Record its actual language, entry points, supported platforms, dependencies, configuration, and known limitations. Add unit tests and a reproducible build before publishing release binaries.

## Recommended implementation documentation

The maintained implementation README should cover runtime architecture and component responsibilities; supported host OS and prerequisites; install, configure, update, rollback, and uninstall procedures; implemented CLI commands and exit codes; API contracts and integration examples; security model, permissions, logging, and troubleshooting; and build provenance, checksums, release compatibility, and support policy.

## Security and release gates

Never execute an unreviewed archive as part of CI. Review third-party code and licenses, pin dependencies, scan dependencies, run tests, build from a clean runner, and publish signed/checksummed versioned artifacts only after those checks pass.

## Related links

- [NOVA Fleet](https://fleet.novacode.win/)
- [NOVA Systems catalog](https://fleet.novacode.win/systems/)
- [Flint repository](https://github.com/ebk1996/flint)
- [NOVA resource library](https://github.com/ebk1996/stackBlitz)
