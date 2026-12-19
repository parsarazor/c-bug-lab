# c-bug-lab

A tiny C11 utility library and CLI (`cbl`) used as a test bed for the autoParsa bot.
It contains **known bugs on purpose**; each one has an open issue.

## Build and test

```bash
make            # builds build/cbl
make test       # unit tests with AddressSanitizer + UndefinedBehaviorSanitizer
make asan       # builds build/cbl-asan, the CLI with sanitizers (handy for reproducing bugs)
```

## CLI

```text
cbl mean N...       mean of the numbers
cbl max N...        largest number
cbl find KEY N...   index of KEY in the ascending numbers, or -1
cbl port STR        prints the port, or "invalid"
cbl join WORD...    words joined with single spaces
cbl remove X N...   the numbers without the first X
cbl move X N...     the numbers with the first X moved to the end
cbl drain N...      queues the numbers, then pops and prints them in order
```

## Layout

| Path | What |
| --- | --- |
| `include/`, `src/` | `strbuf` (growable string), `list` (singly linked list), `stats`, `search`, `parse` |
| `src/main.c` | the `cbl` CLI |
| `tests/test_main.c` | unit tests (a small `CHECK` macro, no framework) |
