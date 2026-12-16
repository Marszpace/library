#!/usr/bin/env python3
"""Run solutions against Library Checker problems, fully offline from judge.yosupo.jp.

Test data is produced by the official generator from the
yosupo06/library-checker-problems repository, pinned to the commit in
tools/config.json and cached under .cache/library-checker-problems.

  libchecker.py fetch                      # clone/update the pinned repo
  libchecker.py gen point_add_range_sum    # generate cases for problems
  libchecker.py run BINARY PROBLEM         # judge a compiled solution

Usually you do not call this directly: tools/run_tests.py does it for *.lc.cpp tests.
"""

from __future__ import annotations

import argparse
import resource
import subprocess
import sys
import tempfile
import time
import tomllib
from dataclasses import dataclass
from pathlib import Path

from common import CACHE, CONFIG, ToolError

LC = CONFIG["library_checker"]
REPO_DIR = CACHE / "library-checker-problems"
STAMP_NAME = ".generated-at-commit"


def git(*args: str, cwd: Path = REPO_DIR) -> str:
    return subprocess.run(
        ["git", *args], cwd=cwd, check=True, capture_output=True, text=True
    ).stdout.strip()


def ensure_repo() -> None:
    """Make REPO_DIR a checkout of exactly the pinned commit (shallow)."""
    commit = LC["commit"]
    if (REPO_DIR / ".git").is_dir():
        try:
            if git("rev-parse", "HEAD") == commit:
                return
        except subprocess.CalledProcessError:
            pass
    else:
        REPO_DIR.mkdir(parents=True, exist_ok=True)
        git("init", "-q")
        git("remote", "add", "origin", LC["repo"])
    print(f"[libchecker] fetching library-checker-problems @ {commit[:12]}", file=sys.stderr)
    git("fetch", "-q", "--depth", "1", "origin", commit)
    git("checkout", "-q", "--force", "FETCH_HEAD")


def problem_dir(problem: str) -> Path:
    found = [p.parent for p in REPO_DIR.glob(f"*/{problem}/info.toml")]
    if len(found) != 1:
        raise ToolError(f"Library Checker problem '{problem}' not found (matches: {len(found)})")
    return found[0]


def _unlimited_stack() -> None:
    """Raise the stack limit as far as allowed (the generators and deep recursion need it)."""
    _, hard = resource.getrlimit(resource.RLIMIT_STACK)
    try:
        resource.setrlimit(resource.RLIMIT_STACK, (hard, hard))
    except (ValueError, OSError):
        pass


def ensure_generated(problem: str) -> Path:
    """Generate in/, out/ and the checker for a problem unless already cached."""
    ensure_repo()
    pdir = problem_dir(problem)
    stamp = pdir / STAMP_NAME
    if stamp.is_file() and stamp.read_text().strip() == LC["commit"] and (pdir / "checker").is_file():
        return pdir
    print(f"[libchecker] generating '{problem}' (first time only, may take a while)", file=sys.stderr)
    res = subprocess.run(
        [sys.executable, "generate.py", "-p", problem],
        cwd=REPO_DIR,
        capture_output=True,
        text=True,
        preexec_fn=_unlimited_stack,  # on Linux, generate.py relies on the caller's stack limit
    )
    if res.returncode != 0:
        raise ToolError(f"generator failed for '{problem}':\n{res.stdout[-3000:]}{res.stderr[-3000:]}")
    stamp.write_text(LC["commit"] + "\n")
    return pdir


@dataclass
class CaseResult:
    name: str
    verdict: str  # AC, WA, RE, TLE
    seconds: float
    detail: str = ""




def judge(binary: Path, problem: str) -> tuple[list[CaseResult], float]:
    """Run `binary` on every case. Returns (results, time limit in seconds)."""
    pdir = ensure_generated(problem)
    tl = float(tomllib.loads((pdir / "info.toml").read_text())["timelimit"])
    hard_limit = tl * LC["tle_fail_factor"]
    results = []
    with tempfile.TemporaryDirectory() as tmp:
        for inp in sorted((pdir / "in").glob("*.in")):
            ans = pdir / "out" / (inp.stem + ".out")
            outp = Path(tmp) / (inp.stem + ".out")
            with inp.open("rb") as fin, outp.open("wb") as fout:
                start = time.perf_counter()
                try:
                    proc = subprocess.run(
                        [str(binary)], stdin=fin, stdout=fout, stderr=subprocess.PIPE,
                        timeout=hard_limit + 1, preexec_fn=_unlimited_stack,
                    )
                except subprocess.TimeoutExpired:
                    results.append(CaseResult(inp.stem, "TLE", time.perf_counter() - start))
                    continue
                elapsed = time.perf_counter() - start
            if proc.returncode != 0:
                err = proc.stderr.decode(errors="replace")[-500:]
                results.append(CaseResult(inp.stem, "RE", elapsed, f"exit {proc.returncode}: {err}"))
                continue
            chk = subprocess.run(
                [str(pdir / "checker"), str(inp), str(outp), str(ans)], capture_output=True, text=True
            )
            if chk.returncode != 0:
                results.append(CaseResult(inp.stem, "WA", elapsed, (chk.stderr or chk.stdout).strip()[:500]))
            elif elapsed > hard_limit:
                results.append(CaseResult(inp.stem, "TLE", elapsed))
            else:
                results.append(CaseResult(inp.stem, "AC", elapsed))
    return results, tl


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("fetch")
    g = sub.add_parser("gen")
    g.add_argument("problems", nargs="+")
    r = sub.add_parser("run")
    r.add_argument("binary", type=Path)
    r.add_argument("problem")
    args = ap.parse_args()
    try:
        if args.cmd == "fetch":
            ensure_repo()
        elif args.cmd == "gen":
            for p in args.problems:
                print(ensure_generated(p))
        else:
            results, tl = judge(args.binary.resolve(), args.problem)
            for c in results:
                print(f"{c.verdict:4} {c.seconds:6.2f}s  {c.name}  {c.detail}")
            bad = [c for c in results if c.verdict != "AC"]
            print(f"{len(results) - len(bad)}/{len(results)} AC (TL {tl}s)")
            return 1 if bad else 0
    except (ToolError, subprocess.CalledProcessError) as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
