# Sienne Staigas: SEERC 2026 team reference

Based on [KACTL](https://github.com/kth-competitive-programming/kactl). Latest version: **[team-ref.pdf](team-ref.pdf)**

You don't need to build the PDF yourself. It is rebuilt automatically a few minutes after every edit.

## Editing

- **One file:** open it on GitHub, click the pencil at the top right, make the change and click **Commit changes**.
- **Several files:** press `.` on the repository page to open VS Code in the browser.

The codes are in `content/`, one folder per chapter. The `chapter.tex` in each folder lists which codes are printed, in order:

```latex
\kactlimport{FenwickTree.h}
```

| To do this | Do this |
|---|---|
| Add a code | Put the file in the folder and add a `\kactlimport{...}` line to `chapter.tex` |
| Remove a code | Put `%` at the start of its line in `chapter.tex`. Don't delete the file, we may want it back |
| Change a code | Edit the `.h` or `.py` file |
| Add a formula or a note | Write it in `chapter.tex` as LaTeX |
| Print the Techniques list at the end | Remove the `%` before `\kactlchapter{appendix}` in `content/kactl.tex` |

## Adding a C++ code

```cpp
/**
 * Author: Berk
 * Description: What it does, in a sentence or two. Write underscores as \_.
 * Usage: sort_array(a)
 * Time: O(N \log N)
 */
#pragma once

void sort_array(vector<int>& a) {
	sort(a.begin(), a.end());
}
```

`Author` and `Description` are required, the rest is optional.

## Adding a Python code

The same, but with the description inside `"""`. Keep the `*` at the start of each line:

```python
"""
 * Author: Faruk
 * Description: Reads all the numbers in the input.
 * Time: O(N)
"""
import sys
numbers = list(map(int, sys.stdin.read().split()))
```

Then add `\kactlimport{ReadNumbers.py}` to `chapter.tex`. To print a file as it is, without a description, use `\kactlimport[-l rawpy]{ReadNumbers.py}`.

Python codes can go in `content/various/`.

## Rules

- At most **25 pages, including the cover**. The **Actions** tab shows the page count after each build.
- At most **63 characters** per line, indented with tabs (2 spaces wide in the PDF). Longer lines wrap.
- Only plain English letters in code files. Letters like ç, ğ and ş break the build.
- No macros in the C++ codes. `N`, `MOD`, `n` and `arr[N]` are assumed to be defined.

## If the PDF doesn't update

Open the **Actions** tab. If the last run has a red cross, click it and look at the **Build the PDF** step. The cause is usually a `_`, `%`, `&` or `#` in a `Description`: put a `\` in front of it.

## Building on your own computer (optional)

With `pdflatex` and `python3` installed:

```bash
./build.sh
```
