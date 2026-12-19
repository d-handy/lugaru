"""Tests for progress_metrics.py. Run with: python3 -m unittest discover -s Tools"""

from __future__ import annotations

import unittest

from progress_metrics import Metrics, add_source, count_code_lines, count_tests, strip_comments_and_strings


def _metrics(code: str) -> Metrics:
    metrics = Metrics()
    add_source(metrics, strip_comments_and_strings(code))
    return metrics


class StripTest(unittest.TestCase):
    def test_removes_line_comment(self) -> None:
        self.assertEqual(strip_comments_and_strings("int a; // new game\n"), "int a; \n")

    def test_block_comment_keeps_its_newlines(self) -> None:
        self.assertEqual(strip_comments_and_strings("a /* one\ntwo\n*/ b"), "a \n\n b")

    def test_empties_string_with_comment_marker_and_escaped_quote(self) -> None:
        self.assertEqual(strip_comments_and_strings('f("// \\" new"); g();'), 'f(""); g();')

    def test_empties_character_literals(self) -> None:
        self.assertEqual(strip_comments_and_strings("c == '\"' || c == '\\''"), "c == '' || c == ''")

    def test_unterminated_literal_keeps_the_newline(self) -> None:
        self.assertEqual(strip_comments_and_strings("#error don't\nint a;"), "#error don''\nint a;")


class CodeLinesTest(unittest.TestCase):
    def test_skips_blank_and_comment_lines(self) -> None:
        code = "int a;\n\n// comment\n/* block\n   comment */\nint b; // trailing\n"
        self.assertEqual(count_code_lines(strip_comments_and_strings(code)), 2)


class TokenTest(unittest.TestCase):
    def test_extern_without_extern_c(self) -> None:
        self.assertEqual(_metrics('extern int a;\n  extern bool b;\nextern "C" {\n}\nint externs;\n').extern, 2)

    def test_new_also_inside_smart_pointer(self) -> None:
        self.assertEqual(_metrics("p = new A();\ns.reset(new B[3]);\nauto renew = 1;\n").new, 2)

    def test_delete_without_deleted_functions(self) -> None:
        code = "delete p;\ndelete[] q;\nA(const A&) = delete;\nA& operator=(A&&)=delete;\n"
        self.assertEqual(_metrics(code).delete, 2)

    def test_malloc_family_and_free(self) -> None:
        code = (
            "p = malloc(4);\nq = calloc(1, 4);\nr = realloc (p, 8);\nfree(q);\n"
            "obj.free(); pool->free(); Pool::free();\n"
        )
        metrics = _metrics(code)
        self.assertEqual(metrics.malloc, 3)
        self.assertEqual(metrics.free, 1)

    def test_ignores_tokens_in_comments_and_strings(self) -> None:
        metrics = _metrics('// new game\nputs("delete free(x) malloc(1)");\n/* extern int a; */\n')
        self.assertEqual((metrics.new, metrics.delete, metrics.malloc, metrics.free, metrics.extern), (0, 0, 0, 0, 0))


class TestCountTest(unittest.TestCase):
    def test_counts_test_macros(self) -> None:
        code = "TEST(A, b) {}\nTEST_F(Fixture, c) {}\nTEST_P(Param, d) {}\n// TEST(A, e) {}\nMY_TEST(A, f)\n"
        self.assertEqual(count_tests(strip_comments_and_strings(code)), 3)


if __name__ == "__main__":
    unittest.main()
