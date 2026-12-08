# Final check before printing (2026-12-08)

Status: **applied** (team approval, 2026-12-08), on top of the print-colour commit 9060439. Gaps: the team chose to add nothing except parity on the rollback DSU, which `UnionFindRollback.h` already has (`par`, `join(a, b, w)`).

- `report.html`: the merged review for the team (also published as an artifact page).
- `fixes.diff`: every fix as applied (44 files, on top of 9060439). The book after it: 26 pages, 17pt free.

With the patch applied, `make test` and `make test-compiles` pass, with and without `LLINT=1`.

## Main findings

Bugs fixed in the patch:
- **Table of contents:** chapter page numbers were wrong when a chapter heading moved to a new page.
- **HalfPlane:** gave wrong areas with large coordinates.
- **CircleUnion:** gave wrong areas for near-duplicate circles.
- **ModSqrt:** does not compile with its printed include.
- **Hashing:** `ull` typedef clash with other files, and a fixed base.
- **SubsetConvolution:** used 552 MB at n = 20.
- **fdiv:** ambiguous with glibc's `fdiv`.
- **NTT:** wrong size bound.
- **Stirling / Bernoulli text:** typos.
- **Slope trick note:** missing the update of m.
- **Garner pseudo-code:** missing reductions.
- **FracBinarySearch / PersistentSegmentTree:** Usage lines that fail.
- **GeneralMatching:** self-loops not skipped.
- **GlobalMinCut / SegmentTree:** sentinels wrong under LLINT or for `T = ll`.
- **LazySegTree:** crashes on n = 0.
- **LinearRecurrence:** out-of-bounds write on an empty `tr`.
- **AhoCorasick:** default alphabet was uppercase.

About 40 descriptions were clarified. Coverage gaps from about 300 past Vietnamese problems (2018–2026) are listed in `report.html`; none are added yet.
