import unittest

from fuzz.report import skeleton


class SkeletonTest(unittest.TestCase):
    def test_words_are_abstracted(self):
        self.assertEqual(skeleton("echo '' hello\n"), "echo '' w")
        self.assertEqual(skeleton("echo \"$FZ_Q\" > o1\n"), "echo \"$V\" > w")
        self.assertEqual(skeleton("exit 42\n"), "exit n")

    def test_heredoc_body_not_in_skeleton(self):
        self.assertEqual(skeleton("cat << E\nanything\nE\n"), "cat << w")


if __name__ == "__main__":
    unittest.main()


class SanitizerSignatureTest(unittest.TestCase):
    def test_ubsan_report_with_relative_path(self):
        from fuzz.runner import sanitizer_signature
        text = "ft_atoi.c:35:19: runtime error: signed integer overflow\n"
        self.assertEqual(sanitizer_signature(text),
                         "ubsan ft_atoi.c:35 signed integer overflow")
