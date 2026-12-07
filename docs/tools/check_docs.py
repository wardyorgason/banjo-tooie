#!/usr/bin/env python3
"""Check Markdown documentation against STYLE.md and VOCABULARY.md.

Usage:
    check_docs.py [--vocabulary PATH] [--strict] [--format text|github]
                  [--unknown-words] PATH...

Each PATH is a file or a folder. A folder is searched recursively for
``*.md`` files. The default vocabulary is ``VOCABULARY.md`` in the parent
folder of this script.

Exit codes:
    0  no errors
    1  errors found (or, with --strict, warnings)
    2  usage error or vocabulary not found

Rules
-----
1  banned-word      a word from VOCABULARY.md "Words not to use"      error
2  sentence-length  a sentence longer than 25 words; a procedure
                    step (a numbered item that starts with an
                    imperative verb) longer than 20 words             error
3  paragraph-length a paragraph longer than 6 sentences               error
4  step-sentences   a procedure step with more than one sentence      error
5  passive-voice    a form of "be" near a past participle             warning
6  modal-verb       "should", "would" or "could"                      warning
7  phrasal-verb     a verb followed by a particle                     warning
8  noun-cluster     4 or more nouns in a row (heuristic)              warning
9  unknown-word     a word that is not in the vocabulary, only with
                    --unknown-words                                   warning

Text between the markers <!-- check-docs: off --> and <!-- check-docs: on -->
is not checked. Headings get rule 1 only. Fenced code blocks, inline code,
link URLs, HTML comments, YAML front matter and table separator rows are
skipped.

Heuristics and guesses are marked in the comments with "GUESS".
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, Optional

# --------------------------------------------------------------------------
# Limits and rule IDs
# --------------------------------------------------------------------------

DESCRIPTION_LIMIT = 25
PROCEDURE_LIMIT = 20
PARAGRAPH_LIMIT = 6

R_BANNED = "banned-word"
R_SENTENCE = "sentence-length"
R_PARAGRAPH = "paragraph-length"
R_STEP = "step-sentences"
R_PASSIVE = "passive-voice"
R_MODAL = "modal-verb"
R_PHRASAL = "phrasal-verb"
R_NOUNS = "noun-cluster"
R_UNKNOWN = "unknown-word"

ERROR = "error"
WARNING = "warning"


@dataclass
class Issue:
    """One finding: where it is, how bad it is, which rule and what to do."""

    path: str
    line: Optional[int]
    severity: str
    rule: str
    message: str


# --------------------------------------------------------------------------
# Small word lists
# --------------------------------------------------------------------------

# Function words that cannot be nouns. Used by the noun-cluster heuristic
# and by the unknown-word check.
FUNCTION_WORDS = {
    # articles
    "a", "an", "the",
    # pronouns
    "i", "you", "he", "she", "it", "we", "they", "me", "him", "her", "us",
    "them", "my", "your", "his", "its", "our", "their", "mine", "yours",
    "ours", "theirs", "myself", "yourself", "itself", "ourselves", "who",
    "whom", "whose", "which", "what", "that", "this", "these", "those",
    "someone", "something", "anyone", "anything", "everyone", "everything",
    "nobody", "nothing", "one", "ones",
    # prepositions
    "of", "to", "in", "on", "at", "by", "for", "with", "from", "into",
    "about", "over", "under", "through", "between", "across", "during",
    "without", "within", "upon", "against", "among", "around", "behind",
    "below", "beneath", "beside", "beyond", "near", "off", "out", "up",
    "down", "per", "than", "as", "like", "inside", "outside", "onto",
    "toward", "towards", "throughout", "despite", "except", "including",
    # conjunctions and connecting words
    "and", "or", "but", "so", "if", "then", "because", "while", "when",
    "until", "before", "after", "both", "each", "every", "all", "some",
    "any", "none", "no", "yes", "not", "nor", "whether", "although",
    "though", "since", "unless", "whereas", "yet", "either", "neither",
    # auxiliaries and verb forms of "be" and "have"
    "be", "am", "is", "are", "was", "were", "been", "being", "have", "has",
    "had", "do", "does", "did", "will", "would", "can", "could", "should",
    "may", "might", "must", "shall",
    # determiners and quantifiers
    "another", "such", "own", "same", "other", "others", "many", "much",
    "more", "most", "less", "least", "few", "fewer", "several", "enough",
    "all", "whole", "half", "part", "both", "either", "neither",
    # common adverbs, adjectives and adverbs (GUESS: keeps false positives
    # in the noun-cluster heuristic low)
    "also", "too", "very", "just", "only", "even", "still", "already",
    "always", "never", "often", "sometimes", "usually", "again", "here",
    "there", "where", "why", "how", "now", "later", "soon", "well", "not",
    "new", "old", "first", "last", "next", "good", "bad", "high", "low",
    "small", "large", "big", "long", "short", "easy", "hard", "simple",
    "complex", "clear", "full", "empty", "main", "important", "able",
    "available", "useful", "exact", "native", "modern", "original",
    "separate", "cheap", "expensive", "slow", "fast", "quick", "early",
    "late", "actual", "real", "true", "false", "open", "closed", "above",
    "below", "strong", "weak", "safe", "unsafe", "likely", "unlikely",
    "common", "rare", "required", "optional", "correct", "incorrect",
    "different", "necessary", "possible", "impossible", "equal",
}

# The irregular past participles that rule 5 recognises. The task gives the
# first group; the rest are common ones that keep the false-positive count
# low. (GUESS: "put" and "seen" are added by hand.)
IRREGULAR_PARTICIPLES = {
    "built", "made", "given", "written", "taken", "done", "sent", "found",
    "kept", "run", "read", "set", "shown", "put", "seen",
}

# Words that end in "ed" but are not past participles.
ED_EXCEPTIONS = {
    "need", "seed", "feed", "speed", "proceed", "exceed", "succeed",
    "indeed", "shed", "embed", "hundred", "kindred", "naked", "wicked",
}

# Past participles that are also adjectives ("the signed area",
# "the compressed data"). Rule 5 stays quiet about them when no agent
# follows "by", because "the counter is signed" uses an adjective, not a
# passive verb. A real passive with an agent ("the file is signed by the
# tool") is still reported. (GUESS: the list is hand-made from the
# checker's own warnings.)
PASSIVE_ADJECTIVES = {
    "signed", "unsigned", "untested", "aligned", "unaligned", "compressed",
    "uncompressed", "decompressed", "related", "fixed", "nested", "unused",
}

BE_FORMS = {"is", "are", "was", "were", "be", "been", "being", "am"}
MODALS = ("should", "would", "could")

# Phrasal verbs that are not in the vocabulary's "Words not to use" table.
# (The table's own phrasal verbs are found at run time and produce rule 1
# errors, so rule 7 does not repeat them.)
COMMON_PHRASAL_VERBS = [
    "end up", "pick up", "turn on", "turn off", "check out",
    "give up", "call off", "take on", "run out", "break down", "sort out",
]

# Extra imperative verbs for rule 4. The approved verbs come from
# VOCABULARY.md at run time; these are common steps in a procedure that the
# vocabulary does not list yet. (GUESS: this list is hand-made.)
IMPERATIVE_EXTRAS = {
    "put", "open", "close", "press", "select", "enter", "type", "leave",
    "go", "take", "see", "click", "wait", "avoid", "include", "follow",
    "update", "rename", "connect", "enable", "disable", "review", "apply",
    "set", "ensure", "record", "note", "make", "keep",
}

# Irregular forms of the approved verbs, used for inflected forms.
IRREGULAR_VERB_FORMS = {
    "build": {"built"},
    "do": {"does", "did", "done"},
    "draw": {"drew", "drawn"},
    "find": {"found"},
    "get": {"got", "gotten"},
    "give": {"gave", "given"},
    "keep": {"kept"},
    "make": {"made"},
    "read": {"read"},
    "run": {"ran"},
    "send": {"sent"},
    "set": {"set"},
    "show": {"shown"},
    "take": {"took", "taken"},
    "write": {"wrote", "written"},
    "begin": {"began", "begun"},
    "see": {"saw", "seen"},
    "hold": {"held"},
    "put": {"put"},
    "leave": {"left"},
    "know": {"knew", "known"},
    "become": {"became", "become"},
}

# Verbs whose last consonant doubles in -ed and -ing.
DOUBLING_VERBS = {
    "commit", "stop", "run", "plan", "get", "set", "put", "map", "log",
    "drop", "wrap", "embed", "refer", "occur", "prefer", "admit", "control",
}

# Built-in words for the unknown-word check (rule 9). These are articles,
# pronouns, prepositions and other function words that a vocabulary of
# technical English does not list.
BUILTIN_WORDS = set(FUNCTION_WORDS) | {
    "zero", "one", "two", "three", "four", "five", "six", "seven", "eight",
    "nine", "ten", "eleven", "twelve", "twenty", "hundred", "thousand",
    "million", "first", "second", "third", "fourth", "fifth",
    # contractions
    "don't", "doesn't", "didn't", "isn't", "aren't", "wasn't", "weren't",
    "can't", "cannot", "won't", "wouldn't", "shouldn't", "couldn't",
    "it's", "that's", "there's", "we're", "you're", "i'm", "i've", "we've",
    "they're", "he's", "she's", "let's", "you've", "they've", "i'll",
    # common words a checker needs to stay quiet about
    "yes", "no", "thank", "please", "ok", "okay", "etc", "eg", "ie",
    "would", "could", "should", "may", "might", "must",
}

# Characters and patterns used by the Markdown cleaning.
INLINE_CODE_RE = re.compile(r"(`+)(.*?)\1")
LINK_RE = re.compile(r"!?\[([^\]]*)\]\([^)]*\)")
REFERENCE_LINK_RE = re.compile(r"!?\[([^\]]*)\]\[[^\]]*\]")
HTML_TAG_RE = re.compile(r"<[^>]+>")
LINK_DEFINITION_RE = re.compile(r"^\s*\[[^\]]+\]:\s*\S+")
HEADING_RE = re.compile(r"^(#{1,6})\s+(.*)$")
LIST_RE = re.compile(r"^(\s*)(\d+[.)]|[-*+])\s+(.*)$")
FENCE_RE = re.compile(r"^\s{0,3}(`{3,}|~{3,})(.*)$")
WORD_RE = re.compile(r"[A-Za-z][A-Za-z']*")

# Words and list separators, for the noun-cluster heuristic.
NOUN_TOKEN_RE = re.compile(r"[A-Za-z][A-Za-z']*|[,;:()\[\]]")

# Number words are not nouns, for the noun-cluster heuristic.
NUMBER_WORDS = {
    "zero", "one", "two", "three", "four", "five", "six", "seven", "eight",
    "nine", "ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen",
    "sixteen", "seventeen", "eighteen", "nineteen", "twenty", "thirty",
    "forty", "fifty", "sixty", "seventy", "eighty", "ninety", "hundred",
    "thousand", "million", "billion", "first", "second", "third", "fourth",
    "fifth", "sixth", "seventh", "eighth", "ninth", "tenth",
}

ABBREVIATIONS = {"e.g.", "i.e.", "etc."}

# Markers that turn the checks off and on for a range of lines.
SKIP_OFF_RE = re.compile(r"<!--\s*check-docs:\s*off\s*-->")
SKIP_ON_RE = re.compile(r"<!--\s*check-docs:\s*on\s*-->")


# --------------------------------------------------------------------------
# Markdown preparation
# --------------------------------------------------------------------------


def strip_comments(line: str, in_comment: bool) -> tuple[str, bool]:
    """Remove HTML comments from one line and report the comment state.

    A comment can start on one line and end on a later one, so the caller
    passes the state in and gets the new state back.
    """
    out: list[str] = []
    i = 0
    while i < len(line):
        if in_comment:
            end = line.find("-->", i)
            if end < 0:
                return "".join(out), True
            in_comment = False
            i = end + 3
        else:
            start = line.find("<!--", i)
            if start < 0:
                out.append(line[i:])
                return "".join(out), False
            out.append(line[i:start])
            i = start + 4
            in_comment = True
    return "".join(out), in_comment


def clean_inline(text: str) -> str:
    """Remove inline code, link URLs and HTML tags from one line.

    The link text stays. The text inside backticks goes. This is the text
    that the checks see, so code in backticks is never reported.
    """
    text = INLINE_CODE_RE.sub(" ", text)
    text = LINK_RE.sub(r"\1", text)
    text = REFERENCE_LINK_RE.sub(r"\1", text)
    text = HTML_TAG_RE.sub(" ", text)
    return text


def split_table_row(line: str) -> list[str]:
    """Split a Markdown table row into its cells."""
    row = line.strip()
    if row.startswith("|"):
        row = row[1:]
    if row.endswith("|"):
        row = row[:-1]
    return [cell.strip() for cell in row.split("|")]


def is_separator_row(cells: Iterable[str]) -> bool:
    """Say if a table row is the separator row, for example |---|---|."""
    has_dash = False
    for cell in cells:
        if not cell:
            continue
        if not re.fullmatch(r":?-+:?", cell):
            return False
        has_dash = True
    return has_dash


def prepare_lines(text: str) -> list[tuple[int, str, object]]:
    """Turn the Markdown into (line number, kind, payload) records.

    Kinds: skip, blank, heading, table (a list of cells), numbered,
    bullet and prose. Front matter, fenced code blocks, HTML comments and
    link definitions become "skip". Comment-only lines become "blank" so
    that they still break a paragraph.
    """
    raw = text.splitlines()
    count = len(raw)
    skipped = [False] * count

    # YAML front matter at the very top.
    if count and raw[0].strip() == "---":
        for j in range(1, count):
            if raw[j].strip() in ("---", "..."):
                for k in range(0, j + 1):
                    skipped[k] = True
                break

    # Fenced code blocks.
    in_fence = False
    fence_char = ""
    fence_len = 0
    for i, line in enumerate(raw):
        if skipped[i]:
            continue
        match = FENCE_RE.match(line)
        if not in_fence:
            if match:
                in_fence = True
                fence_char = match.group(1)[0]
                fence_len = len(match.group(1))
                skipped[i] = True
        else:
            skipped[i] = True
            if (
                match
                and match.group(1)[0] == fence_char
                and len(match.group(1)) >= fence_len
            ):
                in_fence = False

    # A "check-docs: off" marker turns the checks off until a
    # "check-docs: on" marker. Both marker lines are skipped too.
    in_marker = False
    for i, line in enumerate(raw):
        if skipped[i]:
            continue
        if SKIP_OFF_RE.search(line):
            in_marker = True
            skipped[i] = True
            continue
        if in_marker:
            skipped[i] = True
            if SKIP_ON_RE.search(line):
                in_marker = False

    # Comments, then classification.
    records: list[tuple[int, str, object]] = []
    in_comment = False
    for i, line in enumerate(raw):
        if skipped[i]:
            records.append((i + 1, "skip", ""))
            continue
        cleaned, in_comment = strip_comments(line, in_comment)
        cleaned = cleaned.rstrip("\r")

        if not cleaned.strip():
            records.append((i + 1, "blank", ""))
            continue
        if LINK_DEFINITION_RE.match(cleaned):
            records.append((i + 1, "skip", ""))
            continue

        heading = HEADING_RE.match(cleaned)
        if heading:
            title = heading.group(2).strip()
            title = re.sub(r"\s+#+\s*$", "", title)
            records.append((i + 1, "heading", clean_inline(title)))
            continue

        if cleaned.lstrip().startswith("|"):
            cells = split_table_row(cleaned)
            if is_separator_row(cells):
                records.append((i + 1, "skip", ""))
            else:
                records.append(
                    (i + 1, "table", [clean_inline(cell) for cell in cells])
                )
            continue

        item = LIST_RE.match(cleaned)
        if item:
            numbered = item.group(2)[0].isdigit()
            body = clean_inline(item.group(3))
            if not body.strip():
                records.append((i + 1, "blank", ""))
            else:
                kind = "numbered" if numbered else "bullet"
                records.append((i + 1, kind, body))
            continue

        records.append((i + 1, "prose", clean_inline(cleaned)))

    return records


# --------------------------------------------------------------------------
# Sentence splitting
# --------------------------------------------------------------------------


def split_sentences_with_offsets(text: str) -> list[tuple[int, int]]:
    """Return the (start, end) offsets of each sentence in the text.

    A sentence ends at ".", "?" or "!" followed by a space or the end of
    the text. A decimal number ("1.5") and a version number ("3.15.2")
    have no space after the point, so they do not end a sentence. The
    abbreviations "e.g.", "i.e." and "etc." never end a sentence.
    """
    spans: list[tuple[int, int]] = []
    length = len(text)
    start = 0
    i = 0
    while i < length:
        if text[i] in ".?!":
            nxt = text[i + 1] if i + 1 < length else ""
            if nxt == "" or nxt.isspace():
                end = i + 1
                j = end
                while j > 0 and not text[j - 1].isspace():
                    j -= 1
                token = text[j:end].lower()
                if token not in ABBREVIATIONS:
                    spans.append((start, end))
                    start = end
        i += 1
    if start < length:
        spans.append((start, length))

    trimmed: list[tuple[int, int]] = []
    for span_start, span_end in spans:
        while span_start < span_end and text[span_start].isspace():
            span_start += 1
        while span_end > span_start and text[span_end - 1].isspace():
            span_end -= 1
        if span_start < span_end:
            trimmed.append((span_start, span_end))
    return trimmed


def split_sentences(text: str) -> list[str]:
    """Return the sentences of the text as strings."""
    return [text[start:end] for start, end in split_sentences_with_offsets(text)]


def count_words(text: str) -> int:
    """Count words in a sentence. A token with no letter or digit is not a word."""
    return sum(
        1 for token in text.split() if any(ch.isalnum() for ch in token)
    )


# --------------------------------------------------------------------------
# Vocabulary
# --------------------------------------------------------------------------


def verb_forms(word: str) -> set[str]:
    """Return the -s, -ed and -ing forms of one verb, plus the verb itself.

    A small table of irregular forms covers the approved verbs. A small
    set of verbs doubles its last consonant.
    """
    word = word.strip().lower()
    if not word:
        return set()
    if " " in word:
        forms: set[str] = set()
        for part in word.split():
            forms |= verb_forms(part)
        return forms

    forms = {word}
    if word in IRREGULAR_VERB_FORMS:
        forms |= IRREGULAR_VERB_FORMS[word]

    if word.endswith("y") and len(word) > 1 and word[-2] not in "aeiou":
        forms.add(word[:-1] + "ies")
        forms.add(word[:-1] + "ied")
        forms.add(word + "ing")
    elif word.endswith("e") and len(word) > 1:
        forms.add(word + "s")
        forms.add(word + "d")
        forms.add(word[:-1] + "ing")
    else:
        if word.endswith(("s", "x", "z", "ch", "sh", "o")):
            forms.add(word + "es")
        else:
            forms.add(word + "s")
        if word in DOUBLING_VERBS:
            forms.add(word + word[-1] + "ed")
            forms.add(word + word[-1] + "ing")
        else:
            forms.add(word + "ed")
            forms.add(word + "ing")
    return forms


def plural_forms(word: str) -> set[str]:
    """Return the plural forms of one noun."""
    word = word.strip().lower()
    if not word or " " in word:
        return set()
    forms = {word}
    if word.endswith("y") and len(word) > 1 and word[-2] not in "aeiou":
        forms.add(word[:-1] + "ies")
    elif word.endswith(("s", "x", "z", "ch", "sh")):
        forms.add(word + "es")
    else:
        forms.add(word + "s")
    return forms


class Vocabulary:
    """The words from VOCABULARY.md: banned words, approved words and terms."""

    def __init__(self, text: str) -> None:
        self.banned: list[tuple[str, str]] = []
        self.verbs: list[str] = []
        self.nouns: list[str] = []
        self.adjectives: list[str] = []
        self.connecting: list[str] = []
        self.table_words: list[str] = []
        self._parse(text)

        # Every word a document may use, for rule 9.
        self.known: set[str] = set(BUILTIN_WORDS)
        for entry in self.table_words:
            for token in WORD_RE.findall(entry.lower()):
                self.known.add(token)
        for verb in self.verbs:
            self.known |= verb_forms(verb)
        for noun in self.nouns:
            self.known |= plural_forms(noun)
        for adjective in self.adjectives:
            for token in WORD_RE.findall(adjective.lower()):
                self.known.add(token)

        boundary = r"(?<![A-Za-z0-9_])"
        end = r"(?![A-Za-z0-9_])"
        self.banned_patterns = [
            (
                phrase,
                replacement,
                re.compile(boundary + re.escape(phrase) + end, re.IGNORECASE),
            )
            for phrase, replacement in self.banned
        ]

    @staticmethod
    def _parse_tables(lines: list[str]) -> list[tuple[str, str, list[list[str]]]]:
        """Split the file into tables, with their section and subheading."""
        tables: list[tuple[str, str, list[list[str]]]] = []
        section = ""
        subheading = ""
        rows: list[list[str]] = []

        def flush() -> None:
            nonlocal rows
            if rows:
                tables.append((section, subheading, rows))
                rows = []

        for raw in lines:
            line = raw.strip()
            if line.startswith("## "):
                flush()
                section = line[3:].strip()
                subheading = ""
            elif line.startswith("### "):
                flush()
                subheading = line[4:].strip()
            elif line.startswith("|"):
                cells = split_table_row(line)
                if not is_separator_row(cells):
                    rows.append(cells)
            elif rows:
                flush()
        flush()
        return tables

    def _parse(self, text: str) -> None:
        """Fill the word lists from the three tables of VOCABULARY.md."""
        for section, subheading, rows in self._parse_tables(text.splitlines()):
            # The first row of a Markdown table is the header.
            data_rows = rows[1:]
            if section.startswith("2"):
                for cells in data_rows:
                    if len(cells) >= 2 and cells[0]:
                        self.banned.append((cells[0], cells[1]))
                        self.table_words.append(cells[0])
                continue
            if section.startswith("1"):
                sub = subheading.lower()
                if sub.startswith("verb"):
                    target = self.verbs
                elif sub.startswith("noun"):
                    target = self.nouns
                elif sub.startswith("adj"):
                    target = self.adjectives
                elif sub.startswith("connect"):
                    target = self.connecting
                else:
                    target = []
                for cells in data_rows:
                    if cells and cells[0]:
                        target.append(cells[0])
                        self.table_words.append(cells[0])
                continue
            if section.startswith("3"):
                for cells in data_rows:
                    if cells and cells[0]:
                        self.table_words.append(cells[0])
                continue
            # A different table in the vocabulary still counts for rule 9.
            for cells in data_rows:
                if cells and cells[0]:
                    self.table_words.append(cells[0])


def load_vocabulary(path: Path) -> Vocabulary:
    """Read a vocabulary file and parse it."""
    return Vocabulary(Path(path).read_text(encoding="utf-8"))


# --------------------------------------------------------------------------
# The checker
# --------------------------------------------------------------------------


def is_participle(word: str) -> bool:
    """Say if a word can be a past participle for rule 5."""
    if word in IRREGULAR_PARTICIPLES:
        return True
    return (
        len(word) > 3
        and word.endswith("ed")
        and word not in ED_EXCEPTIONS
    )


class Checker:
    """Run every rule over the text of one file."""

    def __init__(self, vocabulary: Vocabulary, unknown_words: bool = False) -> None:
        self.vocab = vocabulary
        self.unknown_words = unknown_words

        # Words that are not nouns for the noun-cluster heuristic.
        self.function_words = set(FUNCTION_WORDS)
        self.function_words.update(w.lower() for w in vocabulary.adjectives)
        self.function_words.update(w.lower() for w in vocabulary.connecting)

        self.verb_forms: set[str] = set()
        for verb in vocabulary.verbs:
            self.verb_forms |= verb_forms(verb)

        self.imperatives = set(vocabulary.verbs) | IMPERATIVE_EXTRAS

        # Phrasal verbs from the vocabulary table plus the common list.
        banned_phrases = {phrase.lower() for phrase, _ in vocabulary.banned}
        phrasal: list[str] = []
        for phrase, _ in vocabulary.banned:
            parts = phrase.lower().split()
            if len(parts) > 1 and parts[-1] in {
                "up", "out", "over", "into", "off", "on", "down",
            }:
                phrasal.append(phrase.lower())
        phrasal.extend(COMMON_PHRASAL_VERBS)
        # Rule 1 already reports the banned phrases; rule 7 adds the rest.
        self.phrasal_patterns = [
            (
                phrase,
                re.compile(
                    r"(?<![A-Za-z0-9_])" + re.escape(phrase) + r"(?![A-Za-z0-9_])",
                    re.IGNORECASE,
                ),
            )
            for phrase in phrasal
            if phrase not in banned_phrases
        ]

    # -- entry point -------------------------------------------------------

    def check_text(self, text: str, path: str) -> list[Issue]:
        """Check one Markdown document and return its issues."""
        issues: list[Issue] = []
        records = prepare_lines(text)
        unknown: Counter[str] = Counter()

        i = 0
        count = len(records)
        while i < count:
            line, kind, payload = records[i]
            if kind == "heading":
                # Rule 1 only, as the task says.
                self._check_banned(str(payload), line, path, issues)
                i += 1
                continue
            if kind in ("skip", "blank"):
                i += 1
                continue
            if kind == "table":
                for cell in payload:  # type: ignore[union-attr]
                    self._check_text_unit(
                        cell, line, path, issues, step=False, unknown=unknown
                    )
                i += 1
                continue
            if kind in ("numbered", "bullet"):
                self._check_text_unit(
                    str(payload),
                    line,
                    path,
                    issues,
                    step=(kind == "numbered"
                          and self._is_procedure_step(str(payload))),
                    unknown=unknown,
                )
                i += 1
                continue

            # A paragraph is a run of prose lines.
            j = i
            pieces: list[tuple[int, str]] = []
            while j < count and records[j][1] == "prose":
                pieces.append((records[j][0], str(records[j][2])))
                j += 1
            self._check_paragraph(pieces, path, issues, unknown)
            i = j

        if self.unknown_words and unknown:
            total = sum(unknown.values())
            top = ", ".join(
                f"{word} ({times})" for word, times in unknown.most_common(20)
            )
            issues.append(
                Issue(
                    path,
                    None,
                    WARNING,
                    R_UNKNOWN,
                    f"{total} unknown words ({len(unknown)} distinct); "
                    f"most frequent: {top}",
                )
            )
        return issues

    # -- rules -------------------------------------------------------------

    def _check_banned(
        self, text: str, line: int, path: str, issues: list[Issue]
    ) -> None:
        """Rule 1: report a word or a phrase from the "Words not to use" table."""
        for _phrase, replacement, pattern in self.vocab.banned_patterns:
            match = pattern.search(text)
            if not match:
                continue
            if replacement.strip().lower() == "(delete the word)":
                hint = "delete the word"
            else:
                hint = f'use "{replacement}"'
            issues.append(
                Issue(
                    path,
                    line,
                    ERROR,
                    R_BANNED,
                    f'do not use "{match.group(0)}"; {hint}',
                )
            )

    def _check_text_unit(
        self,
        text: str,
        line: int,
        path: str,
        issues: list[Issue],
        step: bool,
        unknown: Counter[str],
    ) -> None:
        """Check one list item or one table cell as its own text."""
        self._check_banned(text, line, path, issues)
        sentences = split_sentences(text)
        for sentence in sentences:
            self._check_sentence(sentence, line, path, issues, step=step)
        self._collect_unknown(text, unknown)
        if step and len(sentences) > 1:
            issues.append(
                Issue(
                    path,
                    line,
                    ERROR,
                    R_STEP,
                    "a procedure step has more than one sentence; "
                    "write one instruction in each step",
                )
            )

    def _check_paragraph(
        self,
        pieces: list[tuple[int, str]],
        path: str,
        issues: list[Issue],
        unknown: Counter[str],
    ) -> None:
        """Check a prose paragraph for rules 1 to 9."""
        if not pieces:
            return

        for line, text in pieces:
            self._check_banned(text, line, path, issues)
            self._collect_unknown(text, unknown)

        joined = ""
        starts: list[tuple[int, int]] = []
        for line, text in pieces:
            if joined:
                joined += " "
            starts.append((len(joined), line))
            joined += text

        spans = split_sentences_with_offsets(joined)
        if len(spans) > PARAGRAPH_LIMIT:
            issues.append(
                Issue(
                    path,
                    pieces[0][0],
                    ERROR,
                    R_PARAGRAPH,
                    f"paragraph has {len(spans)} sentences "
                    f"(maximum {PARAGRAPH_LIMIT})",
                )
            )

        for start, end in spans:
            sentence = joined[start:end]
            line = self._line_for_offset(starts, start)
            self._check_sentence(sentence, line, path, issues, step=False)

    def _check_sentence(
        self,
        sentence: str,
        line: int,
        path: str,
        issues: list[Issue],
        step: bool,
    ) -> None:
        """Check one sentence for rules 2 and 5 to 8."""
        words = count_words(sentence)
        limit = PROCEDURE_LIMIT if step else DESCRIPTION_LIMIT
        if words > limit:
            kind = "procedure step" if step else "sentence"
            issues.append(
                Issue(
                    path,
                    line,
                    ERROR,
                    R_SENTENCE,
                    f"{kind} has {words} words (maximum {limit})",
                )
            )

        tokens = [match.group(0) for match in WORD_RE.finditer(sentence)]
        lower = [token.lower() for token in tokens]

        # Rule 5: be + participle within two words.
        for index, word in enumerate(lower):
            if word not in BE_FORMS:
                continue
            for offset in (1, 2):
                other = index + offset
                if other >= len(lower) or not is_participle(lower[other]):
                    continue
                # An -ed adjective ("the counter is signed") is not a
                # passive. With an agent after "by" ("is signed by the
                # tool") it is one, so the warning stays.
                if (
                    lower[other] in PASSIVE_ADJECTIVES
                    and "by" not in lower[other + 1:other + 4]
                ):
                    continue
                issues.append(
                    Issue(
                        path,
                        line,
                        WARNING,
                        R_PASSIVE,
                        f'possible passive voice: '
                        f'"{tokens[index]} {tokens[other]}"',
                    )
                )
                break

        # Rule 6: modal verbs.
        for modal in MODALS:
            if modal in lower:
                issues.append(
                    Issue(
                        path,
                        line,
                        WARNING,
                        R_MODAL,
                        f'do not use "{modal}"',
                    )
                )

        # Rule 7: phrasal verbs that rule 1 does not already report.
        for phrase, pattern in self.phrasal_patterns:
            match = pattern.search(sentence)
            if match:
                issues.append(
                    Issue(
                        path,
                        line,
                        WARNING,
                        R_PHRASAL,
                        f'phrasal verb "{match.group(0)}"; use one verb',
                    )
                )

        # Rule 8: four or more nouns in a row.
        for cluster in self._noun_clusters(sentence):
            issues.append(
                Issue(
                    path,
                    line,
                    WARNING,
                    R_NOUNS,
                    f"possible cluster of nouns: \"{cluster}\"",
                )
            )

    def _noun_clusters(self, text: str) -> list[str]:
        """Rule 8 heuristic: return each run of 4 or more noun-like words.

        A word is noun-like when it is not a function word, not an approved
        adjective or connecting word, not a form of an approved verb and
        not a technical name. A technical name is all capitals, has a
        capital inside the word, or has a digit or an underscore. Such a
        name also breaks a run, which keeps false positives low.
        GUESS: this definition of "noun-like", and that a comma, a
        semicolon, a colon, a parenthesis or a digit breaks a run, because
        those separate list items in practice.
        """
        clusters: list[str] = []
        run: list[str] = []

        def flush() -> None:
            if len(run) >= 4:
                clusters.append(" ".join(run))
            run.clear()

        # Words and separators. A comma or a bracket ends a run.
        for match in NOUN_TOKEN_RE.finditer(text):
            word = match.group(0)
            if not word[0].isalpha():
                flush()
                continue
            if (
                len(word) <= 1
                or word.isupper()
                or any(ch.isupper() for ch in word[1:])
            ):
                flush()
                continue
            low = word.lower()
            if low.endswith("'s"):
                low = low[:-2]
            if low in NUMBER_WORDS:
                flush()
                continue
            if low in self.function_words or low in self.verb_forms:
                flush()
                continue
            run.append(word)
        flush()
        return clusters

    def _is_procedure_step(self, text: str) -> bool:
        """Say if a numbered item is a procedure step.

        A step starts with an imperative verb. GUESS: an item that starts
        with bold text (a heading-style item, for example a risk) or with
        "Do not" or "Never" (a rule) is not a step. Those items use the
        description limit and the one-instruction rule does not apply.
        """
        stripped = text.lstrip()
        if stripped.startswith(("**", "__")):
            return False
        if re.match(r"(?i)\s*(do not|never)\b", stripped):
            return False
        match = WORD_RE.search(stripped)
        if not match:
            return False
        return match.group(0).lower() in self.imperatives

    @staticmethod
    def _line_for_offset(starts: list[tuple[int, int]], offset: int) -> int:
        """Map an offset in the joined text back to a source line."""
        line = starts[0][1]
        for start, candidate in starts:
            if start <= offset:
                line = candidate
            else:
                break
        return line

    def _collect_unknown(self, text: str, unknown: Counter[str]) -> None:
        """Rule 9: count words that are not in the vocabulary.

        The count is thrown away unless --unknown-words is on, so this
        returns at once when the rule is off. GUESS: a word with a capital
        letter is skipped, because it is usually a sentence start or a
        technical name.
        """
        if not self.unknown_words:
            return
        for match in WORD_RE.finditer(text):
            word = match.group(0)
            if len(word) < 2 or word != word.lower():
                continue
            base = word.split("'")[0]
            if word in self.vocab.known or base in self.vocab.known:
                continue
            unknown[word] += 1


# --------------------------------------------------------------------------
# Command line
# --------------------------------------------------------------------------


def display_path(path: Path) -> str:
    """Return a path for output with forward slashes."""
    return str(path).replace("\\", "/")


def format_issue(issue: Issue, fmt: str) -> str:
    """Format one issue as text or as a GitHub Actions command."""
    if fmt == "github":
        if issue.line is None:
            return (
                f"::{issue.severity} file={issue.path}"
                f"::[{issue.rule}] {issue.message}"
            )
        return (
            f"::{issue.severity} file={issue.path},line={issue.line}"
            f"::[{issue.rule}] {issue.message}"
        )
    if issue.line is None:
        return f"{issue.path}: {issue.severity}: [{issue.rule}] {issue.message}"
    return (
        f"{issue.path}:{issue.line}: {issue.severity}: "
        f"[{issue.rule}] {issue.message}"
    )


def default_vocabulary_path() -> Path:
    """Return VOCABULARY.md in the parent folder of this script."""
    return Path(__file__).resolve().parent.parent / "VOCABULARY.md"


def collect_files(paths: list[str]) -> tuple[list[Path], Optional[str]]:
    """Expand the PATH arguments into Markdown files.

    Returns the files and an error message, or (files, None).
    """
    files: list[Path] = []
    for name in paths:
        path = Path(name)
        if not path.exists():
            return [], f"path not found: {name}"
        if path.is_dir():
            files.extend(sorted(path.rglob("*.md"), key=lambda p: str(p)))
        else:
            files.append(path)
    if not files:
        return [], "no Markdown files found in the given paths"
    return files, None


def build_parser() -> argparse.ArgumentParser:
    """Build the command-line parser."""
    parser = argparse.ArgumentParser(
        prog="check_docs.py",
        usage=(
            "check_docs.py [--vocabulary PATH] [--strict] "
            "[--format text|github] [--unknown-words] PATH..."
        ),
        description=(
            "Check Markdown documentation against STYLE.md and "
            "VOCABULARY.md."
        ),
    )
    parser.add_argument(
        "--vocabulary",
        metavar="PATH",
        help="the vocabulary file (default: <script dir>/../VOCABULARY.md)",
    )
    parser.add_argument(
        "--strict",
        action="store_true",
        help="exit 1 when there is a warning",
    )
    parser.add_argument(
        "--format",
        dest="fmt",
        choices=("text", "github"),
        default="text",
        help="output format (default: text)",
    )
    parser.add_argument(
        "--unknown-words",
        action="store_true",
        help="also report a summary of words that are not in the vocabulary",
    )
    parser.add_argument("paths", nargs="+", metavar="PATH", help="a file or a folder")
    return parser


def main(argv: Optional[list[str]] = None) -> int:
    """Run the checker and return the exit code."""
    parser = build_parser()
    args = parser.parse_args(argv)

    vocabulary_path = (
        Path(args.vocabulary) if args.vocabulary else default_vocabulary_path()
    )
    if not vocabulary_path.is_file():
        print(
            f"error: vocabulary file not found: {vocabulary_path}",
            file=sys.stderr,
        )
        return 2

    vocabulary = load_vocabulary(vocabulary_path)
    files, error = collect_files(args.paths)
    if error:
        print(f"error: {error}", file=sys.stderr)
        return 2

    checker = Checker(vocabulary, unknown_words=args.unknown_words)
    issues: list[Issue] = []
    for path in files:
        try:
            text = path.read_text(encoding="utf-8", errors="replace")
        except OSError as exc:
            print(f"error: cannot read {path}: {exc}", file=sys.stderr)
            return 2
        issues.extend(checker.check_text(text, display_path(path)))

    issues.sort(key=lambda issue: (issue.path, issue.line or 10**9))

    for issue in issues:
        print(format_issue(issue, args.fmt))

    errors = sum(1 for issue in issues if issue.severity == ERROR)
    warnings = sum(1 for issue in issues if issue.severity == WARNING)
    print(
        f"Summary: {len(files)} files checked, "
        f"{errors} errors, {warnings} warnings."
    )

    if errors or (args.strict and warnings):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
