# Flint QuickJS dependency

The source archive Makefile expects QuickJS-ng source files under third_party/quickjs, but the archive does not include that dependency. The runtime cannot be built until a reviewed, version-pinned QuickJS-ng source dependency is supplied. Do not download an unpinned archive or silently replace it with a different QuickJS fork.
