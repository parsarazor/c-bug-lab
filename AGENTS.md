# AGENTS.md

C11 utility library + `cbl` CLI. No dependencies beyond a C compiler, `make` and libm.

## Commands

```bash
make                      # build build/cbl
make test                 # unit tests under ASan + UBSan (what CI runs, with gcc and clang)
make asan                 # build build/cbl-asan to reproduce memory bugs from the CLI
make clean
```

CI (`.github/workflows/ci.yml`) also builds with `-Werror`, so a change must compile warning-free with both gcc and clang.

## Conventions

- C11, 4-space indent, braces on every `if`/`for`/`while`.
- Public API lives in `include/*.h`; keep the documented contract in the header comments and make the code honor it.
- Every bug fix adds a regression test to `tests/test_main.c` that fails before the fix and passes after it (use `CHECK`; add a new `test_*` function for a new area).
- Memory: every `malloc`/`realloc` result is checked; whatever a function allocates is freed on every path.
- Don't change the CLI's output format or exit codes unless the issue asks for it.
