#!/usr/bin/env python3
"""Draws the code metrics of every commit of this fork as an SVG chart.

Usage: python3 Tools/metrics_chart.py OUTPUT.svg

The first point is the upstream state the fork started from. After it come
the commits of the first-parent history up to HEAD; pull requests are squash
merged, so each of these commits is one merged pull request. Each metric gets
its own small chart with an axis from 0, and each step on the x axis is one
commit. Tagged commits are marked with their tag. The colours follow
Docs/design.md, with a light and a dark variant for the theme of the viewer.
"""

from __future__ import annotations

import math
import sys
from collections.abc import Callable
from dataclasses import dataclass
from html import escape

from progress_metrics import Metrics, collect, git

_USAGE = "Usage: python3 Tools/metrics_chart.py OUTPUT.svg"
# Last commit of osslugaru/lugaru before the first commit of this fork
_FORK_POINT = "6a58b62858d9c3c3630abf00bf43075f65a09d38"
_FORK_POINT_LABEL = "upstream"

# Room for the end dot of the last chart
_WIDTH = 4 * 210 + 3 * 40 + 4
_HEIGHT = 256
_PANEL_WIDTH = 210
_PANEL_GAP = 40
_PLOT_TOP = 76
_PLOT_BOTTOM = 210
# Tag labels closer than this move to a second row
_LABEL_GAP = 64

# Light: Rust and a dark grey, because Ember and Ash are too light on white.
_STYLE = """
.label{fill:#5A5650;font:600 11px 'Fira Sans',sans-serif;letter-spacing:.24em}
.value{fill:#040404;font:600 30px 'Fira Sans',sans-serif}
.axis{fill:#5A5650;font:600 10px 'Fira Sans',sans-serif}
.grid{stroke:#040404;stroke-opacity:.15}
.marker{stroke:#5A5650;stroke-dasharray:3 3}
.line{fill:none;stroke:#C8401C;stroke-width:2;stroke-linejoin:round}
.dot{fill:#C8401C}
@media (prefers-color-scheme:dark){
.label,.axis{fill:#8C8880}
.value{fill:#E8E0D4}
.grid{stroke:#E8E0D4}
.marker{stroke:#8C8880}
.line{stroke:#FC683C}
.dot{fill:#FC683C}
}
"""


@dataclass(frozen=True)
class Series:
    label: str
    value: Callable[[Metrics], int]


SERIES = (
    Series("TESTS", lambda m: m.tests),
    Series("EXTERN", lambda m: m.extern),
    Series("NEW, DELETE, MALLOC, FREE", lambda m: m.new + m.delete + m.malloc + m.free),
    Series("CODE LINES", lambda m: m.code_lines),
)


@dataclass(frozen=True)
class Point:
    tag: str | None
    metrics: Metrics


def nice_ceiling(value: int) -> int:
    """Returns the smallest of 1, 2, 5 times a power of ten that is at least value."""
    if value <= 1:
        return 1
    power = 10 ** math.floor(math.log10(value))
    return next(step * power for step in (1, 2, 5, 10) if step * power >= value)


def plot_points(values: list[int], left: float, axis_max: int) -> list[tuple[float, float]]:
    """Maps values to coordinates: one equal step per value, 0 on the bottom line."""
    steps = max(len(values) - 1, 1)
    height = _PLOT_BOTTOM - _PLOT_TOP
    return [
        (left + _PANEL_WIDTH * i / steps, _PLOT_BOTTOM - height * value / axis_max) for i, value in enumerate(values)
    ]


def label_rows(xs: list[float]) -> list[int]:
    """Puts each tag label in the first of two rows where it keeps _LABEL_GAP to the label before it."""
    last: list[float | None] = [None, None]
    rows = []
    for x in xs:
        row = next((r for r, prev in enumerate(last) if prev is None or x - prev >= _LABEL_GAP), 1)
        last[row] = x
        rows.append(row)
    return rows


def _number(value: int) -> str:
    return f"{value:,}"


def _panel(series: Series, points: list[Point], left: float) -> str:
    values = [series.value(p.metrics) for p in points]
    axis_max = nice_ceiling(max(values))
    coords = plot_points(values, left, axis_max)
    right = left + _PANEL_WIDTH
    parts = [
        f'<text class="label" x="{left}" y="16">{escape(series.label)}</text>',
        f'<text class="value" x="{left}" y="54">{_number(values[-1])}</text>',
        f'<line class="grid" x1="{left}" y1="{_PLOT_TOP}" x2="{right}" y2="{_PLOT_TOP}"/>',
        f'<line class="grid" x1="{left}" y1="{_PLOT_BOTTOM}" x2="{right}" y2="{_PLOT_BOTTOM}"/>',
        f'<text class="axis" x="{right}" y="{_PLOT_TOP - 5}" text-anchor="end">{_number(axis_max)}</text>',
        f'<text class="axis" x="{right}" y="{_PLOT_BOTTOM + 13}" text-anchor="end">0</text>',
    ]
    tagged = [(x, point.tag) for (x, _), point in zip(coords, points, strict=True) if point.tag is not None]
    for (x, tag), row in zip(tagged, label_rows([x for x, _ in tagged]), strict=True):
        anchor = "start" if x == left else "end" if x == right else "middle"
        y = _PLOT_BOTTOM + 28 + 13 * row
        parts.append(f'<line class="marker" x1="{x:.1f}" y1="{_PLOT_TOP}" x2="{x:.1f}" y2="{_PLOT_BOTTOM}"/>')
        parts.append(f'<text class="axis" x="{x:.1f}" y="{y}" text-anchor="{anchor}">{escape(tag)}</text>')
    polyline = " ".join(f"{x:.1f},{y:.1f}" for x, y in coords)
    parts.append(f'<polyline class="line" points="{polyline}"/>')
    last_x, last_y = coords[-1]
    parts.append(f'<circle class="dot" cx="{last_x:.1f}" cy="{last_y:.1f}" r="3"/>')
    return "\n".join(parts)


def chart(points: list[Point]) -> str:
    panels = "\n".join(
        _panel(series, points, i * (_PANEL_WIDTH + _PANEL_GAP)) for i, series in enumerate(SERIES)
    )
    return (
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {_WIDTH} {_HEIGHT}" '
        f'width="{_WIDTH}" height="{_HEIGHT}" role="img">\n'
        "<title>Code metrics of every merge on master since the fork</title>\n"
        f"<style>{_STYLE}</style>\n{panels}\n</svg>\n"
    )


def _tags() -> dict[str, str]:
    """Maps commit hashes to tag names; annotated tags are resolved to their commit."""
    commit = "%(if)%(*objectname)%(then)%(*objectname)%(else)%(objectname)%(end)"
    out = git("for-each-ref", "refs/tags", f"--format={commit} %(refname:short)")
    return dict(line.split(" ", 1) for line in out.decode().splitlines())


def history() -> list[Point]:
    commits = git("rev-list", "--first-parent", "--reverse", f"{_FORK_POINT}..HEAD").decode().split()
    tags = _tags()
    start = Point(_FORK_POINT_LABEL, collect(_FORK_POINT))
    return [start, *(Point(tags.get(commit), collect(commit)) for commit in commits)]


def main(argv: list[str]) -> int:
    if len(argv) != 1:
        print(_USAGE, file=sys.stderr)
        return 2
    with open(argv[0], "w", encoding="utf-8", newline="\n") as svg:
        svg.write(chart(history()))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
