#!/usr/bin/env python3
"""Concatenate lib files with their dependencies, as an inserter would.

This is a *testing* tool: it simulates inserting library files into a
solution buffer, to prove the result compiles without any -I flags.
It is also handy for building a single-file submission by hand.

  concat.py segtree                 # one file + deps (by unique name or path)
  concat.py segtree modint dsu      # several files, shared deps emitted once
  concat.py --all                   # every lib file in one translation unit
  concat.py --bundle main.cpp       # inline the local includes of a source file

Output goes to stdout. Each inserted file is preceded by `// ---- <path> ----`.
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

from common import LIB, ROOT, ToolError, closure, lib_files, rel, strip_for_concat


def find_lib_file(name: str) -> Path:
    """Accept a unique stem ('modint'), a file name, or a path under lib/ or the repo."""
    for cand in (Path(name), LIB / name, ROOT / name):
        if cand.is_file():
            return cand.resolve()
    stem = Path(name).stem
    matches = [p for p in lib_files() if p.stem == stem]
    if len(matches) == 1:
        return matches[0].resolve()
    if not matches:
        raise ToolError(f"no lib file named '{name}'")
    raise ToolError(f"'{name}' is ambiguous: " + ", ".join(rel(m) for m in matches))


def concat(paths: list[Path]) -> str:
    """Concatenate the closures of `paths`, each file emitted once, deps first."""
    seen: set[Path] = set()
    chunks: list[str] = []
    for p in paths:
        for f in closure(p):
            if f not in seen:
                seen.add(f)
                chunks.append(f"// ---- {rel(f)} ----\n" + strip_for_concat(f.read_text()))
    return "\n".join(chunks)


def bundle(src: Path) -> str:
    """Replace the local includes of `src` with the files they bring in."""
    deps = closure(src)[:-1]
    body = strip_for_concat(src.read_text())
    chunks = [f"// ---- {rel(f)} ----\n" + strip_for_concat(f.read_text()) for f in deps]
    # Keep the source's own system includes / using-directives at the very top.
    head, rest = [], body.splitlines()
    while rest and (rest[0].lstrip().startswith(("#include", "using namespace")) or not rest[0].strip()):
        head.append(rest.pop(0))
    return "\n".join(head) + "\n\n" + "\n".join(chunks) + "\n" + "\n".join(rest) + "\n"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="lib files (unique name or path)")
    ap.add_argument("--all", action="store_true", help="concatenate every lib file")
    ap.add_argument("--bundle", metavar="SRC", help="inline the local includes of SRC")
    args = ap.parse_args()
    try:
        if args.bundle:
            sys.stdout.write(bundle(Path(args.bundle).resolve()))
        elif args.all:
            sys.stdout.write(concat(lib_files()))
        elif args.names:
            sys.stdout.write(concat([find_lib_file(n) for n in args.names]))
        else:
            ap.print_help()
            return 2
    except ToolError as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
