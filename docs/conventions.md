# Conventions

These rules keep the library readable, safe to paste, and consistent. `tools/lint.py` and the header check (`tools/run_tests.py --kind header`) enforce the mechanical ones.

## 1. What a lib file is

- One component per file under `lib/<category>/`, e.g. `lib/ds/lazy-segtree.h`.
- **File names are unique across all of `lib/`** (kebab-case). A bare name such as `lazy-segtree` identifies a component.
- A file is a self-contained set of `struct`s and free functions. It does not depend on variables from the surrounding solution (no `n`, `a` or `MOD` "in scope") and it keeps no mutable global state.
- Categories: `misc`, `ds`, `graph`, `flow`, `tree`, `math`, `number-theory`, `poly`, `string`, `geometry`, `dp`. Add a new one only when a group of files clearly doesn't fit, and add it to `CATEGORY_ORDER` in `tools/gen_catalog.py`.

## 2. What may be assumed

Only this, which every solution starts with:

```cpp
#include <bits/stdc++.h>
using namespace std;
```

Nothing else is assumed. The contest template adds only `solve()` and `main()` after the pasted code, so lib files must not define global names `solve` or `main`. **Every shorthand a file uses is defined in that file or in a file it includes.**

`bits/stdc++.h` does not guarantee every standard header: since GCC 16 it no longer includes `<cassert>`. A file that uses `assert` therefore has `#include <cassert>` itself, after its lib includes. `lint.py` enforces this, and the header check replaces `assert` after `bits/stdc++.h` with a macro that fails to compile (even inside uninstantiated templates) unless the file includes `<cassert>`.

Scope: data structures and algorithms only. Contest boilerplate (fast IO, debug printing, the template) is kept in the editor and does not belong in `lib/`.

## 3. Shorthands: aliases and macros

Shorthands are welcome when they make code easier to read. Defining them safely:

- **Type aliases** use `using`: `using ll = long long;`. Redeclaring an alias to the *same* type is legal C++, so any number of lib files, and the user's template, may each declare `using ll = long long;` without conflict. Common ones: `ll`, `ull`, `i128` (`__int128`), `ld`.
  - An alias used only inside a struct goes inside the struct (`struct Mint { using ull = unsigned long long; ... }`).
  - Never alias a name to a *different* type than its usual meaning (`using ll = int;` is not allowed).
- **Long template types** may get a short alias next to their definition, e.g. `using SegTreeSum = SegTree<long long, op_sum>;`. Prefer showing such aliases in the Usage section when the right choice depends on the problem (e.g. which modulus to use).
- **Macros** must be guarded so a repeated insert, or a template that already has them, is harmless:
  ```cpp
  #ifndef rep
  #define rep(i, a, b) for (int i = (a); i < (b); i++)
  #endif
  ```
  `lint.py` rejects any `#define NAME` that is not inside `#ifndef NAME`. Prefer functions, lambdas and `constexpr` over macros where they read equally well.

## 4. Dependencies (the contract with the inserter)

- A dependency is declared with **one line per file**: `#include "<path relative to lib/>"`, e.g. `#include "math/modint.h"`, placed right after `#pragma once`.
- To insert a file into a solution, an inserter (such as an editor plugin) resolves these lines recursively, emits each dependency **once** with dependencies first, and strips exactly two kinds of lines: `#pragma once` and `#include "..."`. `tools/concat.py` is the reference implementation, and the header check compiles its output.
- System headers (`#include <cassert>`, `#include <ext/pb_ds/assoc_container.hpp>`, ...) are allowed. They go after the lib includes and are kept when the file is pasted. `bits/stdc++.h` is never included by lib files, because it is assumed.
- No include cycles, and lib files only include lib files.
- **All lib files must compile together in one translation unit.** Global names must therefore be unique across the library. Prefer specific names (`MaxFlowEdge`, not `Edge`), or nest helper types inside the struct that uses them.

## 5. Documentation header

Every lib file starts with this block:

```cpp
/**
 * Title: Lazy Segment Tree
 * Description: Range apply / range fold over a monoid with lazy tags.
 *   Indices are 0-based, ranges half-open [l, r).
 * Usage:
 *   LazySegTree<Node, Tag> st(n);         // or st(vector<Node>)
 *   st.apply(l, r, tag);  st.query(l, r);
 *   To customize: edit Node::op / Tag::apply / Tag::compose below.
 * Complexity: build O(n), each operation O(log n).
 * Notes: optional - pitfalls, overflow caveats, when NOT to use this.
 * Source: optional - reference or inspiration.
 */
#pragma once
#include "math/modint.h"
```

- **Required:** `Title`, `Description`, `Usage`, `Complexity`. **Optional:** `Notes`, `Source`. Continuation lines are indented.
- `Usage` is the most important field. Show the real call syntax for every public operation, the index convention, and where to edit for customization. Someone who has never seen the file should be able to use it in under a minute.
- `Complexity` covers every operation, including memory if it is notable.
- Do **not** write "Verified: ..." by hand. `CATALOG.md` derives it from the tests.
- Comments in the body explain *why* and invariants, not *what*.

## 6. Code style

- C++20 (works on Codeforces and AtCoder). Must compile warning-free with `-Wall -Wextra -Wshadow` on both g++ and clang++.
- Naming: types `PascalCase`; functions, methods and variables `snake_case`; template parameters `T`, `S`, `F`, ...; constants `UPPER_CASE` or `constexpr` `snake_case`.
- **Indices are 0-based and ranges are half-open `[l, r)`** everywhere, unless the algorithm makes this absurd, in which case the header says so loudly.
- Template on the value type where natural (`FenwickTree<T>`). Avoid templates that only obscure things.
- Mark customization points clearly with a `// CUSTOMIZE:` comment (monoid ops, lazy tags, cost types).
- Check preconditions with `assert`. It is caught by the sanitizer builds and costs nothing with `-DNDEBUG`.
- Write `std::move` and `std::forward` qualified (clang warns on the unqualified forms, which the header check turns into errors).
- Do not name members after `std` templates (`rank`, `extent`, `size_t`-like names...): with `using namespace std`, clang parses `x.rank < y` as the start of a template argument list.
- Free functions are not `static` (an unused static function warns under `-Wall`). Use plain or `inline` functions.
- Readability beats brevity: braces on multi-line bodies, descriptive names, one statement per line except for trivial cases. Formatting follows `.clang-format` (4 spaces, 100 columns); `// clang-format off` is fine around deliberately aligned code.
- Speed still matters: no needless `map` where a `vector` works, no `endl`, and recursion only where depth is safe (or the header warns about it).

## 7. When a component is "done"

1. The header is complete and accurate.
2. There is a stress test against a brute force (with edge cases: empty and size-1 inputs, extremes, duplicates).
3. There is a Library Checker test when a matching problem exists.
4. `python3 tools/lint.py`, `python3 tools/run_tests.py <name>` and `python3 tools/gen_catalog.py` have been run, and `docs/roadmap.md` is ticked.
