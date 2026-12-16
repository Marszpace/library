#!/usr/bin/env python3
"""Static checks on lib/ and tests/ (fast, no compiling).

  lint.py            # report errors (exit 1) and warnings (exit 0)
  lint.py --strict   # treat warnings as errors

Errors:
  - lib file lacks the /** ... */ doc block or a required field
    (Title, Description, Usage, Complexity), or has `#pragma once` missing
  - two lib files share a file name (names must be unique across lib/)
  - a local include does not resolve, a lib file includes something outside lib/,
    or there is an include cycle
  - a `#define NAME` in lib/ that is not guarded by `#ifndef NAME`
  - a lib file that uses assert( without `#include <cassert>`
  - a test file with a bad name, or an LC test without its `// problem:` line
Warnings:
  - a lib file that no test includes directly
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path

from common import (LIB, PRAGMA_ONCE_RE, ToolError, classify_test, direct_deps, lib_files,
                    parse_header, rel, test_files, tests_by_lib_file, topo_deps)

DEFINE_RE = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)")
IFNDEF_RE = re.compile(r"^\s*#\s*(?:ifndef\s+([A-Za-z_]\w*)|if\s+!\s*defined\s*\(?\s*([A-Za-z_]\w*))")


def check_lib_file(path: Path, errors: list[str]) -> None:
    where = rel(path)
    h = parse_header(path)
    errors += [f"{where}: {e}" for e in h.errors]

    text = path.read_text()
    lines = text.splitlines()
    if not any(PRAGMA_ONCE_RE.match(line) for line in lines):
        errors.append(f"{where}: missing #pragma once")

    # bits/stdc++.h does not include <cassert> on newer GCC (16+).
    if re.search(r"\bassert\(", text) and "#include <cassert>" not in text:
        errors.append(f"{where}: uses assert but does not '#include <cassert>'")

    # Every #define must sit inside an `#ifndef SAME_NAME` guard.
    open_guards: list[str | None] = []
    for i, line in enumerate(lines, 1):
        s = line.strip()
        m = IFNDEF_RE.match(s)
        if m:
            open_guards.append(m.group(1) or m.group(2))
        elif re.match(r"#\s*if", s):
            open_guards.append(None)
        elif re.match(r"#\s*endif", s) and open_guards:
            open_guards.pop()
        d = DEFINE_RE.match(s)
        if d and d.group(1) not in open_guards:
            errors.append(f"{where}:{i}: '#define {d.group(1)}' must be wrapped in '#ifndef {d.group(1)}'")

    try:
        for dep in direct_deps(path):
            if not dep.is_relative_to(LIB):
                errors.append(f"{where}: includes {rel(dep)}, which is outside lib/")
        topo_deps(path)
    except ToolError as e:
        errors.append(str(e))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--strict", action="store_true", help="treat warnings as errors")
    args = ap.parse_args()
    errors: list[str] = []
    warnings: list[str] = []

    by_name: dict[str, list[Path]] = defaultdict(list)
    for f in lib_files():
        by_name[f.stem].append(f)
        check_lib_file(f, errors)
    for name, paths in by_name.items():
        if len(paths) > 1:
            errors.append(f"file name '{name}' is not unique: " + ", ".join(rel(p) for p in paths))

    for t in test_files():
        try:
            info = classify_test(t)
            direct_deps(t)
        except ToolError as e:
            errors.append(str(e))
            continue
        if info.kind == "lc":
            first = t.read_text().splitlines()[:1]
            want = f"// problem: https://judge.yosupo.jp/problem/{info.problem}"
            if first != [want]:
                errors.append(f"{rel(t)}: first line must be '{want}'")

    try:
        for f, tests in tests_by_lib_file().items():
            if not tests:
                warnings.append(f"{rel(f)}: not included directly by any test")
    except ToolError:
        pass  # already reported above

    for w in warnings:
        print(f"warning: {w}")
    for e in errors:
        print(f"error: {e}")
    if args.strict:
        errors += warnings
    print(f"lint: {len(errors)} error(s), {len(warnings)} warning(s)")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
