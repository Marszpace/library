"""Shared helpers for the library tooling.

Everything here uses only the Python standard library (3.11+).

Terminology:
  lib file   -- a header under lib/ (the library proper)
  test file  -- a .cpp under tests/ (stress or Library Checker test)
  local include -- a line `#include "path"`; for lib files the path is relative to lib/
"""

from __future__ import annotations

import json
import re
from dataclasses import dataclass, field
from functools import cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LIB = ROOT / "lib"
TESTS = ROOT / "tests"
CACHE = ROOT / ".cache"
CONFIG = json.loads((ROOT / "tools" / "config.json").read_text())

LIB_EXTENSIONS = {".h", ".hpp"}
REQUIRED_FIELDS = ["Title", "Description", "Usage", "Complexity"]
OPTIONAL_FIELDS = ["Notes", "Source"]

INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"')
PRAGMA_ONCE_RE = re.compile(r"^\s*#\s*pragma\s+once\b")


class ToolError(Exception):
    """An error caused by the repository content (bad include, cycle, ...)."""


def rel(path: Path) -> str:
    """Path relative to the repository root, with forward slashes."""
    return path.resolve().relative_to(ROOT).as_posix()


def lib_files() -> list[Path]:
    return sorted(p for p in LIB.rglob("*") if p.suffix in LIB_EXTENSIONS)


def test_files() -> list[Path]:
    return sorted(TESTS.rglob("*.cpp"))


# --------------------------------------------------------------------------- includes


def local_includes(path: Path) -> list[str]:
    """The raw paths of all `#include "..."` lines in a file, in order."""
    out = []
    for line in path.read_text().splitlines():
        m = INCLUDE_RE.match(line)
        if m:
            out.append(m.group(1))
    return out


def resolve_include(name: str, including: Path) -> Path:
    """Resolve an include the way the compiler does with `-I lib -I tests`.

    The including file's own directory is tried first (standard quote-include
    behaviour), then lib/, then tests/.
    """
    for base in (including.parent, LIB, TESTS):
        cand = (base / name).resolve()
        if cand.is_file():
            return cand
    raise ToolError(f'{rel(including)}: cannot resolve #include "{name}"')


@cache
def direct_deps(path: Path) -> tuple[Path, ...]:
    return tuple(resolve_include(n, path) for n in local_includes(path))


def topo_deps(path: Path) -> list[Path]:
    """All transitive local dependencies of `path` (excluded), dependencies first.

    Raises ToolError on an include cycle.
    """
    order: list[Path] = []
    state: dict[Path, int] = {}  # 1 = on stack, 2 = done

    def visit(p: Path, stack: list[Path]) -> None:
        if state.get(p) == 2:
            return
        if state.get(p) == 1:
            cyc = " -> ".join(rel(q) for q in stack[stack.index(p):] + [p])
            raise ToolError(f"include cycle: {cyc}")
        state[p] = 1
        for d in direct_deps(p):
            visit(d, stack + [p])
        state[p] = 2
        order.append(p)

    visit(path.resolve(), [])
    return order[:-1]


def closure(path: Path) -> list[Path]:
    """`path` plus all transitive dependencies."""
    return topo_deps(path) + [path.resolve()]


def strip_for_concat(text: str) -> str:
    """Remove `#pragma once` and local includes: what an inserter must drop."""
    keep = [
        line
        for line in text.splitlines()
        if not PRAGMA_ONCE_RE.match(line) and not INCLUDE_RE.match(line)
    ]
    return "\n".join(keep).strip("\n") + "\n"


# --------------------------------------------------------------------------- headers


@dataclass
class Header:
    path: Path
    fields: dict[str, str] = field(default_factory=dict)
    errors: list[str] = field(default_factory=list)

    @property
    def name(self) -> str:
        return self.path.stem

    @property
    def category(self) -> str:
        return self.path.parent.relative_to(LIB).as_posix()

    def one_line(self, key: str) -> str:
        """A field collapsed to a single line (for tables)."""
        return " ".join(self.fields.get(key, "").split())


FIELD_RE = re.compile(r"^([A-Z][A-Za-z ]*):\s?(.*)$")


def parse_header(path: Path) -> Header:
    """Parse the leading `/** ... */` documentation block of a lib file.

    Format: lines ` * Key: value`; following lines that are not `Key:` lines
    are continuation lines of the previous field (indentation kept).
    """
    h = Header(path)
    text = path.read_text()
    m = re.match(r"\s*/\*\*(.*?)\*/", text, re.S)
    if not m:
        h.errors.append("missing leading /** ... */ documentation block")
        return h
    current = None
    for raw in m.group(1).splitlines():
        line = re.sub(r"^\s*\* ?", "", raw).rstrip()
        fm = FIELD_RE.match(line)
        if fm and fm.group(1) in REQUIRED_FIELDS + OPTIONAL_FIELDS:
            current = fm.group(1)
            if current in h.fields:
                h.errors.append(f"field '{current}' appears twice")
            h.fields[current] = fm.group(2)
        elif current is not None:
            h.fields[current] += "\n" + line
        elif line.strip():
            h.errors.append(f"text before first field: {line.strip()!r}")
    for k in h.fields:
        h.fields[k] = h.fields[k].strip("\n")
    for k in REQUIRED_FIELDS:
        if not h.fields.get(k, "").strip():
            h.errors.append(f"missing required field '{k}'")
    return h


# --------------------------------------------------------------------------- tests


@dataclass
class TestInfo:
    path: Path
    kind: str  # "stress" or "lc"
    problem: str | None = None  # Library Checker problem id for kind == "lc"

    @property
    def name(self) -> str:
        return rel(self.path)


def classify_test(path: Path) -> TestInfo:
    """Test kind from the file name: <name>.stress.cpp or <name>.<problem>.lc.cpp."""
    parts = path.name.split(".")
    if len(parts) >= 3 and parts[-2] == "stress":
        return TestInfo(path, "stress")
    if len(parts) >= 4 and parts[-2] == "lc":
        return TestInfo(path, "lc", parts[-3])
    raise ToolError(
        f"{rel(path)}: test files must be named <name>.stress.cpp or <name>.<problem>.lc.cpp"
    )


def tests_by_lib_file() -> dict[Path, list[Path]]:
    """Map each lib file to the tests that include it directly."""
    out: dict[Path, list[Path]] = {p.resolve(): [] for p in lib_files()}
    for t in test_files():
        for d in direct_deps(t):
            if d in out:
                out[d].append(t)
    return out
