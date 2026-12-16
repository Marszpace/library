# Testing

Every lib file is checked in three ways:

| Kind | What it proves | File |
|---|---|---|
| **header** | The file compiles alone, warning-free (`-Werror`), on g++ **and** clang++, once concatenated with its dependencies and placed where it would be pasted: after `#include <bits/stdc++.h>` / `using namespace std;` and before the template's `solve()` / `main()`. All lib files also compile together in one TU. | automatic, no file needed |
| **stress** | Results match a brute force on many random and edge-case inputs, under AddressSanitizer, UBSan and `_GLIBCXX_DEBUG`. | `tests/<category>/<name>.stress.cpp` |
| **lc** | The code is correct **and fast** on the official Library Checker data. | `tests/<category>/<name>.<problem>.lc.cpp` |

## Running

```bash
python3 tools/run_tests.py
```

```bash
python3 tools/run_tests.py segtree
```

```bash
python3 tools/run_tests.py --kind stress
```

```bash
python3 tools/run_tests.py --changed
```

```bash
SEED=123456 python3 tools/run_tests.py modint --kind stress
```

```bash
STRESS_SCALE=20 python3 tools/run_tests.py --kind stress
```

In order, these run: everything; items whose path contains `segtree`; one kind only (`header`, `stress` or `lc`, repeatable); only what is affected by changes since `origin/main`; a replay of a failing stress run (the seed is printed on failure); and a longer soak run. `-v` prints logs of passing tests too.

Compiled binaries are cached under `.cache/bin` by content hash, so re-runs are fast. Delete `.cache/` to start clean.

Requirements: Python 3.11+, g++ (C++20), and clang++ for the second header check (skipped if absent). Nothing needs to be pip-installed. Git and network access to github.com are needed the first time an LC problem is generated.

## Writing a stress test

`tests/test-utils.h` provides the following:

- `test::rand_int(lo, hi)` (inclusive), `test::rand_real`, `test::rand_vec(n, lo, hi)`, `test::rand_tree(n)` (edge list; random, path-like and star-like shapes), `test::rand_graph(n, m, connected)`, and `test::rng()` (a `mt19937_64`).
- `test::iters(base)` gives an iteration count scaled by `STRESS_SCALE`.
- `CHECK(cond)`, `CHECK_EQ(a, b)` (prints both sides, including containers, pairs and `__int128`), and `CHECK_MSG(cond, string)`. On failure they print the location and the seed, then abort. They are expressions, so `x++, CHECK(ok)` and unbraced `if`s work.
- `test::pass()` goes at the end of `main`.

Pattern:

```cpp
#include "test-utils.h"
#include "ds/fenwick-tree.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(0, 30);                 // include n = 0 and tiny sizes
        auto a = test::rand_vec<long long>(n, -1e9, 1e9);
        FenwickTree<long long> fw(a);
        // ... random operations, each compared with a naive O(n) version ...
    }
    test::pass();
}
```

Guidelines:

- **Small sizes, many iterations.** Bugs show up at n = 0, 1, 2 and at boundaries. Mix random values with extremes (0, ±max, duplicates, all-equal).
- Make the brute force *obviously* correct, even if it is slow.
- Exercise every public operation and every template "mode" the header advertises.
- Keep the default run under ~10 s; sanitizers slow code down by roughly 3–10x.
- Tests of pb_ds containers (`gp_hash_table`, `tree`) must start with `#undef _GLIBCXX_DEBUG` and `#undef _GLIBCXX_DEBUG_PEDANTIC`, before any include. In debug mode pb_ds re-validates the whole container on every operation, which turns milliseconds into minutes.

## Writing a Library Checker test

1. Find the problem on https://judge.yosupo.jp. Its id is the last URL segment (e.g. `point_add_range_sum`).
2. Create `tests/<category>/<name>.<problem>.lc.cpp` whose **first line** is exactly
   `// problem: https://judge.yosupo.jp/problem/<problem>`
3. Write a normal stdin/stdout solution that uses the lib file through `#include "<category>/<file>.h"`.

The runner fetches `yosupo06/library-checker-problems` at the commit pinned in `tools/config.json`, runs its official generator for that problem only (cached in `.cache/`), runs your binary (built with `-O2`) on every case, and judges each case with the problem's own checker. Cases slower than the time limit print a warning; cases slower than 2x the limit fail. Note that this machine's speed differs from the judge's.

Useful directly:

```bash
python3 tools/libchecker.py gen point_add_range_sum
```

```bash
python3 tools/libchecker.py run ./a.out point_add_range_sum
```

To move to newer problem data, update `commit` in `tools/config.json`.

## Other tools

- `python3 tools/lint.py` checks the header fields, `#pragma once`, unique names, includes and cycles, guarded `#define`s, and test file naming. With `--strict`, warnings such as "untested file" count as errors.
- `python3 tools/gen_catalog.py` regenerates `CATALOG.md`; `--check` is used in CI.
- `python3 tools/concat.py NAME...` prints files with their dependencies inlined, as an inserter would. `--bundle main.cpp` inlines a solution's local includes, and `--all` concatenates the whole library.

## CI

`.github/workflows/ci.yml` runs lint, the catalog check, and `run_tests.py` (header, stress and lc) on every push and pull request. Library Checker data is cached between runs, keyed on the pinned commit.
