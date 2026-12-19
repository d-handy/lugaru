"""Tests for metrics_chart.py. Run with: python3 -m unittest discover -s Tools"""

from __future__ import annotations

import unittest
import xml.dom.minidom

from metrics_chart import Point, chart, label_rows, nice_ceiling, plot_points
from progress_metrics import Metrics


class NiceCeilingTest(unittest.TestCase):
    def test_rounds_up_to_one_two_or_five_times_a_power_of_ten(self) -> None:
        cases = {0: 1, 1: 1, 3: 5, 43: 50, 76: 100, 100: 100, 528: 1000, 1500: 2000, 32238: 50000}
        for value, expected in cases.items():
            with self.subTest(value=value):
                self.assertEqual(nice_ceiling(value), expected)


class PlotPointsTest(unittest.TestCase):
    def test_equal_steps_and_zero_on_the_bottom_line(self) -> None:
        coords = plot_points([0, 50, 100], left=10, axis_max=100)
        self.assertEqual([x for x, _ in coords], [10, 115, 220])
        self.assertEqual([y for _, y in coords], [210, 143, 76])

    def test_axis_starts_at_zero_not_at_the_smallest_value(self) -> None:
        coords = plot_points([527, 528], left=0, axis_max=1000)
        self.assertAlmostEqual(coords[0][1], 210 - 134 * 0.527)
        self.assertAlmostEqual(coords[0][1] - coords[1][1], 0.134)

    def test_single_value_starts_at_the_left(self) -> None:
        self.assertEqual(plot_points([7], left=0, axis_max=10)[0][0], 0)


class LabelRowsTest(unittest.TestCase):
    def test_close_labels_alternate_rows(self) -> None:
        self.assertEqual(label_rows([0, 39, 150, 170, 180]), [0, 1, 0, 1, 1])


class ChartTest(unittest.TestCase):
    def test_is_valid_svg_with_four_charts_and_escaped_tags(self) -> None:
        points = [Point("upstream", Metrics(code_lines=100)), Point(None, Metrics(tests=3)), Point("v<1>", Metrics())]
        svg = chart(points)
        document = xml.dom.minidom.parseString(svg)
        self.assertEqual(len(document.getElementsByTagName("polyline")), 4)
        self.assertIn("v&lt;1&gt;", svg)
        self.assertEqual(svg.count(">upstream<"), 4)


if __name__ == "__main__":
    unittest.main()
