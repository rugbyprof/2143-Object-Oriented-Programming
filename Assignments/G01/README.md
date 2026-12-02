<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: false
id: G01
name: G01
title: Your Course Repo on GitHub
description: Set up your GitHub repo with your README, an Assignments table, and a folder for each assignment you did
category: Assignments
date_due:
  month: '12'
  day: '04'
  year: 2026
  hour: 11
```

</details>

# G01 — Your Course Repo on GitHub

**Worth 10% of your course grade.**

This assignment is your introduction to GitHub. Your repo is where all of your work for this course lives, and it is how I see that work. G01 grades whether that repo is set up correctly: it has the right layout, the READMEs are filled in, and every assignment folder holds real work of your own.

## What your repo must look like

Your repo should match this layout (or be very close to it):

```text
your-repo/
├── README.md              ← your name, your email, and a photo of you
├── images/
│   └── me.jpg             ← the photo (any name works, as long as README.md shows it)
└── Assignments/
    ├── README.md          ← a table: a link to each assignment and a description of it
    ├── P01/
    │   ├── README.md
    │   └── code files     (.cpp, .hpp, .h — in any subfolders you like, e.g. src/ and include/)
    ├── P02/
    ├── P03/
    ├── P04/
    ├── W01/
    │   └── your answers   (.md, .pdf, .docx, or similar — a clear photo or scan is fine too)
    ├── W02/
    │   ...
    └── W09/
```

- **P01–P04** are programs. Each folder needs a `README.md` written by you, plus your C++ code. Include the `CMakeLists.txt` (or `Makefile`) that builds it.
- **W01–W09** are worksheets. Each folder needs your answers in a document: Markdown, PDF, Word, and similar formats all work.
- Capitalization of folder names doesn't matter: `W01` and `w01` are both fine.

## The rules

> [!IMPORTANT]
> **Only make a folder for work you actually did.**
>
> - **No folder** means you didn't turn that assignment in.
> - **A folder with unfinished work, or with a copy of my work, gets a harsh penalty**, worse than no folder at all. "My work" means the starter code, the blank worksheet, the answer key, or the assignment's README.
>
> If you didn't do an assignment, leave its folder out.

Also keep build output out of your repo: `build/` folders, `.o` files, compiled executables, and `.DS_Store`. Add them to a `.gitignore`.

## Your top-level `README.md`

It must show:

1. **Your name**, as a heading
2. **Your email address**
3. **A photo of you** (a real photo of your face, not an avatar or a logo)

For example:

```markdown
# Your Name

<img src="images/me.jpg" width="200">

- **Email:** your.email@my.msutexas.edu
- **Course:** CMPS 2143 — Object-Oriented Programming, Fall 2026
```

Replace `Your Name` and the email with your own. The checker flags the example text if you leave it in.

> [!TIP]
> GitHub cares about capitalization in file names, even though your laptop may not. If your photo is `Me.JPG`, a link to `images/me.jpg` works on your Mac but shows a broken image on GitHub.

## Your `Assignments/README.md`

It must hold a table with **one row for each assignment folder you have**. Each row needs a link to that folder and a short description of the assignment. For example:

```markdown
# Assignments

| Folder         | Title                          | Description                                             |
| :------------- | :----------------------------- | :------------------------------------------------------ |
| [P01](./P01/)  | Terminal Card Game             | Blackjack with a polymorphic terminal UI (FTXUI)        |
| [W01](./W01/)  | Stacks and Access Control      | Worksheet: public vs. private members, a Stack class    |
| [W02](./W02/)  | Streams, Friends, Constructors | Worksheet: overloading `<<`, friend functions           |
```

Every link must work: no rows for folders you don't have, and no folders missing from the table.

## Check your repo with `check_completed.py`

This folder includes [check_completed.py](./check_completed.py). It looks over your repo the same way I will and lists what is missing, broken, or unfinished. Run it before you submit, and fix every ❌.

1. Clone this course repo, or `git pull` your copy so it's up to date. The checker compares your work with the course's starter code, blank worksheets and answer keys, so it has to run from here.
2. Run it on your repo:

   ```bash
   python3 Assignments/G01/check_completed.py --repo ~/path/to/your-repo
   ```

   Or, from inside your own repo:

   ```bash
   python3 ~/path/to/2143-Object-Oriented-Programming/Assignments/G01/check_completed.py
   ```

   To check only some assignments, name them, e.g. `p01 w03`, or `p` for every program and `w` for every worksheet.

It checks:

| Part                      | What it looks for                                                                                                            |
| :------------------------ | :--------------------------------------------------------------------------------------------------------------------------- |
| `README.md`               | a photo that exists at the path you linked, an email address, and your name in a heading                                     |
| `Assignments/README.md`   | a table with a working link to every assignment folder you have                                                              |
| `P01`–`P04`               | a `README.md` you wrote yourself; C++ code beyond the starter code; a build file; no leftover `TODO` markers                 |
| `W01`–`W09`               | an answer document that isn't the blank worksheet or the answer key, and has answers in it                                   |
| Keep out of git           | build folders, object files, executables, and `.DS_Store` that shouldn't be committed                                        |

Each row gets one of:

| Mark | Meaning                                                                    |
| :--: | :------------------------------------------------------------------------- |
|  ✅  | found, with work of your own in it                                         |
|  🟡  | found, but worth a look                                                    |
|  ❌  | missing or broken, or a folder that is unfinished or a copy: **fix this** |
|  ⚪  | no folder: not turned in                                                   |

> [!NOTE]
> The checker confirms your work is **there**. It can't tell whether the work is **correct**, or whether the photo is really you. A clean run means nothing obvious is missing, not that you'll get full marks.

## Checklist

- [ ] Top-level `README.md` with your name (as a heading), your email, and a photo of you
- [ ] `Assignments/README.md` with a table linking every assignment folder, each with a description
- [ ] A folder for each assignment you did, and **no** folder for any you didn't
- [ ] No unfinished work, and no copies of the starter code, blank worksheets, keys, or assignment READMEs
- [ ] No build output committed
- [ ] `check_completed.py` shows no ❌
- [ ] Everything committed **and pushed** to GitHub
