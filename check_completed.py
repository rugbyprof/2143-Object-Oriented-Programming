#!/usr/bin/env python3
"""Check a student's 2143 repo for every program and worksheet folder.

A finished repo looks like this (folder names are matched without regard to
capitalization or zero padding, so w1, W01 and W01_Stacks all count as W01):

    student-repo/
    └── Assignments/
        ├── README.md
        ├── P01/ ... P04/     README.md + C++ code (.cpp / .hpp / .h), any layout
        └── W01/ ... W09/     the answers: .md, .pdf, .docx, .odt, .txt, .html,
                              .rtf, .pages, or a photo/scan of the worksheet

Program and worksheet folders may also sit at the top of the repo instead of
inside Assignments/; both places are searched (Assignments/ first).

For each program it checks that the README is the student's own writing, that
there is C++ code beyond the starter code handed out in this course repo's
Assignments/P0X folder, and that there's a build file. For each worksheet it
checks that an answer document is there and isn't the blank worksheet or the
answer key from Assignments/W0X. It checks that the work is there, not that it
is right.

When this script runs from the course repo, the course's Assignments/ folder
supplies the starter code and blank worksheets to compare against. Copied
anywhere else, it still runs, but can't tell starter code from the student's.

Usage:
    python check_completed.py --repo ~/grading/jsmith-2143
    python check_completed.py --repo a-repo --repo b-repo     # several students
    python check_completed.py p01 w03 --repo jsmith-2143      # some assignments
    python check_completed.py p --repo jsmith-2143            # programs only (w: worksheets)
    python check_completed.py                                 # the git repo you're in

Every row gets one of:
    ✅  found, with work of the student's own in it
    🟡  found, but worth a look (a warning: it doesn't fail the run)
    ❌  missing, or still the starter / blank / answer key

PDFs are read with pdftotext (poppler) when it is installed; without it, a PDF
is only compared byte for byte with the blank worksheet and the answer key.

The exit code is 0 when no repo has a ❌, 1 otherwise.
"""

import argparse
import fnmatch
import hashlib
import os
import re
import shutil
import subprocess
import sys
import zipfile
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
COURSE = ROOT / "Assignments"

PROGRAMS = [f"P{n:02d}" for n in range(1, 5)]
WORKSHEETS = [f"W{n:02d}" for n in range(1, 10)]

OK, WARN, BAD = "✅", "🟡", "❌"

CODE_EXT = (".cpp", ".cc", ".cxx", ".hpp", ".h", ".hh", ".hxx", ".tpp", ".ipp")
TEXT_DOCS = (".md", ".markdown", ".txt", ".html", ".htm", ".rtf")
ZIP_DOCS = {".docx": "word/document.xml", ".odt": "content.xml"}
OPAQUE_DOCS = (".pages", ".doc")
IMAGES = (".png", ".jpg", ".jpeg", ".heic", ".gif", ".webp")
DOC_EXT = TEXT_DOCS + tuple(ZIP_DOCS) + OPAQUE_DOCS + (".pdf",) + IMAGES

# Third-party code that doesn't count as the student's
VENDOR = ("stb_*", "catch.hpp", "catch_amalgamated.*", "doctest.h", "json.hpp")

# Build output: never part of the work, and shouldn't be committed
JUNK_DIRS = ("build", "cmake-build-*", "CMakeFiles", "_deps", "*.dSYM", ".vs", "x64")
JUNK_FILES = (
    "*.o",
    "*.obj",
    "*.exe",
    "*.out",
    "*.a",
    "*.so",
    "*.dylib",
    "*.dll",
    "*.pdb",
    "*.ilk",
    "CMakeCache.txt",
    ".DS_Store",
)
SKIP_DIRS = (".git",) + JUNK_DIRS
EXECUTABLE_MAGIC = (
    b"\x7fELF",
    b"\xcf\xfa\xed\xfe",
    b"\xce\xfa\xed\xfe",
    b"\xca\xfe\xba\xbe",
    b"MZ",
)

MIN_README_WORDS = 30
MIN_OWN_LINES = 40
MIN_ANSWER_WORDS = 20


# ================================================================ output

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except (AttributeError, ValueError):
    pass

USE_COLOR = sys.stdout.isatty() and "NO_COLOR" not in os.environ
if USE_COLOR and os.name == "nt":
    os.system("")

COLORS = {OK: "32", WARN: "33", BAD: "31"}


def color(text, code):
    return f"\033[{code}m{text}\033[0m" if USE_COLOR else text


def bold(text):
    return color(text, "1")


def dim(text):
    return color(text, "2")


# ================================================================ finding folders


def matches(name, patterns):
    return any(fnmatch.fnmatchcase(name.lower(), p.lower()) for p in patterns)


def assignment_key(name):
    """'w1', 'W01', 'w-01', 'W01_Stacks', 'Program 3' -> 'W01' / 'P03'; else None."""
    m = re.fullmatch(
        r"(p|prog|program|w|ws|worksheet)[\s_-]*0*(\d{1,2})(?:[\s_-].*)?",
        name.lower(),
    )
    if not m:
        return None
    return f"{m.group(1)[0].upper()}{int(m.group(2)):02d}"


def ci_child(parent, name):
    """The child of `parent` named `name`, ignoring capitalization."""
    if not parent.is_dir():
        return None
    for c in sorted(parent.iterdir()):
        if c.name.lower() == name.lower():
            return c
    return None


def walk_files(path):
    """Every file under `path`, skipping .git and build folders."""
    out = []
    for dirpath, dirnames, filenames in os.walk(path):
        dirnames[:] = [d for d in dirnames if not matches(d, SKIP_DIRS)]
        out += [Path(dirpath) / f for f in sorted(filenames) if f != ".DS_Store"]
    return out


def read(path):
    try:
        return path.read_text(encoding="utf-8")
    except (UnicodeDecodeError, OSError):
        try:
            return path.read_text(encoding="latin-1")
        except OSError:
            return None


def digest(path):
    try:
        return hashlib.sha256(path.read_bytes()).hexdigest()
    except OSError:
        return None


# ================================================================ reading content

WORD = re.compile(r"[a-z0-9]+(?:'[a-z]+)?")


def words(text):
    return Counter(WORD.findall(text.lower()))


def own_words(text, baselines):
    """Words in `text` beyond what the baselines already said."""
    base = Counter()
    for t in baselines:
        base |= words(t)
    return sum((words(text) - base).values())


def new_line_words(text, baselines):
    """Words on the lines of `text` that don't appear in any baseline: answers
    reuse the questions' vocabulary, so whole lines are compared, not words."""
    squash = lambda line: " ".join(WORD.findall(line.lower()))
    seen = {squash(line) for t in baselines for line in t.splitlines()}
    return sum(
        len(squash(line).split())
        for line in text.splitlines()
        if squash(line) not in seen
    )


def strip_html(text):
    text = re.sub(r"(?is)<(script|style)\b.*?</\1>", " ", text)
    text = re.sub(r"(?s)<!--.*?-->", " ", text)
    return re.sub(r"<[^>]+>", " ", text)


def strip_rtf(text):
    return re.sub(r"\\[a-z]+-?\d* ?|\\'[0-9a-f]{2}|[{}]", " ", text)


_pdf_cache = {}


def pdf_text(path):
    """The text layer of a PDF, or None when pdftotext isn't installed."""
    if path in _pdf_cache:
        return _pdf_cache[path]
    text = None
    if shutil.which("pdftotext"):
        try:
            out = subprocess.run(
                ["pdftotext", "-q", str(path), "-"],
                capture_output=True,
                text=True,
                timeout=30,
            )
            text = out.stdout if out.returncode == 0 else ""
        except (OSError, subprocess.TimeoutExpired):
            text = None
    _pdf_cache[path] = text
    return text


def doc_text(path):
    """The readable text of a document, or None when it can't be read."""
    suffix = path.suffix.lower()
    if suffix == ".pdf":
        return pdf_text(path)
    if suffix in ZIP_DOCS:
        try:
            with zipfile.ZipFile(path) as z:
                return strip_html(z.read(ZIP_DOCS[suffix]).decode("utf-8", "replace"))
        except (zipfile.BadZipFile, KeyError, OSError):
            return None
    if suffix in TEXT_DOCS:
        text = read(path)
        if text is None:
            return None
        if suffix in (".html", ".htm"):
            return strip_html(text)
        if suffix == ".rtf":
            return strip_rtf(text)
        return text
    return None


def strip_cpp_comments(text):
    text = re.sub(r"(?s)/\*.*?\*/", "", text)
    return re.sub(r"//[^\n]*", "", text)


def code_lines(text):
    """Lines of real code, whitespace squashed: no comments, blanks, or lone braces."""
    lines = []
    for line in strip_cpp_comments(text).splitlines():
        squashed = " ".join(line.split())
        if squashed and not re.fullmatch(r"[{}();]+", squashed):
            lines.append(squashed)
    return lines


def code_digest(text):
    return hashlib.sha256("\n".join(code_lines(text)).encode()).hexdigest()


# ================================================================ the course's own files


class Course:
    """Starter code and blank worksheets from this repo's Assignments/ folder."""

    def __init__(self):
        self.available = COURSE.is_dir()

    def folder(self, name):
        return ci_child(COURSE, name) if self.available else None

    def starter(self, name):
        """(digests of starter files, Counter of starter code lines) for program `name`."""
        digests, lines = set(), Counter()
        folder = self.folder(name)
        if folder:
            for p in walk_files(folder):
                if p.suffix.lower() in CODE_EXT:
                    text = read(p) or ""
                    digests.add(code_digest(text))
                    lines.update(code_lines(text))
        return digests, lines

    def worksheet(self, name):
        """(blank digests, key digests, blank texts) for worksheet `name`."""
        blank, key, texts = set(), set(), []
        folder = self.folder(name)
        if folder:
            for p in walk_files(folder):
                if "key" in p.stem.lower():
                    key.add(digest(p))
                    continue
                blank.add(digest(p))
                text = doc_text(p)
                if text:
                    texts.append(text)
        return blank, key, texts

    def readme(self, name):
        folder = self.folder(name)
        readme = ci_child(folder, "README.md") if folder else None
        return (read(readme) or "") if readme else ""


# ================================================================ checks


def check_readme(path, baseline, min_words):
    """(status, note) for a README that should be the student's own writing."""
    text = read(path) or ""
    text = re.sub(r"(?s)<!--.*?-->", "", text)
    if not text.strip():
        return BAD, "empty file"
    total = sum(words(text).values())
    n = own_words(text, [baseline] if baseline else [])
    if n == 0:
        return BAD, "a copy of the assignment's README, not the student's own"
    if n < min_words:
        return WARN, f"only {n} words of the student's own (expected about {min_words}+)"
    if baseline and n < 0.2 * total:
        return WARN, f"{n} words of the student's own; the rest is the assignment's README"
    return OK, f"{n} words of the student's own"


def check_code(folder, starter):
    """(status, note) for the C++ code anywhere under a program folder."""
    digests, base_lines = starter
    files = [p for p in walk_files(folder) if p.suffix.lower() in CODE_EXT]
    vendor = [p for p in files if matches(p.name, VENDOR)]
    files = [p for p in files if p not in vendor]
    if not files:
        found = f" (only third-party: {', '.join(p.name for p in vendor)})" if vendor else ""
        return BAD, f"no .cpp, .hpp or .h files{found}"

    texts = {p: read(p) or "" for p in files}
    unchanged = [p for p in files if digests and code_digest(texts[p]) in digests]
    lines = Counter()
    for p in files:
        lines.update(code_lines(texts[p]))
    own = sum((lines - base_lines).values())

    kinds = Counter(p.suffix.lower() for p in files)
    note = f"{len(files)} file(s) (" + ", ".join(
        f"{n} {ext}" for ext, n in sorted(kinds.items())
    ) + ")"
    note += f", {own} lines of the student's own" if digests else f", {own} lines of code"

    if own == 0:
        if unchanged:
            return BAD, note + ": only the starter code so far"
        return BAD, note + ": no code yet (only comments)"

    extra = []
    if unchanged:
        extra.append(f"{len(unchanged)} file(s) still unchanged from the starter")
    todos = sum(len(re.findall(r"(//|/\*)\s*TODO\b", t)) for t in texts.values())
    if todos:
        extra.append(f"{todos} TODO marker(s) left")
    if not any(re.search(r"\bint\s+main\s*\(", t) for t in texts.values()):
        extra.append("no main() found")
    if own < MIN_OWN_LINES:
        extra.append(f"that's not much (expected about {MIN_OWN_LINES}+)")
    if extra:
        return WARN, note + "; " + "; ".join(extra)
    return OK, note


def check_build(folder):
    builds = [
        p
        for p in walk_files(folder)
        if p.name in ("CMakeLists.txt", "Makefile", "makefile") or p.suffix == ".mk"
    ]
    if not builds:
        return WARN, "no CMakeLists.txt or Makefile (recommended)"
    return OK, ", ".join(sorted({p.relative_to(folder).as_posix() for p in builds}))


def check_answer(path, blank, key, blank_texts):
    """(status, note) for one possible answer document in a worksheet folder."""
    size = path.stat().st_size
    kb = f"{max(1, size // 1024)} KB"
    if size == 0:
        return BAD, "empty file"
    d = digest(path)
    if d in key:
        return BAD, "this is the answer key, not the student's answers"
    if d in blank:
        return BAD, "the blank worksheet, not filled in"

    suffix = path.suffix.lower()
    if suffix in IMAGES:
        return OK, f"{kb} photo/scan"
    if suffix in OPAQUE_DOCS:
        return OK, f"{kb} (can't look inside a {suffix} file)"

    text = doc_text(path)
    if text is None:
        if suffix == ".pdf":
            return OK, f"{kb} (install pdftotext to look inside)"
        return WARN, f"{kb}, but it couldn't be read"
    total = sum(words(text).values())
    if total == 0:
        if suffix == ".pdf":
            return OK, f"{kb} (no text layer: a scan?)"
        return BAD, "no writing in it"
    n = new_line_words(text, blank_texts)
    if blank_texts and n == 0:
        return BAD, "same text as the blank worksheet: no answers in it"
    if n < MIN_ANSWER_WORDS:
        return WARN, f"only {n} words beyond the worksheet's own text (expected about {MIN_ANSWER_WORDS}+)"
    return OK, f"{n} words of answers" if blank_texts else f"{n} words"


def check_worksheet(folder, course_files):
    """(status, note) for a worksheet folder: its best answer document wins."""
    blank, key, blank_texts = course_files
    docs = [p for p in walk_files(folder) if p.suffix.lower() in DOC_EXT]
    if not docs:
        return BAD, "no answer document (.md, .pdf, .docx, ...)"
    rank = {OK: 0, WARN: 1, BAD: 2}
    results = sorted(
        ((check_answer(p, blank, key, blank_texts), p) for p in docs),
        key=lambda r: (rank[r[0][0]], r[1].name.lower() == "readme.md"),
    )
    (status, note), best = results[0]
    note = f"{best.relative_to(folder).as_posix()}: {note}"
    good = sum(s != BAD for (s, _), _ in results)
    if status != BAD and good > 1:
        note += f" (and {good - 1} more)"
    keys = [p for (s, n), p in results if "answer key" in n]
    if keys and status != BAD:
        status = WARN
        note += f"; {keys[0].name} is the answer key"
    return status, note


# ================================================================ junk in git


def git(path, *args):
    try:
        out = subprocess.run(["git", "-C", str(path), *args], capture_output=True, text=True)
    except (FileNotFoundError, OSError):
        return None
    return out.stdout if out.returncode == 0 else None


def is_executable(path):
    if path.suffix and path.suffix.lower() not in (".exe", ".out", ".bin"):
        return False
    try:
        with open(path, "rb") as f:
            head = f.read(4)
    except OSError:
        return False
    return any(head.startswith(m) for m in EXECUTABLE_MAGIC)


def junk_of(repo, rel):
    """The build folder or file in `rel` that shouldn't be committed, or None."""
    parts = rel.split("/")
    for i, part in enumerate(parts[:-1]):
        if matches(part, JUNK_DIRS):
            return "/".join(parts[: i + 1]) + "/"
    if matches(parts[-1], JUNK_FILES) or is_executable(repo / rel):
        return rel
    return None


def junk_rows(repo):
    rows = []
    if git(repo, "rev-parse", "--is-inside-work-tree") is not None:
        listed = lambda *a: [f for f in git(repo, "ls-files", "-z", *a).split("\0") if f]
        tracked = {j for f in listed() if (j := junk_of(repo, f))}
        loose = {
            j for f in listed("--others", "--exclude-standard") if (j := junk_of(repo, f))
        } - tracked
        rows += [
            (BAD, j, f'committed: git rm -r --cached "{j}" and add it to .gitignore')
            for j in sorted(tracked)
        ]
        rows += [(WARN, j, "not ignored: add it to .gitignore") for j in sorted(loose)]
    else:
        found = set()
        for dirpath, dirnames, filenames in os.walk(repo):
            rel = Path(dirpath).relative_to(repo)
            for d in [d for d in dirnames if matches(d, JUNK_DIRS) or d == ".git"]:
                if d != ".git":
                    found.add((rel / d).as_posix() + "/")
                dirnames.remove(d)
            found.update(
                j for f in filenames if (j := junk_of(repo, (rel / f).as_posix()))
            )
        rows += [(WARN, j, "not in a git repo: keep it out of git") for j in sorted(found)]
    return rows or [(OK, "(build output, executables)", "nothing that shouldn't be committed")]


# ================================================================ one repo


def locate(repo, folder_arg):
    """The folders to search for P0X / W0X, and the student's Assignments folder."""
    assignments = ci_child(repo, "Assignments")
    if folder_arg:
        scan = (repo / folder_arg).resolve()
        return [scan], assignments
    return [d for d in (assignments, repo) if d], assignments


def find_folders(scan_dirs):
    """{'P01': path, ...}: the first folder for each assignment, in scan order."""
    found = {}
    for d in scan_dirs:
        if not d.is_dir():
            continue
        for c in sorted(d.iterdir()):
            k = assignment_key(c.name) if c.is_dir() else None
            if k and k not in found:
                found[k] = c
    return found


def check_repo(repo, wanted, folder_arg, course):
    """Print the table for one student repo. Return the number of ❌ rows."""
    scan_dirs, assignments = locate(repo, folder_arg)
    folders = find_folders(scan_dirs)
    rel = lambda p: p.relative_to(repo).as_posix()
    rows = []

    if not folder_arg:
        readme = ci_child(assignments, "README.md") if assignments else None
        if readme is None:
            rows.append((BAD, "Assignments/README.md", "missing"))
        else:
            n = sum(words(read(readme) or "").values())
            rows.append(
                (OK, rel(readme), f"{n} words") if n else (BAD, rel(readme), "empty file")
            )

    for name in wanted:
        folder = folders.get(name)
        if folder is None:
            rows.append((BAD, f"{name}/", "folder missing"))
            continue
        where = rel(folder)
        if name.startswith("P"):
            readme = ci_child(folder, "README.md")
            if readme is None:
                rows.append((BAD, f"{where}/README.md", "missing"))
            else:
                status, note = check_readme(
                    readme, course.readme(name), MIN_README_WORDS
                )
                rows.append((status, rel(readme), note))
            status, note = check_code(folder, course.starter(name))
            rows.append((status, f"{where}/ code", note))
            status, note = check_build(folder)
            rows.append((status, f"{where}/ build", note))
        else:
            status, note = check_worksheet(folder, course.worksheet(name))
            rows.append((status, f"{where}/", note))

    junk = junk_rows(repo)
    width = max(len("Item"), *(len(item) for _, item, _ in rows + junk))

    def show(status, item, note):
        print(f"   {status}  {item:<{width}}  {color(note, COLORS[status])}")

    print()
    places = " and ".join(
        (rel(d) + "/") if d != repo else "the top level" for d in scan_dirs
    )
    print(bold(f"📂 {repo.name}") + dim(f"   (searched {places})"))
    print(f'   {"":2}  {"Item":<{width}}  Result')
    print(f'   {"":2}  {"-" * width}  {"-" * 40}')
    for row in rows:
        show(*row)
    print(f'   {"":2}  {bold("Keep out of git")}')
    for row in junk:
        show(*row)

    every = rows + junk
    bad = sum(s == BAD for s, _, _ in every)
    warn = sum(s == WARN for s, _, _ in every)
    good = sum(s == OK for s, _, _ in every)
    summary = f"{good} ok, {warn} to look at, {bad} missing or unfinished"
    print("   " + color(summary, COLORS[BAD if bad else WARN if warn else OK]))
    return bad


# ================================================================ main


def resolve(args):
    """Assignment names from args like 'p01', 'w3', 'p' (all programs), 'w'."""
    every = PROGRAMS + WORKSHEETS
    if not args:
        return every
    wanted = []
    for a in args:
        a = Path(a.rstrip("/\\")).name
        k = assignment_key(a)
        if k in every:
            hits = [k]
        elif a.lower() in ("p", "programs"):
            hits = PROGRAMS
        elif a.lower() in ("w", "worksheets"):
            hits = WORKSHEETS
        else:
            sys.exit(f'{BAD} "{a}" is not one of: {", ".join(every)} (or p / w for all of one kind)')
        wanted += [h for h in hits if h not in wanted]
    return [n for n in every if n in wanted]


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Check a student's 2143 repo for its P01-P04 and W01-W09 folders.",
    )
    parser.add_argument(
        "assignments",
        nargs="*",
        help="which ones: p01, w3, ... or p / w for all programs / worksheets (default: all)",
    )
    parser.add_argument(
        "--repo",
        type=Path,
        action="append",
        help="a student repo (repeat for several; default: the git repo you are in)",
    )
    parser.add_argument(
        "--folder",
        help="search only this folder of the repo for P0X / W0X (default: Assignments/, then the top level)",
    )
    args = parser.parse_args(argv)
    wanted = resolve(args.assignments)

    repos = [r.expanduser().resolve() for r in args.repo or []]
    if not repos:
        top = git(Path.cwd(), "rev-parse", "--show-toplevel")
        repos = [Path(top.strip()).resolve() if top else Path.cwd().resolve()]

    course = Course()
    if not course.available:
        print(
            color(
                f"{WARN} No course Assignments/ folder next to this script: "
                "starter code and blank worksheets can't be recognized.",
                COLORS[WARN],
            )
        )
    elif not shutil.which("pdftotext"):
        print(dim("   (pdftotext not found: PDFs are only compared byte for byte)"))

    failed = 0
    for repo in repos:
        if not repo.is_dir():
            print(f"\n{BAD} Not a folder: {repo}")
            failed += 1
            continue
        if repo == ROOT:
            print(f"\n{BAD} {repo} is the course repo, not a student's. Pass --repo.")
            failed += 1
            continue
        failed += check_repo(repo, wanted, args.folder, course) > 0

    print()
    done = len(repos) - failed
    line = f"{OK if not failed else BAD} {done} of {len(repos)} repo(s) have everything required"
    print(bold(color(line, COLORS[OK if not failed else BAD])))
    print(dim(f"   {OK} ok   {WARN} worth a look   {BAD} missing or unfinished"))
    print(dim("   This checks that the work is there, not that it is correct."))
    return 0 if not failed else 1


if __name__ == "__main__":
    sys.exit(main())
