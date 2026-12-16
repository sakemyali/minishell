import unittest

from fuzz.gen import generate, render, render_line
from fuzz.minimize import candidates, minimize


def has_line(case, text):
    return any(text in render_line(line) for line in case)


class MinimizeTest(unittest.TestCase):
    def find(self, pred, limit=3000):
        for i in range(limit):
            case = generate("13:%d" % i)
            if pred(case):
                return case
        self.fail("no case found")

    def test_shrinks_to_single_operator(self):
        pred = lambda c: "||" in render(c)
        case = self.find(lambda c: pred(c) and len(render(c)) > 40)
        small, _ = minimize(case, pred)
        self.assertEqual(render(small), "||\n")

    def test_result_is_one_minimal(self):
        pred = lambda c: "exit" in render(c) and "|" in render(c)
        case = self.find(pred)
        small, tries = minimize(case, pred, budget=5000)
        self.assertTrue(pred(small))
        for cand in candidates(small):
            if cand and all(line["toks"] for line in cand):
                self.assertFalse(pred(cand), render(cand))

    def test_keeps_heredoc_body_with_its_operator(self):
        pred = lambda c: "<<" in render(c)
        case = self.find(lambda c: pred(c) and len(c) > 1)
        small, _ = minimize(case, pred)
        self.assertEqual(len(small), 1)
        heredocs = [t for t in small[0]["toks"] if "body" in t]
        self.assertEqual(len(heredocs), 1)
        self.assertEqual(len(heredocs[0]["body"]), 1)

    def test_budget_is_respected(self):
        calls = []
        pred = lambda c: calls.append(1) or True
        minimize(generate("13:1"), pred, budget=5)
        self.assertLessEqual(len(calls), 5)

    def test_never_returns_a_passing_case(self):
        pred = lambda c: has_line(c, "echo")
        case = self.find(pred)
        small, _ = minimize(case, pred)
        self.assertTrue(pred(small))


if __name__ == "__main__":
    unittest.main()
