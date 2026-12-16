#!/usr/bin/env python3
"""Compile and run the library's tests.

  run_tests.py                       # header check + all stress + all LC tests
  run_tests.py modint                # only tests/headers whose path contains "modint"
  run_tests.py --kind stress         # one kind: header | stress | lc
  run_tests.py --changed             # only what is affected by changes vs origin/main
  SEED=123 run_tests.py modint       # replay a failing stress test

Test kinds:
  header  every lib file, on g++ and clang++, -Werror, concatenated with its deps
          (no -I) between the contest template's prelude (bits/stdc++.h +
          using namespace std) and its solve()/main() skeleton; plus all lib
          files together in one TU.
  stress  tests/**/<name>.stress.cpp: built with sanitizers, must exit 0.
  lc      tests/**/<name>.<problem>.lc.cpp: built -O2, judged on Library Checker data.
"""

from __future__ import annotations

import argparse
import hashlib
import os
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path

import libchecker
from common import (CACHE, CONFIG, LIB, ROOT, TESTS, ToolError, classify_test, closure, lib_files,
                    rel, test_files)
from concat import concat

BIN = CACHE / "bin"
SRC = CACHE / "src"
# A pasted lib file ends up between these two parts of the contest template.
# GCC 16+'s bits/stdc++.h no longer includes <cassert>, so a lib file that uses assert
# must include it itself. To catch a missing include even inside uninstantiated templates,
# assert is replaced by a macro naming an undeclared identifier; <cassert> redefines it.
PRELUDE = ("#include <bits/stdc++.h>\n#undef assert\n"
           "#define assert(...) lib_file_must_include_cassert\nusing namespace std;\n\n")
SKELETON = "\nvoid solve() {}\n\nint main() {\n    solve();\n    return 0;\n}\n"


@dataclass
class Result:
    kind: str
    name: str
    ok: bool
    seconds: float
    log: str = ""


# --------------------------------------------------------------------------- compiling


def compilers() -> list[str]:
    found = [c for c in ("g++", "clang++") if shutil.which(c)]
    if "g++" not in found:
        raise ToolError("g++ not found")
    return found


def build(src: Path, flags: list[str], compiler: str = "g++") -> tuple[Path | None, str]:
    """Compile `src` to a cached binary. Returns (binary or None on error, compiler output)."""
    cmd_flags = [f"-std={CONFIG['std']}", *CONFIG["warnings"], *flags, f"-I{LIB}", f"-I{TESTS}"]
    h = hashlib.sha256(" ".join([compiler, *cmd_flags]).encode())
    for f in closure(src):
        h.update(f.read_bytes())
    out = BIN / f"{src.stem}-{h.hexdigest()[:16]}"
    if out.is_file():
        return out, ""
    BIN.mkdir(parents=True, exist_ok=True)
    tmp = out.with_suffix(".tmp")
    res = subprocess.run([compiler, *cmd_flags, str(src), "-o", str(tmp)], capture_output=True, text=True)
    if res.returncode != 0:
        return None, res.stderr
    tmp.rename(out)
    return out, res.stderr


def syntax_check(code: str, tag: str, compiler: str) -> tuple[bool, str]:
    """Compile a source string with -fsyntax-only -Werror and no -I lib."""
    SRC.mkdir(parents=True, exist_ok=True)
    path = SRC / f"{tag}.{compiler}.cpp"
    path.write_text(code)
    flags = [f"-std={CONFIG['std']}", *CONFIG["warnings"], "-Werror", "-fsyntax-only"]
    res = subprocess.run([compiler, *flags, str(path)], capture_output=True, text=True)
    return res.returncode == 0, f"$ {compiler} {' '.join(flags)} {rel(path)}\n{res.stderr}"


# --------------------------------------------------------------------------- test kinds


def header_jobs(files: list[Path], with_all: bool):
    """Yield callables, one per header-check compile."""
    for comp in compilers():
        for f in files:
            name = f.relative_to(LIB).as_posix()
            code = PRELUDE + concat([f]) + SKELETON
            yield lambda c=comp, code=code, name=name: _header(
                f"{name} [{c}]", code, name.replace("/", "__"), c)
        if with_all:
            code = PRELUDE + concat(lib_files()) + SKELETON
            yield lambda c=comp, code=code: _header(f"<all lib files in one TU> [{c}]", code, "ALL", c)


def _header(name: str, code: str, tag: str, compiler: str) -> Result:
    t = time.perf_counter()
    ok, log = syntax_check(code, tag, compiler)
    return Result("header", name, ok, time.perf_counter() - t, log)


def run_stress(test: Path) -> Result:
    t = time.perf_counter()
    binary, log = build(test, CONFIG["stress_flags"])
    if binary is None:
        return Result("stress", rel(test), False, time.perf_counter() - t, "compile error:\n" + log)
    try:
        res = subprocess.run([str(binary)], capture_output=True, text=True,
                             timeout=CONFIG["stress_timeout_sec"], env=os.environ.copy())
        ok, log = res.returncode == 0, res.stdout[-3000:] + res.stderr[-5000:]
        if not ok:
            log += f"\n(exit code {res.returncode})"
    except subprocess.TimeoutExpired:
        ok, log = False, f"timed out after {CONFIG['stress_timeout_sec']}s"
    return Result("stress", rel(test), ok, time.perf_counter() - t, log)


def run_lc(test: Path, problem: str) -> Result:
    t = time.perf_counter()
    binary, log = build(test, CONFIG["lc_flags"])
    if binary is None:
        return Result("lc", rel(test), False, time.perf_counter() - t, "compile error:\n" + log)
    try:
        cases, tl = libchecker.judge(binary, problem)
    except (ToolError, subprocess.CalledProcessError) as e:
        return Result("lc", rel(test), False, time.perf_counter() - t, str(e))
    bad = [c for c in cases if c.verdict != "AC"]
    slow = max(cases, key=lambda c: c.seconds) if cases else None
    lines = [f"{len(cases) - len(bad)}/{len(cases)} AC, max {slow.seconds:.2f}s on {slow.name} (TL {tl}s)"
             if slow else "no test cases found"]
    if slow and slow.seconds > tl:
        lines.append(f"WARNING: slower than the time limit on {slow.name}")
    lines += [f"{c.verdict} {c.name} {c.seconds:.2f}s {c.detail}" for c in bad[:10]]
    return Result("lc", rel(test), bool(cases) and not bad, time.perf_counter() - t, "\n".join(lines))


# --------------------------------------------------------------------------- selection


def changed_files(base: str) -> set[Path]:
    def git(*a):
        return subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True, check=True).stdout.split("\n")
    names = git("diff", "--name-only", f"{base}...HEAD") + git("diff", "--name-only", "HEAD")
    names += git("ls-files", "--others", "--exclude-standard")
    return {(ROOT / n).resolve() for n in names if n}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("filter", nargs="*", help="only items whose path contains one of these substrings")
    ap.add_argument("--kind", choices=["header", "stress", "lc"], action="append",
                    help="run only these kinds (repeatable); default: all")
    ap.add_argument("--changed", nargs="?", const="origin/main", metavar="BASE",
                    help="only items affected by changes since BASE (default origin/main)")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 2)
    ap.add_argument("-v", "--verbose", action="store_true", help="print logs of passing items too")
    args = ap.parse_args()
    kinds = set(args.kind or ["header", "stress", "lc"])

    try:
        changed = changed_files(args.changed) if args.changed else None

        def selected(p: Path) -> bool:
            if args.filter and not any(s in rel(p) for s in args.filter):
                return False
            if changed is not None and not (set(closure(p)) & changed):
                return False
            return True

        jobs = []
        if "header" in kinds:
            files = [f for f in lib_files() if selected(f)]
            with_all = bool(lib_files()) and not args.filter and (changed is None or bool(files))
            jobs += list(header_jobs(files, with_all))
        lc_tests = []
        for t in test_files():
            info = classify_test(t)
            if info.kind in kinds and selected(t):
                if info.kind == "stress":
                    jobs.append(lambda t=t: run_stress(t))
                else:
                    lc_tests.append((t, info.problem))
        if lc_tests:
            libchecker.ensure_repo()
            # Generate serially first (the generator is not safe to run concurrently).
            for p in sorted({p for _, p in lc_tests}):
                libchecker.ensure_generated(p)
            jobs += [lambda t=t, p=p: run_lc(t, p) for t, p in lc_tests]
    except (ToolError, subprocess.CalledProcessError) as e:
        print(f"error: {e}", file=sys.stderr)
        return 1

    if not jobs:
        print("nothing to run")
        return 0

    results: list[Result] = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for r in pool.map(lambda job: job(), jobs):
            results.append(r)
            mark = "PASS" if r.ok else "FAIL"
            print(f"{mark}  {r.kind:6} {r.seconds:6.1f}s  {r.name}", flush=True)
            if r.log.strip() and (not r.ok or args.verbose or r.kind == "lc"):
                print("      " + r.log.strip().replace("\n", "\n      "), flush=True)

    failed = [r for r in results if not r.ok]
    print(f"\n{len(results) - len(failed)}/{len(results)} passed")
    for r in failed:
        print(f"  FAILED: {r.kind} {r.name}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
