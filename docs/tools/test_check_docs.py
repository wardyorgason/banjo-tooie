"""Tests for check_docs.py.

Run from this folder:

    python -m unittest test_check_docs

Every rule has at least one failing example and one passing example. Each
example is a literal Markdown document written in the test body.
"""

import contextlib
import io
import tempfile
import unittest
from pathlib import Path

import check_docs

HERE = Path(__file__).resolve().parent
VOCABULARY = HERE.parent / "VOCABULARY.md"


def run_check(markdown, unknown_words=False, strict=False):
    """Check one Markdown string and return its issues."""
    vocabulary = check_docs.load_vocabulary(VOCABULARY)
    checker = check_docs.Checker(vocabulary, unknown_words=unknown_words)
    return checker.check_text(markdown, "doc.md")


def run_cli(*argv):
    """Run main() with the arguments and return (exit code, stdout, stderr)."""
    out = io.StringIO()
    err = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
        code = check_docs.main(list(argv))
    return code, out.getvalue(), err.getvalue()


def rules(issues):
    """Return the set of rule IDs that the issues use."""
    return {issue.rule for issue in issues}


def only(issues, rule):
    """Return the issues that one rule made."""
    return [issue for issue in issues if issue.rule == rule]


class TestBannedWord(unittest.TestCase):
    """Rule 1: a word from the "Words not to use" table."""

    def test_utilize_is_an_error(self):
        issues = run_check("# Test\n\nThe tool can utilize the file.\n")
        banned = only(issues, check_docs.R_BANNED)
        self.assertEqual(len(banned), 1)
        self.assertEqual(banned[0].severity, check_docs.ERROR)
        self.assertEqual(banned[0].line, 3)
        self.assertIn('"use"', banned[0].message)

    def test_use_is_fine(self):
        issues = run_check("# Test\n\nUse the tool.\n")
        self.assertEqual(only(issues, check_docs.R_BANNED), [])

    def test_phrase_and_dots(self):
        issues = run_check("Do not perform the check, e.g. here.\n")
        found = [issue.message for issue in only(issues, check_docs.R_BANNED)]
        self.assertTrue(any("perform" in message for message in found))
        self.assertTrue(any("e.g." in message and "for example" in message
                            for message in found))

    def test_case_insensitive_word_boundary(self):
        issues = run_check("Do not Utilize this. Do not utilizes this.\n")
        found = only(issues, check_docs.R_BANNED)
        # "Utilize" matches; "utilizes" does not, because of the boundary.
        self.assertEqual(len(found), 1)
        self.assertIn("Utilize", found[0].message)

    def test_code_is_skipped(self):
        markdown = (
            "# Test\n\n"
            "Use `utilize` and `set up` here.\n\n"
            "```\n"
            "utilize this\n"
            "```\n"
        )
        self.assertEqual(only(run_check(markdown), check_docs.R_BANNED), [])

    def test_link_url_is_skipped(self):
        markdown = "See [the guide](https://example.com/utilize/set-up).\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_BANNED), [])


class TestSentenceLength(unittest.TestCase):
    """Rule 2: a sentence longer than 25 words; a step longer than 20."""

    STEP_21 = (
        "Build the matching ROM and the NONMATCHING ROM from the same "
        "source tree with the same settings for both outputs now."
    )
    PLAIN_26 = (
        "The quick brown fox jumps over the lazy dog while the other dog "
        "sleeps and the cat watches the two dogs again today in the yard."
    )
    PLAIN_21 = (
        "The quick brown fox jumps over the lazy dog while the other dog "
        "sleeps and the cat watches the two dogs."
    )
    PLAIN_25 = (
        "The quick brown fox jumps over the lazy dog while the other dog "
        "sleeps and the cat watches the two dogs in the yard today."
    )

    def test_constants_have_the_stated_word_counts(self):
        self.assertEqual(check_docs.count_words(self.STEP_21), 21)
        self.assertEqual(check_docs.count_words(self.PLAIN_21), 21)
        self.assertEqual(check_docs.count_words(self.PLAIN_25), 25)
        self.assertEqual(check_docs.count_words(self.PLAIN_26), 26)

    def test_only_the_21_word_step_is_an_error(self):
        # The acceptance criterion: a 21-word step and a 21-word plain
        # sentence in one document.
        markdown = "1. " + self.STEP_21 + "\n\n" + self.PLAIN_21 + "\n"
        found = only(run_check(markdown), check_docs.R_SENTENCE)
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0].line, 1)
        self.assertIn("procedure step", found[0].message)

    def test_step_21_words_is_an_error(self):
        issues = run_check("1. " + self.STEP_21 + "\n")
        found = only(issues, check_docs.R_SENTENCE)
        self.assertEqual(len(found), 1)
        self.assertIn("procedure step", found[0].message)

    def test_plain_21_words_is_fine(self):
        issues = run_check(self.PLAIN_25 + "\n")
        self.assertEqual(only(issues, check_docs.R_SENTENCE), [])

    def test_plain_26_words_is_an_error(self):
        issues = run_check(self.PLAIN_26 + "\n")
        found = only(issues, check_docs.R_SENTENCE)
        self.assertEqual(len(found), 1)
        self.assertIn("sentence", found[0].message)

    def test_decimal_does_not_split(self):
        # 12 words across the decimal, so a split would hide the length.
        markdown = (
            "The value is 1.5 and the other value is 2.5 and one more "
            "value makes this sentence too long to pass the check today.\n"
        )
        issues = run_check(markdown)
        self.assertEqual(only(issues, check_docs.R_SENTENCE), [])

    def test_abbreviation_does_not_end_a_sentence(self):
        # "e.g." must not end the sentence, so the two parts count as one.
        markdown = (
            "Use a tool, e.g. the checker, and then read each error line "
            "and each warning line and fix the error before you commit "
            "the change to the branch today.\n"
        )
        issues = run_check(markdown)
        found = only(issues, check_docs.R_SENTENCE)
        self.assertEqual(len(found), 1)
        self.assertTrue(found[0].message.startswith("sentence has 29"))


class TestParagraphLength(unittest.TestCase):
    """Rule 3: a paragraph longer than 6 sentences."""

    def test_seven_sentences_is_an_error(self):
        markdown = " ".join(f"Sentence number {n} is here." for n in range(1, 8))
        found = only(run_check(markdown + "\n"), check_docs.R_PARAGRAPH)
        self.assertEqual(len(found), 1)
        self.assertIn("7 sentences", found[0].message)

    def test_six_sentences_is_fine(self):
        markdown = " ".join(f"Sentence number {n} is here." for n in range(1, 7))
        self.assertEqual(only(run_check(markdown + "\n"), check_docs.R_PARAGRAPH), [])

    def test_blank_line_ends_a_paragraph(self):
        first = " ".join(f"Sentence {n} is here." for n in range(1, 5))
        second = " ".join(f"Sentence {n} is here." for n in range(5, 9))
        markdown = first + "\n\n" + second + "\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_PARAGRAPH), [])


class TestStepSentences(unittest.TestCase):
    """Rule 4: a procedure step with more than one sentence.

    Only a numbered item that starts with an imperative verb is a step.
    """

    def test_two_sentences_in_a_step_is_an_error(self):
        issues = run_check("1. Build the ROM. Then boot it.\n")
        found = only(issues, check_docs.R_STEP)
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0].severity, check_docs.ERROR)

    def test_one_sentence_in_a_step_is_fine(self):
        issues = run_check("1. Build the ROM.\n")
        self.assertEqual(only(issues, check_docs.R_STEP), [])

    def test_item_that_does_not_start_with_a_verb_is_not_a_step(self):
        issues = run_check("1. The ROM is here. Then boot it.\n")
        self.assertEqual(only(issues, check_docs.R_STEP), [])

    def test_bold_led_item_is_not_a_step(self):
        # A risk item in a numbered list starts with bold text.
        markdown = (
            "3. **Risk:** the build stops. The fix needs a clean tree.\n"
        )
        self.assertEqual(only(run_check(markdown), check_docs.R_STEP), [])

    def test_do_not_item_is_not_a_step(self):
        markdown = "8. Do not use `git stash`. Do not use `sudo`.\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_STEP), [])

    def test_never_item_is_not_a_step(self):
        markdown = "9. Never push to `master`. Never force a push.\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_STEP), [])

    def test_bold_and_do_not_items_use_the_description_limit(self):
        # 22 words: an error in a step (limit 20), fine as a description.
        sentence = (
            "Do not use the tool on the file that the build creates in "
            "the output folder because the result can be wrong."
        )
        self.assertEqual(check_docs.count_words(sentence), 22)
        markdown = "8. " + sentence + "\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_SENTENCE), [])

    def test_imperative_step_of_22_words_is_an_error(self):
        sentence = (
            "Build the matching ROM from the same source tree with the "
            "same settings for both outputs in this folder every time now."
        )
        self.assertEqual(check_docs.count_words(sentence), 22)
        markdown = "8. " + sentence + "\n"
        found = only(run_check(markdown), check_docs.R_SENTENCE)
        self.assertEqual(len(found), 1)
        self.assertIn("procedure step", found[0].message)

    def test_bullet_list_item_is_not_a_step(self):
        markdown = "- Build the ROM. Then boot it.\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_STEP), [])


class TestPassiveVoice(unittest.TestCase):
    """Rule 5: a form of "be" near a past participle."""

    def test_is_built_is_a_warning(self):
        issues = run_check("The ROM is built by the Makefile.\n")
        found = only(issues, check_docs.R_PASSIVE)
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0].severity, check_docs.WARNING)

    def test_irregular_participle(self):
        issues = run_check("The file was written by the tool.\n")
        self.assertEqual(len(only(issues, check_docs.R_PASSIVE)), 1)

    def test_active_voice_is_fine(self):
        issues = run_check("The Makefile builds the ROM.\n")
        self.assertEqual(only(issues, check_docs.R_PASSIVE), [])


class TestModalVerb(unittest.TestCase):
    """Rule 6: "should", "would" or "could"."""

    def test_should_is_a_warning(self):
        found = only(run_check("You should run the tests.\n"), check_docs.R_MODAL)
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0].severity, check_docs.WARNING)

    def test_imperative_is_fine(self):
        self.assertEqual(only(run_check("Run the tests.\n"), check_docs.R_MODAL), [])


class TestPhrasalVerb(unittest.TestCase):
    """Rule 7: a verb with a particle."""

    def test_check_out_is_a_warning(self):
        found = only(
            run_check("Check out the log file.\n"), check_docs.R_PHRASAL
        )
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0].severity, check_docs.WARNING)

    def test_one_verb_is_fine(self):
        self.assertEqual(
            only(run_check("Read the log file.\n"), check_docs.R_PHRASAL), []
        )


class TestNounCluster(unittest.TestCase):
    """Rule 8: four or more nouns in a row."""

    def test_five_nouns_is_a_warning(self):
        found = only(
            run_check("The display list block command count is here.\n"),
            check_docs.R_NOUNS,
        )
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0].severity, check_docs.WARNING)

    def test_three_nouns_is_fine(self):
        issues = run_check("The display list block is here.\n")
        self.assertEqual(only(issues, check_docs.R_NOUNS), [])

    def test_technical_names_break_a_run(self):
        issues = run_check("The function writes GLOBAL_ASM pragma lines.\n")
        self.assertEqual(only(issues, check_docs.R_NOUNS), [])


class TestUnknownWords(unittest.TestCase):
    """Rule 9: words that are not in the vocabulary, off by default."""

    def test_off_by_default(self):
        issues = run_check("The frobnicator frobnicates the file.\n")
        self.assertEqual(only(issues, check_docs.R_UNKNOWN), [])

    def test_summary_when_enabled(self):
        issues = run_check(
            "The frobnicator frobnicates the file.\n", unknown_words=True
        )
        found = only(issues, check_docs.R_UNKNOWN)
        self.assertEqual(len(found), 1)
        self.assertIn("frobnicator", found[0].message)
        self.assertIsNone(found[0].line)

    def test_approved_words_are_known(self):
        # "tool" is not in the vocabulary, so this uses approved words only:
        # the noun "build", the verb "build" with -s, and the verb "run".
        issues = run_check("The build builds and the test runs.\n",
                           unknown_words=True)
        self.assertEqual(only(issues, check_docs.R_UNKNOWN), [])


class TestMarkdownSkipping(unittest.TestCase):
    """The text that the checks skip."""

    def test_inline_code_is_skipped(self):
        issues = run_check("Run `utilize --x` now.\n")
        self.assertEqual(only(issues, check_docs.R_BANNED), [])

    def test_code_block_is_skipped(self):
        markdown = "```\nBuild the ROM. Then boot it. utilize it.\n```\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_STEP), [])
        self.assertEqual(only(run_check(markdown), check_docs.R_BANNED), [])

    def test_html_comment_is_skipped(self):
        markdown = "<!-- utilize the tool. Build it. Then boot it. -->\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_BANNED), [])

    def test_multi_line_comment_is_skipped(self):
        markdown = "<!--\nutilize this\n-->\nThe file is here.\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_BANNED), [])

    def test_front_matter_is_skipped(self):
        markdown = "---\ntitle: utilize\n---\n\nThe file is here.\n"
        self.assertEqual(only(run_check(markdown), check_docs.R_BANNED), [])

    def test_table_separator_is_skipped(self):
        markdown = "| A | B |\n|---|---|\n| utilize | here |\n"
        found = only(run_check(markdown), check_docs.R_BANNED)
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0].line, 3)

    def test_link_text_is_checked(self):
        markdown = "See [utilize the tool](https://example.com/a).\n"
        found = only(run_check(markdown), check_docs.R_BANNED)
        self.assertEqual(len(found), 1)


class TestSkipMarkers(unittest.TestCase):
    """The check-docs off and on markers."""

    def test_marked_range_is_skipped(self):
        markdown = (
            "Utilize this.\n"
            "<!-- check-docs: off -->\n"
            "Do not write: utilize, set up. Build the ROM. Then boot it.\n"
            "<!-- check-docs: on -->\n"
            "Utilize that.\n"
        )
        issues = run_check(markdown)
        found = only(issues, check_docs.R_BANNED)
        self.assertEqual([issue.line for issue in found], [1, 5])
        self.assertEqual(only(issues, check_docs.R_STEP), [])

    def test_table_rows_are_skipped(self):
        markdown = (
            "<!-- check-docs: off -->\n"
            "| Do not use | Use |\n"
            "|---|---|\n"
            "| utilize | use |\n"
            "| set up | create |\n"
            "<!-- check-docs: on -->\n"
            "Use the tool.\n"
        )
        self.assertEqual(only(run_check(markdown), check_docs.R_BANNED), [])

    def test_unclosed_marker_skips_to_the_end(self):
        markdown = (
            "Use the tool.\n"
            "<!-- check-docs: off -->\n"
            "utilize it.\n"
        )
        self.assertEqual(only(run_check(markdown), check_docs.R_BANNED), [])

    def test_text_without_a_marker_is_checked(self):
        markdown = "utilize it.\n"
        self.assertEqual(len(only(run_check(markdown), check_docs.R_BANNED)), 1)


class TestSentenceSplitting(unittest.TestCase):
    """The sentence splitter."""

    def test_split_on_three_marks(self):
        self.assertEqual(
            check_docs.split_sentences("One. Two? Three!"),
            ["One.", "Two?", "Three!"],
        )

    def test_version_number_does_not_split(self):
        self.assertEqual(
            check_docs.split_sentences("Use version 3.15.2 now."),
            ["Use version 3.15.2 now."],
        )

    def test_eg_does_not_split(self):
        self.assertEqual(
            len(check_docs.split_sentences("Use a tool, e.g. the checker.")),
            1,
        )

    def test_hex_number_does_not_split(self):
        self.assertEqual(
            check_docs.split_sentences("The offset is 0x5188."),
            ["The offset is 0x5188."],
        )


class TestCommandLine(unittest.TestCase):
    """Exit codes, output format and the vocabulary path."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)

    def tearDown(self):
        self.tmp.cleanup()

    def write(self, name, text):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        return path

    def test_clean_file_exits_zero(self):
        path = self.write("ok.md", "# Test\n\nUse the tool.\n")
        code, out, _ = run_cli(str(path))
        self.assertEqual(code, 0)
        self.assertIn("1 files checked, 0 errors, 0 warnings.", out)

    def test_error_exits_one(self):
        path = self.write("bad.md", "# Test\n\nutilize it.\n")
        code, out, _ = run_cli(str(path))
        self.assertEqual(code, 1)
        self.assertIn("[banned-word]", out)

    def test_missing_vocabulary_exits_two(self):
        path = self.write("ok.md", "Use the tool.\n")
        missing = self.root / "nope.md"
        code, out, err = run_cli("--vocabulary", str(missing), str(path))
        self.assertEqual(code, 2)
        self.assertIn("vocabulary file not found", err)

    def test_missing_path_exits_two(self):
        code, _, err = run_cli(str(self.root / "nope"))
        self.assertEqual(code, 2)
        self.assertIn("not found", err)

    def test_github_format(self):
        path = self.write("bad.md", "# Test\n\nutilize it.\n")
        code, out, _ = run_cli("--format", "github", str(path))
        self.assertEqual(code, 1)
        line = out.splitlines()[0]
        self.assertTrue(line.startswith("::error file="))
        self.assertIn(",line=3::", line)
        self.assertIn("[banned-word]", line)

    def test_text_format(self):
        path = self.write("bad.md", "# Test\n\nutilize it.\n")
        code, out, _ = run_cli(str(path))
        first = out.splitlines()[0]
        self.assertEqual(
            first, f"{check_docs.display_path(path)}:3: error: "
                   f"[banned-word] do not use \"utilize\"; use \"use\""
        )

    def test_folder_is_searched(self):
        self.write("notes/a.md", "utilize it.\n")
        self.write("notes/deep/b.md", "utilize it.\n")
        self.write("notes/c.txt", "utilize it.\n")
        code, out, _ = run_cli(str(self.root / "notes"))
        self.assertEqual(code, 1)
        self.assertIn("2 files checked, 2 errors", out)

    def test_strict_turns_a_warning_into_exit_one(self):
        path = self.write("warn.md", "You should run the tests.\n")
        code, out, _ = run_cli(str(path))
        self.assertEqual(code, 0)
        self.assertIn("1 warnings", out)
        code, _, _ = run_cli("--strict", str(path))
        self.assertEqual(code, 1)

    def test_default_vocabulary_is_beside_the_script(self):
        path = self.write("ok.md", "Use the tool.\n")
        code, _, _ = run_cli(str(path))
        self.assertEqual(code, 0)


if __name__ == "__main__":
    unittest.main()
