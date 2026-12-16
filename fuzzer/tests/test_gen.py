import unittest

from fuzz.gen import generate, render, render_line
from fuzz.lex import command_lines, script_out_of_scope, heredoc_ends


class GeneratorTest(unittest.TestCase):
    def test_same_id_same_case(self):
        for i in range(50):
            case_id = "7:%d" % i
            self.assertEqual(render(generate(case_id)), render(generate(case_id)))

    def test_different_ids_differ(self):
        scripts = {render(generate("7:%d" % i)) for i in range(200)}
        self.assertGreater(len(scripts), 190)

    def test_heredoc_bodies_follow_their_line(self):
        for i in range(500):
            case = generate("3:%d" % i)
            if any(line.get("malformed") for line in case):
                continue
            self.assertEqual(command_lines(render(case)),
                             [render_line(line) for line in case])
            for line in case:
                for t in line["toks"]:
                    self.assertEqual(t["t"] == "op" and t["v"] == "<<", "body" in t)

    def test_unquoted_heredoc_bodies_expand(self):
        found = 0
        for i in range(500):
            for line in generate("3:%d" % i):
                for j, t in enumerate(line["toks"]):
                    if t["t"] == "op" and t["v"] == "<<" and not line.get("malformed"):
                        lim = line["toks"][j + 1].get("p", [["op"]])
                        if lim[0][0] == "lit" and any("$" in b for b in t["body"]):
                            found += 1
        self.assertGreater(found, 50)

    def test_new_exports_are_listed(self):
        scripts = [render(generate("3:%d" % i)) for i in range(2000)]
        both = [s for s in scripts
                if "export FZ_N" in s and "| grep FZ | sort" in s]
        self.assertGreater(len(both), 50)

    def test_lone_dollar_only_ends_a_word(self):
        for i in range(2000):
            for line in generate("5:%d" % i):
                for t in line["toks"]:
                    if t["t"] == "word":
                        self.assertNotIn(["lit", "$"], t["p"][:-1])

    def test_stdin_readers_get_input(self):
        readers = {"cat", "wc", "grep", "head", "tr", "sort"}
        for i in range(2000):
            for line in generate("9:%d" % i):
                toks = line["toks"]
                if line.get("malformed") or not toks or toks[0]["t"] != "word":
                    continue
                first = render_first(toks)
                if first[0] not in readers:
                    continue
                stage = stage_tokens(toks)
                has_input = any(t["t"] == "op" and t["v"] in ("<", "<<") for t in stage)
                words = [t for t in stage if t["t"] == "word"]
                self.assertTrue(has_input or len(words) > len_fixed(first[0]),
                                render_first(stage))

    def test_most_cases_are_in_scope(self):
        scripts = [render(generate("11:%d" % i)) for i in range(1000)]
        out = sum(1 for s in scripts if script_out_of_scope(s))
        self.assertLess(out, 250)


def stage_tokens(toks):
    stage = []
    for t in toks:
        if t["t"] == "op" and t["v"] == "|":
            break
        stage.append(t)
    return stage


def render_first(toks):
    from fuzz.gen import render_tok
    return [render_tok(t) for t in toks]


def len_fixed(name):
    return {"cat": 1, "wc": 2, "grep": 2, "head": 3, "tr": 3, "sort": 1}[name]


class LexTest(unittest.TestCase):
    def test_out_of_scope(self):
        self.assertTrue(script_out_of_scope("ls || wc\n"))
        self.assertTrue(script_out_of_scope("echo \"abc\n"))
        self.assertTrue(script_out_of_scope("A=1 echo\n"))
        self.assertIsNone(script_out_of_scope("echo \"$FZ_A\" > o1 | cat\n"))
        self.assertIsNone(script_out_of_scope("echo ${FZ_A} $?\n"))
        self.assertTrue(script_out_of_scope("env a\n"))
        self.assertTrue(script_out_of_scope("echo a |\n"))
        self.assertTrue(script_out_of_scope("pwd > o1 | echo > 'o1'\n"))
        self.assertTrue(script_out_of_scope("cat o1 | echo > o1\n"))
        self.assertTrue(script_out_of_scope("grep a\n"))
        self.assertTrue(script_out_of_scope("ls | echo > o1\n"))
        self.assertTrue(script_out_of_scope("echo $'a'\n"))
        self.assertIsNone(script_out_of_scope("echo '$'\"$FZ_A\" 'a$\"b'\n"))
        self.assertTrue(script_out_of_scope("head -n 1 | cat\n"))
        self.assertIsNone(script_out_of_scope("head -n 1 in.txt | cat\n"))
        self.assertIsNone(script_out_of_scope("tr a b < in.txt\n"))
        self.assertIsNone(script_out_of_scope("echo a | cat > o1\n"))
        self.assertTrue(script_out_of_scope("pwd \"-n\"\n"))
        self.assertTrue(script_out_of_scope("a | .\n"))
        self.assertTrue(script_out_of_scope("% >> a\n"))
        self.assertIsNone(script_out_of_scope("env | grep FZ\n"))
        self.assertIsNone(script_out_of_scope("echo -n a\n"))

    def test_heredoc_body_is_not_a_command_line(self):
        script = "cat << 'E'\nx'y\nE\necho a\n"
        self.assertEqual(command_lines(script), ["cat << 'E'", "echo a"])
        self.assertIsNone(script_out_of_scope(script))
        self.assertEqual(heredoc_ends("cat << \"E\" << x1"), ["E", "x1"])


if __name__ == "__main__":
    unittest.main()
