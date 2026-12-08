# Page headers (2026-12-08)

**Applied 2026-12-08** (centred, with `NTU` on the left). The text below is the proposal.

- `preview.pdf`: the whole book with the new headers
- `headers.png`: the header strip of 9 pages (1, 4, 7, 10, 11, 18, 19, 22, 25)
- `headers.diff`: the change (`content/tex/kactlpkg.sty`, `content/tex/preprocessor.py`)

```bash
git apply doc/headers-2026-12-08/headers.diff
```

## What changes

- **Chapter names.** Each header lists, centred, the chapter(s) on the page in bold, each followed by the files that
  start on that page: `Data structures: RMQ MoQueries · Numerical: PolyInterpolate ...`. Chapters without code on the page
  are named too (`Mathematics`, `Combinatorial`, `Techniques`), and a page with no new file shows the chapter it is
  in. Files are regular weight now (they were bold). "NTU" stays on the left and the page number on the right; the
  centred line keeps the same room on both sides, so it never runs into them. The techniques page shows only
  `Techniques`.
- **Page 1 has a header** (with its page number). Before, the table of contents page had none and its files
  (`macros hash stress interactive`) were listed on page 2.
- **The header is always right.** The old header came from TeX marks, which inside three columns can point past
  the page (KACTL's own comment says so); in this book page 11 would have claimed `Graph`, which starts on page 12.
  Now every file title and chapter heading records its page in the `.aux` file when the page is printed (like
  `\label`), and the next LaTeX run reads it. `make kactl` already runs LaTeX three times. Checked on every page:
  the header lists exactly the files and chapter headings on it.
- **Size.** 9pt; 8pt when that is too wide (the long Geometry pages). If 8pt were still too wide it would wrap to two
  lines (the header has room for that); no page needs it now.
- **Contents title.** It was pulled 24pt up into the (then empty) header area of page 1; it now sits just under the
  header (-12pt). Moving it further down makes the book 27 pages.

Unchanged: 26 pages, 141pt left, 0 overfull boxes, no orphan titles, every page has the same contents as now.

Side fix: the old header code kept its state in `header.tmp` in the repository root, but the cleanup deleted
`build/header.tmp`, so a failed build could leave stale entries. That file is no longer used.
