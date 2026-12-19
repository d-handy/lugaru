#!/usr/bin/env python3
"""Prints code metrics of git refs as a Markdown table, one row per ref.

Usage: python3 Tools/progress_metrics.py REF [REF ...]

Files are read with git, so the working tree is not touched; a file that is
the same in several refs is read once. Counted are C and C++ files (.c, .cpp,
.h, .hpp) in Source/ without Source/Thirdparty/. Comments and string and
character literals are removed before counting; a code line is a line with
anything left on it.

- extern: lines that start with extern, without extern "C"
- new: every new expression, also those wrapped in a smart pointer
- delete: delete expressions, without deleted functions (= delete)
- malloc: calls of malloc, calloc and realloc
- free: calls of free
- tests: TEST, TEST_F and TEST_P in Tests/
"""

from __future__ import annotations

import functools
import re
import subprocess
import sys
from dataclasses import dataclass, field
from pathlib import Path, PurePosixPath

_REPO = Path(__file__).resolve().parent.parent
_USAGE = "Usage: python3 Tools/progress_metrics.py REF [REF ...]"
_SOURCE_SUFFIXES = frozenset({".c", ".cpp", ".h", ".hpp"})
_TRACKED_FILES = ("Person.cpp", "GameTick.cpp")

_EXTERN = re.compile(r'^\s*extern\b(?!\s*"")', re.MULTILINE)
_NEW = re.compile(r"\bnew\b")
_DELETE = re.compile(r"(?<!=)(?<!=\s)\bdelete\b")
_MALLOC = re.compile(r"\b(?:malloc|calloc|realloc)\s*\(")
_FREE = re.compile(r"(?<![.>:\w])free\s*\(")
_TEST = re.compile(r"^\s*TEST(?:_F|_P)?\s*\(", re.MULTILINE)


def strip_comments_and_strings(code: str) -> str:
    """Removes comments and empties string and character literals.

    Newlines are kept, also those inside block comments, so line numbers stay
    the same. Literals stay as "" or '' to keep the code around them valid.
    Raw strings and line continuations in comments are not handled; the code
    has none.
    """
    out: list[str] = []
    i = 0
    n = len(code)
    while i < n:
        c = code[i]
        if code.startswith("//", i):
            end = code.find("\n", i)
            i = n if end == -1 else end
        elif code.startswith("/*", i):
            end = code.find("*/", i + 2)
            stop = n if end == -1 else end + 2
            out.append("\n" * code.count("\n", i, stop))
            i = stop
        elif c in "\"'":
            j = i + 1
            while j < n and code[j] != c and code[j] != "\n":
                j += 2 if code[j] == "\\" else 1
            out.append(c + c)
            # An unterminated literal ends at the newline, which is kept.
            i = j if j < n and code[j] == "\n" else j + 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


def count_code_lines(stripped: str) -> int:
    return sum(1 for line in stripped.splitlines() if line.strip())


def _no_tracked_lines() -> dict[str, int | None]:
    return {name: None for name in _TRACKED_FILES}


@dataclass
class Metrics:
    code_lines: int = 0
    tracked_lines: dict[str, int | None] = field(default_factory=_no_tracked_lines)
    extern: int = 0
    new: int = 0
    delete: int = 0
    malloc: int = 0
    free: int = 0
    tests: int = 0


def add_source(metrics: Metrics, stripped: str) -> None:
    metrics.code_lines += count_code_lines(stripped)
    metrics.extern += len(_EXTERN.findall(stripped))
    metrics.new += len(_NEW.findall(stripped))
    metrics.delete += len(_DELETE.findall(stripped))
    metrics.malloc += len(_MALLOC.findall(stripped))
    metrics.free += len(_FREE.findall(stripped))


def count_tests(stripped: str) -> int:
    return len(_TEST.findall(stripped))


def git(*args: str) -> bytes:
    """Runs git in the repository and returns its output."""
    return subprocess.run(["git", *args], cwd=_REPO, check=True, capture_output=True).stdout


@functools.cache
def _stripped_blob(blob: str) -> str:
    # git stores a file by the hash of its content, so a file that did not
    # change between two refs has the same hash and is read only once.
    # Some original sources are not UTF-8; the counted tokens are ASCII.
    return strip_comments_and_strings(git("cat-file", "blob", blob).decode("utf-8", errors="replace"))


def collect(ref: str) -> Metrics:
    metrics = Metrics()
    for entry in git("ls-tree", "-r", ref).decode().splitlines():
        info, path = entry.split("\t", 1)
        _mode, kind, blob = info.split()
        p = PurePosixPath(path)
        if kind != "blob" or p.suffix not in _SOURCE_SUFFIXES:
            continue
        if p.parts[0] == "Source" and p.parts[1] != "Thirdparty":
            stripped = _stripped_blob(blob)
            add_source(metrics, stripped)
            if p.name in metrics.tracked_lines:
                metrics.tracked_lines[p.name] = count_code_lines(stripped)
        elif p.parts[0] == "Tests":
            metrics.tests += count_tests(_stripped_blob(blob))
    return metrics


def table(rows: list[tuple[str, Metrics]]) -> str:
    header = ["Version", "Code lines", *_TRACKED_FILES, "extern", "new", "delete", "malloc", "free", "Tests"]
    lines = ["| " + " | ".join(header) + " |", "|" + "|".join("---" for _ in header) + "|"]
    for ref, m in rows:
        cells = [
            ref,
            str(m.code_lines),
            *("–" if (count := m.tracked_lines[name]) is None else str(count) for name in _TRACKED_FILES),
            str(m.extern),
            str(m.new),
            str(m.delete),
            str(m.malloc),
            str(m.free),
            str(m.tests),
        ]
        lines.append("| " + " | ".join(cells) + " |")
    return "\n".join(lines)


def main(argv: list[str]) -> int:
    if not argv:
        print(_USAGE, file=sys.stderr)
        return 2
    print(table([(ref, collect(ref)) for ref in argv]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
