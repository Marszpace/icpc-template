# TODO (from the team review, `entries - nx_entries.csv`, and the coverage audit)

**State (2026-12-08): ready to print.** The final check (`doc/final-check-2026-12-08/`) is applied, the print colours are darkened, and the book is 26 pages with 17pt free. Its open notes (recursion depth, name clashes, smaller nits) are in `report.html` there.

State (2026-11-11): the book is **25 PDF pages (cover + 24)**; the Danang limit is 26, so there is **one page of room** (about 2.2 columns free on the last body page,
the techniques page is full). Done since 2026-11-09: items 16-19, the new layout, the shorter descriptions (level H, the team's working copy) and the
wild techniques list. `doc/overnight-2026-11-09/` and `doc/overnight-2026-11-10/` are kept for reference (reports, patches, previews, scripts).

## Standing rules (so every item below can be done without asking)
- **Page cap:** the final book must be at most 26 PDF pages (now 25); aim for 26 or fewer with a few lines to spare. Rebuild with `make kactl` after every item and check
  the count (`Output written on build//kactl.pdf (N pages ...)`). If something does not fit, pay for it in this order: cleanup items,
  then the lowest-value new item (move it to "Deferred" here and say so in the report). Never drop an entry the team marked Keep without telling them.
- **Code:** every new or changed code file gets a stress test in `stress-tests/<chapter>/` that is mutation-checked, passes `make test` and
  `LLINT=1 make test` (with `#define int long long`), and `make test-compiles` in both modes. Library rules for both modes: `(int)(x)` not `int(x)`,
  `max<int>(x, 0)` not `max(x, 0)`, wrap `#include <bits/extc++.h>` in `push_macro("int")` / `#undef int` / `pop_macro("int")`, tests use `signed main`.
- **Judge facts:** the judge is Ubuntu 24.04; its Python is CPython 3.12.3 and PyPy 7.3.15 (Python 3.9.18). Both are installed in the working container (`/usr/bin/python3.12`, `/usr/bin/pypy3`), so Python claims are tested on the real interpreters. Python code and notes must work on both (PyPy: no 3.10+ syntax or `math.cbrt`; deep recursion needs a big-stack thread).
- **Text notes:** every formula is checked before it goes in: add a small script to `doc/note-checks/` (python3 or C++, run all with `doc/note-checks/run-all.sh`, not part of `make test`). Build the book with `make kactl < /dev/null` (a LaTeX error otherwise hangs on a prompt) and write `\&` for `&` in `Usage:` lines.
- **Style:** lines at most 63 characters (tab = 2), header with Author / Date / License CC0 / Description / Time / Status; text notes in the
  matching `chapter.tex`, short, formulas over prose. New code uses the macros of `content/contest/macros.cpp` (`rep all sz pb ll pii vi`).
- **After each item:** update this file, `CHANGES-vs-original.md`, `entries - nx_entries.csv`, `summary.md` if conventions change; rebuild
  `kactl.pdf`; commit with the Co-Authored-By / Claude-Session lines and push to `vn-icpc-danang-2026-fill` (`git fetch` first; teammates push too).
- **Team decisions already made:** Aliens trick, Knuth DP and game theory are memorized (not added); Simplex stays cut; `PushRelabel` stays
  (O(V^3) on complete graphs); `LCA.h` stays together with `BinaryLifting.h` (`CompressTree` needs it, O(1) queries); `.bashrc` is cut; the
  optional / nice-to-have ideas at the bottom are skipped for now; nothing from the cut files is added back except what is listed here.

## Ready: spec decided, do these without asking (suggested order)
Cleanup first (frees about 65 lines), then additions, cheapest and most useful first.
1. [x] **Cut `BumpAllocator.h`** (done 2026-11-08) (decided): comment out its import in `content/various/chapter.tex`, add it to the cut table in `CHANGES-vs-original.md`
   and the CSV; the file stays in the repo. Frees about 19 lines.
2. [x] **Drop `DFSMatching.h`** (done: `MinimumVertexCover` uses `hopcroftKarp`; its test keeps `DFSMatching.h` as an oracle for the matching size): point `MinimumVertexCover.h` at `HopcroftKarp.h` (same signature; its stress test already includes it), comment out
   the import of `DFSMatching.h`, record the cut. Frees about 38 lines. Re-run the `MinimumVertexCover` test.
3. [x] **Remove the empty headings** (done: the four headings are commented out, the commented imports stay under them) that print with nothing under them: graph "Fundamentals" and "Coloring", number theory "Fractions",
   geometry "3D" (check in the built PDF that nothing is left under them first).
4. [x] **`lineDistance.h`** (done): remove the mentions of `Point3D` (the 3D files are cut).
5. [x] **`CHANGES-vs-original.md` cut table** (done, corrected: the 8 files turned out to be unprinted in the original KACTL too, so they are noted in a separate sentence, not listed as cuts; totals stay 23 files / 973 lines).
   `Hashing-codeforces`, `MatrixInverse-mod`, `Eratosthenes.h`, `Euclid.java`, `Unrolling`.
6. [x] **Segment tree descent** (done: `maxRight`, 12 lines; mutation-checked in the default, clamp and min tests) (`LazySegTree.h` body, about 10 lines): `template<class F> int maxRight(int l, F f)` returning the largest `r`
   such that `f(query(l, r))` holds (`f(e())` must hold), O(log N), AtCoder style; mention it in the description with a usage line.
   Test against brute force with the default block (sum / max predicates) and with the affine block. The block file stays unchanged.
7. [x] **Lazy implicit treap** (done: `Treap.h` with lazy add / reverse / sum and `go`; `val` is `ll`; new `TreapLazy` test, 10 mutations caught) (`Treap.h`, about +10 to 15 lines): lazy range reverse and range add, with subtree `sum`; keep the existing API
   (`split`, `merge`, `each`, ...); add `push` and make `split` / `merge` call it. Test against a plain `vector` with random operations.
8. [x] **`IntPerm.h`: add integer -> permutation** (done: `IntPerm.h` is now the lexicographic rank, widened to `ll`, with `intToPerm`; order preserving, exact for n <= 20; plus, by the team's choice C, `radixToPerm` / `permToRadix` in `RadixConversion.h`, a bijection between all digit sequences and all permutations; `mulAdd` is shared with `radixconv`) (decided). **It must be an exact bijection with `permToInt`:** `intToPerm(permToInt(p), n) == p`
   for every permutation and `permToInt(intToPerm(r, n)) == r` for every `r < n!`; test exhaustively for n <= 8 and randomly for larger n.
   Note `permToInt` is not order preserving; `intToPerm` has to invert exactly that mapping (about 8 lines). Update the description.
9. [x] **Text: matrix-tree note** (done: Graph / Math subsection, checked by `doc/note-checks/check_graph.py`) (Graph, where the old "Number of Spanning Trees" section was; the stress test `matrix-tree.cpp` still exists):
   Kirchhoff (minor of the Laplacian), directed version (rooted arborescences: in / out degree Laplacian), BEST theorem (number of Eulerian
   circuits), Lindstrom-Gessel-Viennot lemma. About 6 lines.
10. [x] **Text: Garner** (done: Number theory, checked by `check_numbertheory.py`) (Number theory): CRT for many moduli as mixed radix, `x = x1 + x2 m1 + x3 m1 m2 + ...`, the formula for each `x_i` with the
    inverse of `m1 ... m(i-1)` mod `m_i`, evaluate mod `M`; a few lines of code-like pseudocode. About 6-8 lines.
11. [x] **Text: generalized Euler, LTE, linear Diophantine** (done: "Exponents" subsection, and the Diophantine part extends the Bezout text; checked by `check_numbertheory.py`) (Number theory): `a^b mod m` for huge `b` (`b >= log2 m`), lifting-the-exponent lemma
    (odd and `p = 2`), solutions of `ax + by = c` in a range (`x0 + (b/g) t`, counting with floor / ceil). About 6 lines.
12. [x] **Text: ordinary and exponential generating functions** (done: Combinatorial, about 1.1 columns: dictionary table, common series, counting structures, computing; checked by `check_gf.py`) (Combinatorial, the old `???` category): definitions, operations (sum, product /
    binomial convolution, derivative, shift, composition with exp / log), standard series, recipes (sequences `1/(1-A)`, sets `exp(A)`, cycles `log`),
    one or two worked counting examples. About 12-15 lines.
13. [x] **Text: suffix array / suffix automaton identities** (done: Strings, new section; checked by `check_strings.cpp`, which also confirmed that the generalized automaton only needs `last = 0` per string) (Strings): `lcp(i, j)` as a range minimum over the lcp array, distinct substrings
    `n(n+1)/2 - sum lcp`, k-th substring, occurrence counts along suffix links, generalized SAM (reset `last` per string). About 5 lines.
14. [x] **Contest / Various: C++ pitfalls list and `__int128` print** (done, then cut from the book by the team on 2026-11-09: import commented out, `Int128.h` and `check_pitfalls.py` stay; was: Various, new section "C++ pitfalls" with 12 bullets, each reproduced by `doc/note-checks/check_pitfalls.py`; `Int128.h` is a hashed, stress-tested code file; one correction found by the check: `1 << 31` is well defined since C++14, the undefined behaviour starts at `k >= 32`) (about 12 lines): `1 << 31` (use `1LL <<`), `abs(INT_MIN)`, `size() - 1` underflow,
    comparators that are not strict weak orders (`<=` crashes `sort`), negative `%`, printing `-0.0`, `vector<bool>` quirks, `endl` / flush on interactive
    problems, stack limit on deep recursion, uninitialized locals and globals not cleared between tests, `max(int, ll)` mixing, anti-hash tests for
    `unordered_map`; plus a 3-line `__int128` output function (tested).
15. [x] **Python tricks (big integers)** (done: Various, new last section "Python", checked on both judge interpreters, CPython 3.12.3 and PyPy 7.3.15 = Python 3.9.18, by `doc/note-checks/check_python.py`) (Various, text, about 12 lines; the team uses Python mostly for big integers). Include only what is verified
    on the installed Python (3.13); the wiki's `lang/python.md` is a beginner tutorial and is not a source for this: `math.isqrt`, `gcd`, `lcm`, `comb`, `perm`, `factorial`, `prod`, `pow(a, b, m)` and `pow(a, -1, m)`, `divmod`,
    `int.bit_length`, `sys.set_int_max_str_digits(0)` (int <-> str conversion is limited to 4300 digits since 3.11), `decimal` (`getcontext().prec`,
    `sqrt`, `ln`, `exp`, `quantize`, rounding modes), `fractions.Fraction`, fast input via `sys.stdin`, `sys.setrecursionlimit` with a thread for stack.
16. [x] **Lucy_Hedgehog and Du sieve** (done: `Lucy.h` (generic in f and g, pi(1e11) in 0.4 s) and `DuSieve.h` (phi 128-bit and mu, n = 1e10 in 0.3 s) in the Floor blocks section) (Number theory, about 40 lines, pairs with the Floor blocks text): prime counting and prime sums up to about
    1e11 in O(n^(3/4)); prefix sums of phi and mu in about O(n^(2/3)). Test against a sieve up to 1e7 and the known value pi(1e11) = 4118054813.
17. [x] **`polyPow`, `polySqrt`, `polyDivMod` in `PolyOps.h`** (done: `polyPow` for any a and k up to 1e18, `polySqrt` for a[0] = 1, `polyDivMod`; tests extended) (about 20 lines): `polyPow(a, k, n)` must handle leading zeros and huge `k`,
    `polySqrt(a, n)` for `a[0] = 1`, `polyDivMod(a, b)` via `polyInv` of the reversed polynomials. Test against naive O(n^2) versions.
18. [x] **Tests for the gaps** (done 2026-11-09). Audit: 26 printed code files had no test including the real header
    (4 more were only covered by old tests of pasted, slightly different copies: `SolveLinear`, `IntDeterminant`, `SolveLinearBinary`, `SolveLinear2`).
    New tests (22 files, all vs brute force, both modes, mutation-checked: 66 of 69 mutants caught, the other 3 are equivalent):
    `MatrixInverse`, `MatrixInverse-mod` (used by `GeneralMatching`), `Determinant`, `Polynomial`, `PolyInterpolate`, `Integrate`, `HillClimbing`,
    `TernarySearch`, `BiconnectedComponents`, `CompressTree`, `GeneralMatching`, `Manacher`, `DivideAndConquerDP`, `IntervalCover`, `HashMap`,
    `OrderStatisticTree`, `Matrix` (also with `mint`), `phiFunction`, `multinomial`, `linearTransformation`, `kdTree`, `Angle`;
    `SolveLinear.cpp` and `IntDeterminant.cpp` now also test the real headers. No bug found in the library code. Not testable (text only):
    `MinCut`, `MaximumIndependentSet`, `SolveLinear2` (a patch snippet); the contest scripts are tested by `doc/scripts/test-contest-scripts.sh`.
    Notes found on the way: `GeneralMatching.h` needs `MatrixInverse-mod.h`, which is not printed (as in the original KACTL);
    `DivideAndConquerDP.h` stores the cost in a `pii` (truncates without `#define int long long`); `IntervalCover` needs a non-empty input range
    to return anything; `Angle`'s `operator+` asserts if the sum is the origin.

19. [x] **Edit ModInt** (done: the team's `mint<mod>` replaces the old `Mod` in `ModularArithmetic.h`; mod must be a prime below 2^30; postfix `++`/`--` take `signed` so it compiles with `#define int long long`) (the team pasted their template; saved verbatim in `doc/modint-team-template.cpp`). Replace the global-`mod` `struct Mod` in
    `content/number-theory/ModularArithmetic.h` with this `template <int mod> struct mint` (+ `using mi = mint<M>; using vmi = vector<mi>;`), keeping its
    API (`+ - * /`, `+= -= *= /=`, `++ --`, unary `-`, `== != <`, `>> <<`, `fpow`, `inverse`, explicit `int`). Required changes: (1) it has two functional casts,
    `int(a)` in `operator<<` and `int((ll)v * o.v % mod)` in `operator*=`, which **do not compile under `#define int long long`**; write `(int)(...)`, and
    check `-Wconversion` is clean in both modes; (2) the header no longer needs `euclid.h` (inverse is Fermat, so `mod` must be prime; say so); (3) add a
    stress test against plain `%` arithmetic (all operators, negative inputs, `mod - 1`, division, `fpow` with large exponents, `>>`/`<<`) in both modes;
    (4) update the description and usage line (`using mi = mint<998244353>` etc.), and check whether other headers can use it. Fixed `mod` for the
    shared-`mod` item below stays a separate decision (template parameter does not clash with the global `const ll mod` of other headers).
20. [x] **Techniques page** (done 2026-11-11, team decision: go wild, include maybe and niche): `content/appendix/techniques.txt` is now the 180-entry list with one-line hints
    (195 lines, one full page); every source line has a verdict in `doc/overnight-2026-11-10/techniques/techniques-worksheet.md` / `techniques.csv`.
    The smaller lists (essential / core / all) are in the same folder if space is ever needed.

- [x] **Layout report (2026-11-09)** (done: patches 01, 02, 03, 05, 06, the modified 02/04 header, equation spacing (13), 09 (shorter descriptions) and 12 (unwrapped code lines) are applied; 07 (techniques in the same flow) and 08 (no blank lines in code) were not taken; see `doc/overnight-2026-11-09/REPORT.md`. The book is 26 pages with about 1.9 columns free on the last body page and 0.6 column on the techniques page.)

21. [x] **Reduce the descriptions** (done 2026-11-11 at level **H**, the team's choice: the content and hints of G, with facts that belong to one function moved into trailing
    code comments; 36 files got 42 comments; hashes unchanged). Levels G / L / M / H, side by side: `doc/overnight-2026-11-10/descriptions-21.md` and `.csv`.
    **Open:** the team may want to go further (L saves one more page): edit `doc/overnight-2026-11-10/tools/desc21.py` (G, L, M) or `hyb21.py` (H) and apply
    with `tools/apply21.py`. Note: in L, FenwickTree's indexing is only a code comment (the team rule says the description should state it).

## Blocked: needs the team or you (do not start these)
- [x] **Edit Fenwick Trees** (done 2026-11-12, team decision): `FenwickTree2d.h` and its test are removed entirely (they stay in git history); `FenwickTree.h` stays 0-indexed
  with `query(pos)` = sum of `[0, pos)` (the convention of the whole template: 0-based, half-open `[l, r)`), now stated in its description; its test checks `update` / `query`
  against prefix sums and `lower_bound` up to 300 elements (it used to test only `lower_bound` on up to 9; the 2D test was the only other user of `update` / `query`).
- [x] **One shared `mod`** (done 2026-11-11, changed to a convention 2026-11-12 on the team's request): headers use a global `const ll mod` that the solution declares and never define it;
  `mint` is a plain struct (`mi`, `vmi` aliases) with no includes; `ModPow.h` is only `modpow`. NTT has `static_assert((mod - 1) % (1 << 21) == 0)`; `NumberTheoreticTransform`,
  `BostanMori` and `PolyOps` left `skip_headers`. The test prelude and `template.h` declare `mod` (998244353, `-DTEST_MOD` overrides) and tests list moduli with `// TEST_MODS: ...`;
  ModularArithmetic is tested with six primes, NTT with the five primes its comment names (so "same root 62" is checked).
- [ ] **Rework `techniques.txt`** (159 lines, one page, stale after the cuts). Source: the content dump of the OI Wiki translation the team uploaded
  (`oiwiki-content.zip`: 452 markdown pages in 14 sections, 453 `.cpp` examples, 450 `.in` / `.ans` test pairs). **The zip is enough; the live site is
  not needed** (it never resolved from the session, and the `icpc-template` environment created for it can be ignored). The zip also has a ready-made
  `techniques.txt` in our format: **370 lines, 23 sections** (the wiki's whole table of contents; ours is 159 lines), so it has to *shrink* by about 55%
  to stay near one page. Only 66 of our 158 entry names match exactly (different wording). Roughly 78 of its lines are in sections that are mostly
  basic or niche for the team (Sorting 14, Algorithm analysis 3, Basic techniques 13, Topics 5, Miscellaneous 13, Abstract algebra 5, Probability 5,
  Other math 5, Offline algorithms 10, Randomization 5). Licence: the wiki is CC BY-SA 4.0 + SATA, so use it for topic names and as a reference only;
  do not copy its text or code into the book or the repo. Next step (ready, see item 20): a worksheet. Blocked on: the team's marks in the worksheet.

## Deferred / ideas (skipped for now by the team's decision)
Stable marriage, min mean cycle (Karp), Steiner tree DP, tree isomorphism hashing, Lyndon factorization, subset convolution, online (CDQ) convolution,
Mo with updates, circle union area, minimum-area bounding rectangle, 3D formulas as text, Fibonacci / Josephus identities.

## Done
- [x] `troubleshoot.txt` cut from the book (2026-11-09); the file stays, the import is commented out.
- [x] Danang page limit: 26 (25 + cover), confirmed by the team on 2026-11-08.
- [x] Every kept code file matches the new `macros.cpp` and also works with `#define int long long` (`LLINT=1 make test` / `LLINT=1 make test-compiles`).
- [x] `template.cpp` -> `macros.cpp` (macros and typedefs only, new macro `pb`; the define is not in the file).
- [x] `.bashrc` cut (the team uses VS Code); `hash.sh` takes a file (`./hash.sh file.cpp`); `stress.sh` and `interactive.sh` (with tests in
  `doc/scripts/test-contest-scripts.sh`).
- [x] Math: integration by parts deleted, sums reduced to 4th powers, series reduced to ln and sqrt.
- [x] Lazy segment trees merged: `LazySegTreeBlock.h` + `LazySegTree.h` (default block: chmin + add beats), `HLD` ported.
- [x] New code: `RadixConversion.h` (bijective base conversion), `BostanMori.h` (n-th term in O(n log n log k)).
- [x] `make test` 104/104 and `make test-compiles` 152/152, with and without `#define int long long`.
- [x] SOS DP note (Various).
- [x] Additions (2026-12-03, team chose the no-Simplex version of `doc/additions-2026-11-15/`): `MatrixInverse-mod`, `IntegrateAdaptive`, `PolygonUnion`, 3D section, and the new `DominatorTree`, `ChromaticNumber`, `SubsetConvolution`, `CircleUnion`, each stress-tested. Book: 26 pages, at the limit.
- [x] Swap (2026-12-06, team chose variant C of `doc/swap-2026-12-06/`): cut `Polynomial`, `MatrixInverse`, `Determinant`, `Integrate`, `phiFunction`, `PushRelabel` (`GomoryHu` -> `Dinic`), `IntPerm`, `RadixConversion`; added `FracBinarySearch`, `ContinuedFractions`, `Simplex`, `FloorDiv`, `TreeIsomorphism`, `HullWidth`, `KShortestPath`, `MinMeanCycle` (after `EulerWalk`), lens note. Book: 26 pages, 141pt left.
- [x] 2026-12-04 (teammate requests): `BostanMori` is now the general `[x^n] P/Q` (any Q[0] != 0, safe when P becomes empty), the recurrence case is in its description; new `DiscreteRoot.h` (x^k = a mod p). Both stress-tested and mutation-checked. Book: 26 pages, 141pt left.
- [x] Cover pictures (2026-12-08): three pictures around the crest (Endmin above, the Gojos left and right), as tall as the crest.
- [x] Page headers (2026-12-08): centred chapter names with their files, `NTU` left, page number right; page 1 has a header; pages recorded through the `.aux`.
- [x] Rearrangement (2026-12-08, `doc/rearrange-2026-12-08/`): new orders within sections, *Data structures* sections, *Combinatorial* restructured, *Shortest paths* moved after DFS algorithms (with `MinMeanCycle`), italic header labels for text sections. 26 pages, 17pt left.
- [x] Flow benchmark (2026-12-08, `doc/flow-bench-2026-12-08/`): `PushRelabel` stays cut; Dinic's comment now says skipping scaling is often faster.
- [x] Syntax highlighting (2026-12-03): VS Code Light+ with black variables (scheme 02 of `doc/highlighting-2026-11-15/`); `\kactlhighlighting` in `content/kactl.tex`.
