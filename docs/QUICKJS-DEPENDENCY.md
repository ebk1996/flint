# QuickJS-ng dependency

Flint uses QuickJS-ng from the upstream project at https://github.com/quickjs-ng/quickjs.

- Upstream release: v0.19.0
- Pinned commit: 1be9d97be830a174ac53ff64fa3d819d264c62df
- Fetcher: scripts/fetch-quickjs.sh
- Verification: the script checks the exact commit after cloning and refuses to build from a different revision.

The upstream source is fetched into third_party/quickjs at build time and is not copied into this repository. Review upstream license and notices before distributing a combined binary.
