---
name: build-and-test
description: Configure, build and run tests for evs-hwfw-ecafa libs and tools on Linux (preset all-pc-linux-debug). Use before declaring any code change done.
---

# Build and test

```console
cmake --preset all-pc-linux-debug -B out/build/all-pc-linux-debug
cd out/build/all-pc-linux-debug
cmake --build . --target evs-hwfw-npp-io-tests evs-hwfw-emul-core-services \
      evs-hwfw-emul-ecafa-client evs-hwfw-emul-core-services-tests -j8
binaries/bin/evs-hwfw-npp-io-tests 2>&1 | grep -a -E "^\[  (FAILED|PASSED)"
ctest
```

Pitfalls:
- Re-run the configure step after adding, renaming or removing files in a `CMakeLists.txt`.
- Output may contain binary data → `grep -a`.
- npp-io loopback tests use port 29966 and take ~15 s; don't run two instances at once.
- Stale compiler/toolchain cache: see `documentation/building.md` ("Recovering a stale compiler/toolchain cache").
- P6X (remote target) build/deploy tasks need the target reachable; they can't be verified locally.
- Coverage: build with coverage flags and use `lcov` (exclusions in `coverage.exclusion`).
