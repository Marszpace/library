# CLAUDE.md

Contest-ready C++20 CP library (Codeforces/AtCoder, around red level), KACTL-like but optimized for readability. Read `docs/conventions.md` before writing library code, and `docs/testing.md` before writing tests.

## Hard rules
- Only `#include <bits/stdc++.h>` and `using namespace std;` may be assumed. Anything else a file uses (`ll`, aliases, macros) must be defined in that file or in a lib file it includes. Aliases use `using`; macros are wrapped in `#ifndef NAME`. `assert` needs `#include <cassert>` (GCC 16's bits/stdc++.h dropped it).
- One component per file in `lib/<category>/`. File names are unique across `lib/`. Global names are unique across the whole library (everything must compile in one TU).
- Dependencies: `#include "<path relative to lib/>"` lines only, right after `#pragma once`.
- Every lib file starts with the `/** Title / Description / Usage / Complexity [/ Notes / Source] */` header. Usage must show real call syntax.
- 0-based indices, half-open `[l, r)`. `PascalCase` types, `snake_case` functions and variables.
- The user inserts files with their own editor tooling. Do not build editor or nvim integration.
- Scope is data structures and algorithms only. No contest boilerplate (fast IO, debug macros, templates): the user keeps those in their editor.
- The user's template is just `bits/stdc++.h`, `using namespace std;`, then `void solve()` and `int main()`. Lib code is pasted above `solve()`, so never define global `solve` or `main`.

## Scope and references
`docs/roadmap.md` is the master list (P0, then P1, then P2). Each item names the reference libraries that have it (KACTL, the team's KACTL fork, ttamx/icpc-book, ttamx/cp-library, ShahjalalShohag/code-library). To read their approach, shallow-clone the reference read-only next to this repo (e.g. `git clone --depth 1 https://github.com/ttamx/cp-library ../ttamx/cp-library`; the fork needs `--branch vn-icpc-danang-2026-fill`). Use them for ideas only: rewrite to our conventions and never copy code as is.

## Adding a component (definition of done)
1. Write `lib/<category>/<name>.h` with a complete header.
2. Write `tests/<category>/<name>.stress.cpp`, which compares against a brute force using `tests/test-utils.h` and covers edge cases (n = 0/1, extremes, duplicates).
3. If a Library Checker problem fits (see the ids in `docs/roadmap.md`), write `tests/<category>/<name>.<problem>.lc.cpp` whose first line is `// problem: https://judge.yosupo.jp/problem/<problem>`.
4. Run `python3 tools/lint.py`, `python3 tools/run_tests.py <name>` and `python3 tools/gen_catalog.py`. All must pass.
5. Tick the item in `docs/roadmap.md`.

## Commands
```
python3 tools/lint.py                       # static checks
python3 tools/run_tests.py [filter...]      # header + stress + lc (use --kind, --changed, -v)
SEED=<n> python3 tools/run_tests.py <name>  # replay a failing stress test
python3 tools/gen_catalog.py                # regenerate CATALOG.md (CI checks it is fresh)
python3 tools/concat.py <name>...           # file + deps as they would be pasted
```
The first LC run of a problem clones `yosupo06/library-checker-problems` (the commit is pinned in `tools/config.json`) into `.cache/` and runs its generator. Later runs are cached.
