<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: A01
name: A01
title: GitHub Assignment
description: Register with GitHub and create a course repository
category: Assignments
date_due:
  month: 1
  day: 21
  year: 2027
  hour: 2359
```

</details>

<!-- <details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W02
name: W02
title: Array-Based Lists & Big-O
description: ArrayStack, ArrayDeque, Big-O/Omega/Theta, counting loops, brute force
category: Assignments
date_due:
  month: 2
  day: 1
  year: 2027
  hour: 1530
```

</details>
 -->


# A01 — GitHub Assignment

## Set Up Your GitHub Account and Course Repository

|              |                                                                      |
| :----------- | :------------------------------------------------------------------- |
| **Due**      | Thursday, January 21, by 11:59 p.m.                                  |
| **Points**   | 100                                                                  |
| **Submit**   | Your repository URL, wherever your instructor tells you to submit it |
| **Time**     | About 30 to 45 minutes                                               |
| **You need** | A web browser. No installs, no command line.                         |

---

## Why You're Doing This

- **All of your work goes here.** Notebooks, quizzes and worksheets for this course all go into your own GitHub repository.
- **Your instructor checks it.** The repository is how your instructor sees what you've finished, so it must be set up correctly, and **named correctly**, from day one.
- **Stuck?** See [Common Problems](#common-problems) near the end.

## What You'll Have When You're Done

-  [ ] A **GitHub account**, with your **school email verified**
-  [ ] A **public repository** whose name starts with your **course number**
- [ ] A **`README.md`** file in that repository that shows your **name, course, email and a photo** of you
- [ ] The repository's **URL submitted**

---

## Part 1 — Create a GitHub Account

1. Go to **<https://github.com/signup>**.
2. Enter your **school email address**.
   - Your instructor matches your work to you by this address.
   - The GitHub Student Developer Pack ([optional, below](#optional-the-github-student-developer-pack)) needs it.
3. Make a **strong password** that you don't use anywhere else.
4. Choose a **username**. Pick it carefully: it's in the address of everything you make, and **future employers may see it**.

   | ✅ Good usernames   | ❌ Usernames to avoid | Why to avoid them                                      |
   | :----------------- | :------------------- | :----------------------------------------------------- |
   | `aeinstein`        | `xX_Gr8Coder_Xx`     | Hard to take seriously on a résumé                     |
   | `albert-einstein`  | `aeinstein_2143`     | Tied to one course; you'll keep this account for years |
   | `alberteinstein42` | `msu_student_fall26` | Tied to one school or term                             |
   | `a-einstein-dev`   | `qwerty12345`        | Says nothing about who you are                         |

   A good username is **close to your real name**, **short**, **easy to spell**, and something you'd be fine putting on a résumé.

5. Finish the **puzzle or check** GitHub shows you, then enter the **launch code** GitHub emails to you. This verifies your email address.
6. If GitHub asks some **"personalize your experience"** questions, you can skip them.

### ✔️ Check Your Email Is Verified

- Open your email settings at **<https://github.com/settings/emails>**.
- Your school email should be listed with **no "Unverified" label** next to it.
- If it says **Unverified**, click **Resend verification email** and click the link in that email.

> [!TIP]
> Your school email goes away after you graduate. Once your account works, **add a personal email** on that same settings page and verify it too, so you never get locked out.

> [!NOTE]
> **Two-factor authentication (2FA):** at some point GitHub will ask you to turn on 2FA (a code from an app on your phone each time you sign in). That's normal. Follow the prompts, and **save your recovery codes** somewhere safe.

### Optional: The GitHub Student Developer Pack

As a student you can get **free GitHub Pro** and free access to many developer tools. It **isn't required** for this course, but it's worth having.

- **See what's included:** <https://education.github.com/pack>
- **How to apply:** [Apply to GitHub Education as a student](https://docs.github.com/en/education/about-github-education/github-education-for-students/apply-to-github-education-as-a-student)
- You'll need your **verified school email**, and you may be asked for a **photo of your student ID**.
- Approval can take **a few days**, so don't wait on it to finish this assignment.

📖 **Official help:** [Creating an account on GitHub](https://docs.github.com/en/account-and-profile/how-tos/account-management/creating-an-account-on-github) · [Verifying your email address](https://docs.github.com/en/account-and-profile/how-tos/email-preferences/verifying-your-email-address) · [Configuring two-factor authentication](https://docs.github.com/en/authentication/securing-your-account-with-two-factor-authentication-2fa/configuring-two-factor-authentication)

---

## Part 2 — Create Your Course Repository

A **repository** (or **"repo"**) is a project folder that lives on GitHub. You'll have **one repo for this course**.

### The Naming Rule

Your repository name **must**:

- **Start with your course number** (the 4 digits).
- Have an **underscore `_`** after the number, then a **short course name**.
- Contain **no spaces**.

| Course                                 | Use this name     |
| :------------------------------------- | :---------------- |
| CMPS 2143: Object-Oriented Programming | `2143_oop`        |
| CMPS 3013: Algorithms                  | `3013_Algorithms` |

| ✅ Good            | ❌ Bad           | What's wrong                                          |
| :---------------- | :-------------- | :---------------------------------------------------- |
| `2143_oop`        | `oop_2143`      | Course number isn't first                             |
| `2143_OOP`        | `2143 oop`      | Has a space (GitHub quietly changes it to `2143-oop`) |
| `3013_Algorithms` | `Algorithms`    | No course number at all                               |
| `3013_algorithms` | `CMPS3013`      | Doesn't start with the 4 digits, and no course name   |
|                   | `my-first-repo` | Your instructor can't tell which course it's for      |

**Capital or lowercase letters are fine.** Just don't add anything before the course number.

### Create It

1. **Sign in** to GitHub. In the top-right corner click the **+** button, then **New repository**.
2. **Owner:** leave it as your own username.
3. **Repository name:** type your course repo name, for example `2143_oop`.
4. **Description** (optional): something like *Coursework for CMPS 2143, Spring 2027*.
5. Choose **Public**. This is **required**: your instructor's checker can't see private repositories.
6. Turn on **Add a README** (on some versions of the page it's a checkbox labeled **Add a README file**). This creates the `README.md` file you'll edit in Part 3.
7. Leave **.gitignore** and the **license** set to **None**.
8. Click **Create repository**.

You're now on your repo's main page. The address in your browser bar looks like this:

```text
https://github.com/YOUR-USERNAME/2143_oop
```

**That address is what you'll submit at the end.**

📖 **Official help:** [Creating a new repository](https://docs.github.com/en/repositories/creating-and-managing-repositories/creating-a-new-repository) · [Setting repository visibility](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/managing-repository-settings/setting-repository-visibility)

---

## Part 3 — Write Your README

- A **README** is the front page of a repository. GitHub shows it automatically under the list of files. Yours **introduces you to your instructor**.
- The file is named **`README.md`**. The **`.md`** means it's written in **Markdown**, a simple way to format text with symbols. For example, a line that starts with `##` becomes a big heading.

### 3a. Add Your Photo to the Repository

You need a photo of yourself in which **your face can be clearly seen**: a **head-and-shoulders shot**, **facing the camera**, in **decent light**. Your instructor uses it to put a name to a face.

**Not allowed:**

- ❌ Sunglasses
- ❌ A cartoon avatar
- ❌ A group photo
- ❌ A picture taken from across the room

**Before uploading:**

- Use a **`.jpg` or `.png`** file. iPhone photos are often **`.heic`**, which **won't display on GitHub**. Convert it first, or take a screenshot of it, which saves as `.png`.
- **Rename the file** to something simple, **with no spaces**, for example `me.jpg` or `einstein.jpg`.

There are **two ways** to get the photo into your README. **Option A is recommended.**

#### Option A (recommended): Put the Photo in an `images` Folder

GitHub can't make an empty folder, so you create the folder by creating a small file inside it first.

1. On your repo's main page, click **Add file → Create new file**.
2. In the file name box, type **`images/`** (with the slash). GitHub turns `images` into a folder. Then type **`placeholder.md`** after it.
3. In the big text area type anything, for example *This folder holds images.*
4. Click **Commit changes...**, then **Commit changes** in the box that pops up.
5. You're now inside the `images` folder. Click **Add file → Upload files**.
6. **Drag your photo** onto the page (or click **choose your files**).
7. Click **Commit changes**.
8. Go back to the repo's main page by **clicking the repo name** at the top.

Your photo now lives at `images/me.jpg` (with your file name). That **relative path**, meaning a path that starts from the top of your repo, is your image link:

```html
<img src="images/me.jpg" width="200">
```

> [!IMPORTANT]
> The path is **case-sensitive**: `images/Me.JPG` and `images/me.jpg` are different files. Copy the name **exactly** as GitHub shows it.

📖 **Official help:** [Creating new files](https://docs.github.com/en/repositories/working-with-files/managing-files/creating-new-files) · [Adding a file to a repository](https://docs.github.com/en/repositories/working-with-files/managing-files/adding-a-file-to-a-repository)

#### Option B: Drag the Photo Into the Editor

- When you're editing the README ([step 3b](#3b-edit-readmemd) below), you can **drag your photo straight into the text area**.
- GitHub uploads it and pastes in some text containing a long link that starts with `https://github.com/user-attachments/assets/...`.
- That pasted text may look like `![me](https://...)` or like `<img ... src="https://...">`. Either way:
  1. **Copy just the link** (the part starting with `https://`).
  2. **Delete the rest** of what was pasted.
  3. Put the link inside your **own `<img>` tag**:

```html
<img src="https://github.com/user-attachments/assets/1a2b3c..." width="200">
```

### 3b. Edit README.md

1. On your repo's main page, click **`README.md`** in the file list.
2. Click the **pencil icon** (✏️, **Edit this file**) near the top right of the file.
3. **Delete everything** in the file, then copy in this block:

```md
## Student Name

#### Course Name

#### Email: albert.einstein@yahoo.com

#### Self Image (One in which their face can be seen)

<img src="link to image" width="200">
```

4. **Replace each placeholder** with your own details:

| Replace this                | With                    | Example                                   |
| :-------------------------- | :---------------------- | :---------------------------------------- |
| `Student Name`              | Your full name          | Albert Einstein                           |
| `Course Name`               | Course number and title | 2143 Object-Oriented Programming          |
| `albert.einstein@yahoo.com` | Your email              | albert.einstein@msutexas.edu              |
| `link to image`             | Your own image          | The link from 3a, such as `images/me.jpg` |

5. Click the **Preview** tab at the top of the editor to see how it will look.
   - Your **name** should be a **large heading**.
   - The **other lines** should be **smaller headings**.
   - Your **photo** should appear.

**A finished README looks like this:**

> ## Albert Einstein
>
> #### 2143 Object-Oriented Programming
>
> #### Email: albert.einstein@school.edu
>
> #### Self Image
>
> *(your photo appears here, 200 pixels wide)*

### What the Symbols Mean

- **`##` and `####` are headings.** More `#` signs make a smaller heading.
- **There must be a space after the `#` signs.** `## Albert` is a heading; `##Albert` is just text with pound signs in it.
- **The blank lines between lines matter.** Keep them.
- **`<img src="..." width="200">`** is a small piece of HTML, which Markdown on GitHub allows.
  - **`src`** says where the picture is.
  - **`width="200"`** makes the picture 200 pixels wide, about the size of a small profile photo. The height adjusts automatically so the picture isn't stretched.
  - **Don't add a height, and don't drop the width,** or a phone photo will fill the whole page.

📖 **Official help:** [Basic writing and formatting syntax (Markdown)](https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax) · [About READMEs](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-readmes) · [Editing files](https://docs.github.com/en/repositories/working-with-files/managing-files/editing-files)

---

## Part 4 — Commit Your Changes and Check the Result

Editing a file on GitHub **doesn't save it until you commit**. A **commit** is a saved snapshot of your files, with a short message saying what changed.

1. Click the green **Commit changes...** button.
2. In the box that pops up, change the **commit message** to something that describes what you did, for example *Add my info and photo to README*.
3. Leave **Commit directly to the `main` branch** selected.
4. Click **Commit changes**.

### ✔️ Check That It Worked

- **Go to the main page:** click your repo name at the top of the page.
- **Scroll down** below the file list. Your README should be shown there with:
  - your **name** as a big heading
  - your **course and email** as smaller headings
  - your **photo**, small (about 200 pixels wide), with your face clearly visible
- **Check that your repo is public:** open your repo's URL in a **private or incognito browser window**, where you're not signed in.
  - If you see your README there, your instructor can see it too.
  - If you get a **404 "Page not found"**, the repo is private: see [Common Problems](#common-problems).
- **Something looks wrong?** Click the pencil icon again, fix it, and commit again. You can commit as many times as you like.

---

## Part 5 — Submit

Submit the **URL of your repository**, for example:

```text
https://github.com/aeinstein/2143_oop
```

> [!WARNING]
> Submit the repo's **main page**, **not** a link to the `README.md` file, an image or your profile page.

---

## Final Checklist

- [ ] I can sign in to GitHub, and my **school email shows as verified**.
- [ ] My repo name **starts with my course number**, then **`_`**, then the course name, with **no spaces**.
- [ ] My repo is **public** (I checked in a private/incognito window).
- [ ] **`README.md` is at the top level** of the repo, not inside a folder.
- [ ] The README shows my **name**, my **course**, my **email** and a **photo where my face is visible**.
- [ ] The photo is displayed at **`width="200"`**.
- [ ] I **submitted my repo's URL**.

---

## Grading Rubric

| Criterion                                                               |  Points |
| :---------------------------------------------------------------------- | ------: |
| GitHub account exists with a sensible username                          |      10 |
| Repo name starts with the course number, uses `_`, has no spaces        |      15 |
| Repo is public                                                          |      10 |
| `README.md` is named exactly that and sits at the top level of the repo |      15 |
| Name heading (`##`) with the student's name                             |      10 |
| Course heading (`####`) with course number and name                     |      10 |
| Email heading (`####`) with a working email                             |      10 |
| Photo displays, the face is clearly visible, `width="200"` is used      |      15 |
| Correct repo URL submitted                                              |       5 |
| **Total**                                                               | **100** |

---

## Common Problems

### My image doesn't show (I see a broken-image icon or just the alt text)

- **The path doesn't match the file exactly.** `images/me.jpg` is not the same as `images/Me.JPG` or `Images/me.jpg`. Click into your `images` folder and copy the name exactly as GitHub shows it.
- **The file name has spaces.** Upload it again with a name like `me.jpg`.
- **The file is `.heic`** (common from iPhones). Convert it to `.jpg` or `.png` and upload it again.
- **You used a path on your own computer,** like `C:\Users\...` or `/Users/...`. GitHub can't see your computer. Upload the photo to the repo ([Option A](#option-a-recommended-put-the-photo-in-an-images-folder)) or drag it into the editor ([Option B](#option-b-drag-the-photo-into-the-editor)).
- **You used a share link** from Google Drive, iCloud, OneDrive or social media. Those links open a web page, not the image file itself. Use Option A or B instead.
- **You left the placeholder text in:** the `src` still says `link to image`.

### My instructor (or an incognito window) gets "404 – Page not found"

- **Your repo is private.** Go to your repo, click **Settings** (the gear tab), scroll to the **Danger Zone** at the bottom, click **Change visibility → Change to public**, and confirm.

### The README isn't shown on my repo's main page, or it shows as plain text

- **The file must be named exactly `README.md`.** Not `readme.txt`, `README.md.txt`, `README` or `README .md`. To rename it, open the file, click the pencil icon, and fix the name in the box at the top.
- **It must be at the top level of the repo,** not inside `images/` or another folder. If it's in the wrong place, edit the file and delete the folder part of the name in the name box (click at the start of the name box and press **Backspace** until the folder is gone), then commit.

### My headings show up as `##` with pound signs

- **Put a space after the `#` signs:** `## Albert Einstein`, not `##Albert Einstein`.

### I named my repo wrong

- Go to **Settings** in your repo. At the top, under **Repository name**, type the correct name and click **Rename**. Then **submit the new URL**.

### I'm not getting the verification email

- **Check your spam or junk folder**, then use **Resend verification email** at <https://github.com/settings/emails>.
- School email systems sometimes **delay outside mail** for a few minutes.

---

## Glossary

| Term                  | Meaning                                                                                                                                                  |
| :-------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Repository (repo)** | A project folder stored on GitHub. It holds your files and the history of every change to them.                                                          |
| **Commit**            | A saved snapshot of your changes, with a short message describing them. On GitHub, nothing is saved until you commit.                                    |
| **README**            | A file named `README.md` that GitHub shows on a repo's main page. It explains what the repo is, or in this course, who you are.                          |
| **Markdown**          | A simple formatting language. Symbols like `#` (headings), `**bold**` and `-` (bullet points) become formatted text. Files ending in `.md` are Markdown. |
| **Public / private**  | A public repo can be seen by anyone with the link. A private one only by you and people you invite.                                                      |
| **Relative path**     | A file location that starts from the top of your repo, like `images/me.jpg`, instead of a full web address.                                              |

---

## Want More Practice? (Optional)

- **[Hello World](https://docs.github.com/en/get-started/using-github/hello-world):** GitHub's own beginner walkthrough, also done entirely in the browser.
- **[GitHub Skills: Introduction to GitHub](https://github.com/skills/introduction-to-github):** an interactive, hands-on course that runs inside a repo of your own.
- **[All GitHub Skills courses](https://skills.github.com/):** more free, short courses for later.
- **[GitHub glossary](https://docs.github.com/en/get-started/learning-about-github/github-glossary):** every GitHub term, explained.

---

> [!NOTE]
> **A note on privacy:** your repo is public, so anyone with the link can see your name, email and photo. If you have a concern about that, talk to your instructor **before the due date**.
