# Competitive Programming Library

A contest-ready C++ library for Codeforces / AtCoder at a high level (around red rating), in the spirit of [KACTL](https://github.com/kth-competitive-programming/kactl) but **optimized for readability instead of page count**. Every file is self-contained, documented in its header, and tested.

- **[CATALOG.md](CATALOG.md)**: every component, its complexity and its tests (generated)
- **[docs/roadmap.md](docs/roadmap.md)**: what is planned and what is done
- **[docs/conventions.md](docs/conventions.md)**: how files are written (read before contributing)
- **[docs/testing.md](docs/testing.md)**: how everything is tested

## Using a file

Each file in `lib/` is a self-contained `struct` or set of functions. A solution only needs

```cpp
#include <bits/stdc++.h>
using namespace std;
```

followed by the file's code. Nothing else is assumed (not even `ll`). Any shorthand a file uses, it defines itself, in a way that won't clash with a typical template (see [conventions §3](docs/conventions.md#3-shorthands-aliases-and-macros)).

The header of each file tells you how to use it:

```cpp
/**
 * Title: Modular Integer (compile-time modulus)
 * Description: ...
 * Usage:
 *   using mint = Mint<998244353>;
 *   mint a = 5, b = -3;
 *   a + b;  a / b;  a.pow(k);  ...
 * Complexity: + - * O(1); inv() and / O(log MOD); pow(k) O(log k).
 */
```

**Dependencies** are declared as `#include "path/relative/to/lib.h"` lines right after `#pragma once`. To paste a file into a solution, insert its dependencies first (each once) and drop the `#pragma once` and `#include "..."` lines. Editor tooling can do this automatically; `tools/concat.py` is a reference implementation:

```bash
python3 tools/concat.py lazy-segtree modint
```

```bash
python3 tools/concat.py --bundle main.cpp > submit.cpp
```

The first prints the files plus their dependencies; the second turns a solution that uses `#include "..."` into one submittable file. File names are unique across `lib/`, so a bare name (`modint`) identifies a file.

## Conventions at a glance

- C++20. Compiles warning-free (`-Wall -Wextra -Wshadow`) on g++ and clang++.
- **0-based indices, half-open ranges `[l, r)`.**
- Types are `PascalCase`; functions and variables are `snake_case`.
- Preconditions are checked with `assert`.
- Customization points are marked `// CUSTOMIZE:`.

## Layout

```
lib/<category>/<name>.h       the library (misc, ds, graph, tree, math, number-theory, poly, string, geometry, dp)
tests/<category>/*.stress.cpp randomized tests vs brute force (sanitizers on)
tests/<category>/*.lc.cpp     Library Checker solutions (judged offline on official data)
tests/test-utils.h            random generators and CHECK macros for stress tests
tests/user-prelude.h          stand-in for your contest template (catches name clashes)
tools/                        test runner, Library Checker driver, lint, catalog, concat
docs/                         conventions, testing guide, roadmap
legacy/                       old snippets awaiting rewrite (not part of the library)
```

## Testing

```bash
python3 tools/lint.py
```

```bash
python3 tools/run_tests.py
```

```bash
python3 tools/gen_catalog.py
```

These run, in order: the static checks (header format, unique names, include graph, guarded macros); the header check, stress tests and Library Checker tests; and the regeneration of `CATALOG.md`. See [docs/testing.md](docs/testing.md) for filters, seed replay, and how to write tests. CI runs all of this on every push.

**Personalize the clash check:** replace the body of `tests/user-prelude.h` with the top of your own contest template, so that every lib file is compiled against it.
