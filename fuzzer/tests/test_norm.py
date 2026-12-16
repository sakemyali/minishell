import unittest

from fuzz.norm import normalise_minishell, normalise_listings, normalise_stderr


class PromptTest(unittest.TestCase):
    def test_strips_echo_and_eof_message(self):
        script = "echo hi\necho -n ab\n"
        out = "minishell$ echo hi\nhi\nminishell$ echo -n ab\nabminishell$ exit\n"
        self.assertEqual(normalise_minishell(out, script), "hi\nab")

    def test_strips_heredoc_echo(self):
        script = "cat << E\nbody\nE\n"
        out = "minishell$ cat << E\n> body\n> E\nbody\nminishell$ exit\n"
        self.assertEqual(normalise_minishell(out, script), "body\n")

    def test_heredoc_cut_by_end_of_input(self):
        script = "cat << a\nEOF\n"
        out = "minishell$ cat << a\n> EOF\n> EOF\nminishell$ exit\n"
        self.assertEqual(normalise_minishell(out, script), "EOF\n")

    def test_wc_padding_is_collapsed(self):
        self.assertEqual(normalise_listings("      1       1       4\nx  1\n"),
                         normalise_listings("1 1 4\nx  1\n"))
        self.assertNotEqual(normalise_listings("x  1\n"), normalise_listings("x 1\n"))

    def test_closed_heredoc_keeps_prompt_like_output(self):
        script = "echo << x1 \">\" a\nx1\n"
        out = "minishell$ echo << x1 \">\" a\n> x1\n> a\nminishell$ exit\n"
        self.assertEqual(normalise_minishell(out, script), "> a\n")

    def test_heredoc_prompt_only_after_heredoc_line(self):
        script = "echo '> b'\nb\n"
        out = "minishell$ echo '> b'\n> b\nminishell$ b\nminishell$ exit\n"
        self.assertEqual(normalise_minishell(out, script), "> b\n")

    def test_keeps_output_after_exit(self):
        script = "echo a\nexit 3\necho never\n"
        out = "minishell$ echo a\na\nminishell$ exit 3\n"
        self.assertEqual(normalise_minishell(out, script), "a\n")

    def test_keeps_text_that_only_looks_like_a_prompt(self):
        script = "echo x\n"
        out = "minishell$ echo x\nminishell$ \nminishell$ exit\n"
        self.assertEqual(normalise_minishell(out, script), "minishell$ \n")


class ListingTest(unittest.TestCase):
    def test_sorts_runs_and_drops_bash_only_names(self):
        bash = "declare -x A=\"1\"\ndeclare -x OLDPWD\ndeclare -x SHLVL=\"1\"\ndeclare -x Z=\"2\"\n"
        mini = "declare -x Z=\"2\"\ndeclare -x A=\"1\"\n"
        self.assertEqual(normalise_listings(bash), normalise_listings(mini))

    def test_does_not_touch_other_lines(self):
        out = "b\na\nX=1\nW=2\nz\n"
        self.assertEqual(normalise_listings(out), "b\na\nW=2\nX=1\nz\n")

    def test_value_differences_survive(self):
        self.assertNotEqual(normalise_listings("declare -x Q=\"a\\\"b\"\n"),
                            normalise_listings("declare -x Q=\"a\"b\"\n"))


class StderrTest(unittest.TestCase):
    def test_shell_names(self):
        self.assertEqual(normalise_stderr("bash: line 3: nope: command not found\n", "bash"),
                         "nope: command not found\n")
        self.assertEqual(normalise_stderr("minishell: syntax error\n", "minishell"),
                         "syntax error\n")


if __name__ == "__main__":
    unittest.main()
