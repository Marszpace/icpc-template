# Changes compared to the original KACTL

"Original" is `main` of this repository, i.e. the default KACTL book. Everything below is about what is
**printed in `kactl.pdf`**; cut files stay in the repository (only their `\kactlimport` line is commented out),
so they can be turned back on in the `chapter.tex` of their directory.

`LinearSieve.h` is printed again (team edit 2026-11-13; it was in the cut list before). The book is now **26 PDF pages (cover + 25)**, exactly the Danang limit, after the team cut *C++ pitfalls* and `Int128.h` (2026-11-09), changed the layout and shortened the descriptions (2026-11-11), and added 10 files on 2026-12-03 (below; `doc/additions-2026-11-15/`). 17pt is free (after the 2026-12-08 rearrangement); the techniques page is full. Since 2026-12-03 the code is printed with **syntax highlighting** (see *Syntax highlighting* below).

## Added to the book

| Chapter | File | Lines (whole file) | Note |
|---|---|---:|---|
| data-structures | `LazySegTreeBlock.h` + `LazySegTree.h` | 38 + 59 | one lazy segment tree: edit block (default: range chmin + add, sum/max/count, segment tree beats) + fixed body; replaces `LazySegmentTree` and the old generic `LazySegTree`; `HLD` uses it; `maxRight(l, f)` descends the tree in O(log N) |
| data-structures | `PersistentSegmentTree.h` | 49 |  |
| data-structures | `DynCon.h` | 45 |  |
| data-structures | `LiChao.h` | 44 |  |
| geometry | `LineProjectionReflection.h` | 21 | existing file, was commented out |
| geometry | `CircleLine.h` | 24 | existing file, was commented out |
| geometry | `HalfPlane.h` | 49 |  |
| geometry | `MinkowskiSum.h` | 33 |  |
| geometry | `ManhattanMST.h` | 38 | existing file, was commented out |
| geometry | `RectangleUnion.h` | 44 |  |
| graph | `Dinic.h` | 53 | existing file, was commented out (replaces `EdmondsKarp`) |
| graph | `BlockCutTree.h` | 40 |  |
| graph | `CentroidDecomposition.h` | 35 |  |
| graph | `DsuOnTree.h` | 43 |  |
| number-theory | `PrimitiveRoot.h` | 30 |  |
| number-theory | `DiscreteRoot.h` | 20 | 2026-12-04, new: x^k = a mod prime p via `primitiveRoot` + `modLog`; all roots in the description |
| number-theory | `ExLucas.h` | 59 | binomial mod any m |
| number-theory | `Lucy.h` | 37 | prime counting / prime sums for all n/i in O(n^(3/4)), generic in f(p) and the prefix sum g(v) |
| number-theory | `DuSieve.h` | 56 | prefix sums of phi (128 bit) and mu for all n/i in O(n^(2/3)) |
| numerical | `BostanMori.h` | 27 | [x^n] P(x)/Q(x) in O(d log d log n) (NTT, mod 998244353); the description says how to get P and Q for a linear recurrence. General form since 2026-12-04 (teammate's request; it used to take `linearRec`'s arguments) |
| numerical | `LagrangeInterpolation.h` | 34 |  |
| numerical | `SolveLinearMod.h` | 43 |  |
| numerical | `XorBasis.h` | 44 |  |
| numerical | `PolyOps.h` | 87 | now also `polyPow` (any a, k up to 1e18), `polySqrt` (a[0] = 1) and `polyDivMod` |
| strings | `PalindromicTree.h` | 39 |  |
| strings | `SuffixAutomaton.h` | 47 | new; replaces `SuffixTree` |
| various | `IntervalMap.h` | 39 | new; replaces `IntervalContainer` (with `bool` values it does the same job) |
| numerical | `MatrixInverse-mod.h` | 50 | 2026-12-03; `GeneralMatching` includes it, but it was not printed (not in the original KACTL either) |
| numerical | `IntegrateAdaptive.h` | 30 | 2026-12-03, was cut; adaptive Simpson for kinks where `Integrate` fails; new test |
| numerical | `SubsetConvolution.h` | 28 | 2026-12-03, new: ranked zeta transform, mod `mod` |
| graph | `DominatorTree.h` | 51 | 2026-12-03, new: Lengauer-Tarjan |
| graph | `ChromaticNumber.h` | 29 | 2026-12-03, new: inclusion-exclusion, O(2^n n) |
| geometry | `CircleUnion.h` | 46 | 2026-12-03, new: area of a union of circles (Green's theorem) |
| geometry | `PolygonUnion.h` | 47 | 2026-12-03; was in the repository and tested, but not printed (not in the original KACTL either) |
| geometry | `Point3D.h`, `3dHull.h`, `PolyhedronVolume.h` | 41 + 62 + 14 | 2026-12-03, were cut; new *3D* section; new test against brute force |
| number-theory | `FracBinarySearch.h`, `ContinuedFractions.h` | 36 + 32 | 2026-12-06, were cut; Stern-Brocot search and best rational approximation; *Fractions* section printed again |
| numerical | `Simplex.h` | 83 | 2026-12-06, was cut; stress-tested since 2026-11-15 |
| number-theory | `FloorDiv.h` | 19 | 2026-12-06, new: `fdiv` / `cdiv` for any signs, exact `isqrt` |
| graph | `TreeIsomorphism.h` | 32 | 2026-12-06, new: AHU ids (deterministic), `centers` |
| geometry | `HullWidth.h` | 31 | 2026-12-06, new: rotating calipers, min width and min-area bounding rectangle |
| graph | `KShortestPath.h` | 63 | 2026-12-06, new: Eppstein, k shortest walks, persistent leftist heaps; new *Shortest paths* section |
| graph | `MinMeanCycle.h` | 30 | 2026-12-06, new: Karp, exact fraction |
| | **46 files** | **1901** | |

Also new in the book, as text notes (no code):

- Graph: *Flows with lower bounds* (incl. min flow, convex edge costs) and *Min cut models*
  (closure, vertex cover, independent set, path cover, Dilworth) and *Segment tree graph*
- Number theory: *Floor blocks*
- Math: *Lattice polygons* (Pick's theorem)
- Graph: *Spanning trees, Euler circuits, disjoint paths* (matrix-tree theorem with the directed conventions, BEST theorem, Lindstrom-Gessel-Viennot lemma)
- Number theory: *Garner's algorithm*, *Exponents* (generalized Euler, lifting the exponent), and the linear Diophantine part added to the Bezout text (also fixes its "a != " typo)
- Strings: *Suffix array and automaton facts* (lcp by range minimum, distinct / k-th substring, longest common substring, generalized automaton)
- Combinatorial: *Generating functions* (about one column: dictionary, common series, counting structures, computing)
- Various: *Python* (big integers, `math`, `decimal`, recursion; checked on the judge's CPython 3.12.3 and PyPy 7.3.15)
- All formulas of these notes are checked by the scripts in `doc/note-checks/` (`run-all.sh`, not part of `make test`)
- Contest: `stress.sh` (stress loop with optional brute force / checker) and `interactive.sh` (interactor wired with fifos; one test or stress mode with a generator; commented-out `tee` transcript), 38 lines
- Various / dynamic programming: *Slope trick*
- Various / dynamic programming: *Sum over subsets (SOS DP)* (definition, recurrence, in-place loop, supersets, inverse); replaces the one-line "sums of subsets" bit hack

## Cut from the book

| Chapter | File | Lines (whole file) | Note |
|---|---|---:|---|
| data-structures | `SubMatrix.h` | 27 |  |
| data-structures | `HashMap.h` | 20 | team edit 2026-11-13 (stress-tested; the file and its test stay) |
| combinatorial | Factorial table (`factorial.tex`) | 10 | team edit 2026-11-13 |
| various | `Int128.h` | 21 | printing for `__int128`; team: known by heart (kept as file, stress-tested, used by the DuSieve test) |
| geometry | `FastDelaunay.h` | 106 |  |
| geometry | `sphericalDistance.h` | 23 |  |
| graph | `EdmondsKarp.h` | 47 | replaced by `Dinic` |
| graph | `EdgeColoring.h` | 46 |  |
| numerical | `PolyRoots.h` | 35 |  |
| numerical | `GoldenSectionSearch.h` | 33 |  |
| numerical | `Tridiagonal.h` | 61 |  |
| strings | `SuffixTree.h` | 65 | replaced by `SuffixAutomaton` |
| various | `IntervalContainer.h` | 34 | replaced by `IntervalMap` |
| various | `ConstantIntervals.h` | 32 | niche |
| various | `FastKnapsack.h` | 27 | niche optimisation |
| various | `FastMod.h` | 23 |  |
| various | `SmallPtr.h` | 22 |  |
| various | `BumpAllocatorSTL.h` | 25 |  |
| various | `SIMD.h` | 57 |  |
| numerical | `Polynomial.h` | 25 | team 2026-12-06: its only user, `PolyRoots`, is cut |
| numerical | `MatrixInverse.h` | 46 | team 2026-12-06: real inverses are rare (`MatrixInverse-mod` stays) |
| numerical | `Determinant.h` | 26 | team 2026-12-06: `IntDeterminant` (mod p) is the one used |
| numerical | `Integrate.h` | 17 | team 2026-12-06: `IntegrateAdaptive` does the same |
| number-theory | `phiFunction.h` | 19 | team 2026-12-06: `LinearSieve` already fills `tot` |
| graph | `PushRelabel.h` | 60 | team 2026-12-06: `Dinic` stays; `GomoryHu` now uses `Dinic` |
| combinatorial | `IntPerm.h` | 29 | team 2026-12-06: `OrderStatisticTree` makes it a few lines |
| combinatorial | `RadixConversion.h` | 58 | team 2026-12-06 (our own addition): use Python if it is needed |
| | **27 files** | **994** | |

Also in the repository but **not printed in the original KACTL either** (so they are not cuts): `UnionFind.h`,
`DelaunayTriangulation.h`, `Euclid.java`, `Unrolling.h` (their imports are commented out in the original `chapter.tex`),
and `Eratosthenes.h`, `Hashing-codeforces.h` (no import at all).

Kept on purpose although they were candidates: `GomoryHu`, `GlobalMinCut`, `HillClimbing`, `CircleTangents`,
`LinkCutTree`, `DirectedMST`, `GeneralMatching`.

## Removed after the team review (2026-10-30)

The team went through every entry (`entries - nx_entries.csv`); these were judged too trivial or already memorized.
As above, code files stay in the repository with the `\kactlimport` line commented out; the text sections are deleted from `chapter.tex`.

| Chapter | Entry | Lines | Reason |
|---|---|---:|---|
| contest | `.vimrc` | 6 | no vim user |
| contest | `.bashrc` | 3 | the team uses VS Code, which does not use it |
| contest | `troubleshoot.txt` | 52 | team decision 2026-11-09 (generic checklist; frees a column) |
| math | Equations | 7 | elementary |
| math | Recurrences | 3 | can be derived |
| math | Spherical coordinates | 5 | memorized |
| math | Probability theory, Discrete / Continuous distributions, Markov chains | 50 | memorized |
| combinatorial | `Binomial.h` | 23 | trivial |
| combinatorial | Sprague-Grundy (whole *Games* section) | 5 | trivial |
| graph | `BellmanFord.h`, `FloydWarshall.h`, `TopoSort.h` | 83 | trivial |
| graph | Number of Spanning Trees | 4 | trivial |
| various | `LIS.h`, `KnuthDP.h` | 36 | trivial |
| various | `FastInput.h` | 29 | optimisation, never used |
| various | Aliens trick, Digit DP | 5 | trivial |
| various | `BumpAllocator.h` | 19 | nothing printed uses it any more (since `LazySegTree` replaced `LazySegmentTree`); team decision 2026-11-08 |
| graph | `DFSMatching.h` | 38 | `HopcroftKarp` is faster with the same interface; `MinimumVertexCover` now uses it (team decision 2026-11-08) |
| data-structures | `LazySegmentTree.h` | 66 | merged into `LazySegTree` (file deleted; the generic tree with an edit block does the same, `HLD` ported) |

Still open (edit / merge / undecided): see `TODO.md`.

## Existing files that were modified

| File | Change |
|---|---|
| `content/data-structures/Treap.h` | lazy range add and reverse with subtree sums (`go(t, l, r, f)`, `Node::app`, `push`); `val` is now `ll`; the old API (`split`, `merge`, `ins`, `each`, `move`) is unchanged and its test still passes |
| `content/graph/GomoryHu.h` | uses `Dinic` instead of `PushRelabel` (2026-12-06, when `PushRelabel` was cut) |
| `content/combinatorial/IntPerm.h` | `permToInt` is now the lexicographic rank (order preserving), widened to `ll` (the old `int` version overflowed from n = 13), exact for n <= 20, plus its exact inverse `intToPerm` |
| `content/number-theory/ModularArithmetic.h` | replaced by the team's `mint` (prime `mod` below 2^30, Fermat inverse; no longer a template since 2026-11-11: it uses the global `const ll mod` that you declare; the old euclid-based `Mod` also inverted modulo composites); postfix `++` / `--` take `signed` so that it builds with `#define int long long` |
| `content/data-structures/UnionFindRollback.h` | optional parity argument `join(a, b, w)` and `par(x)`; old calls behave as before (`DirectedMST` test passes) |
| `content/contest/template.cpp` -> `macros.cpp` | removed `cin.exceptions(cin.failbit);` (it makes `while (cin >> x)` throw at EOF); then renamed to `macros.cpp` and reduced to the macros and typedefs: no `#include <bits/stdc++.h>`, no `using namespace std`, no `main` (remembered by the team), plus the new macro `#define pb push_back`, and a time-seeded `mt19937_64 rng` with `rnd(l, r)` (uniform in `[l, r]`); `GeneralMatching.h` (`rnd(0, mod - 1)`), `Treap.h` (`(int)rng()` priorities) and `MinimumEnclosingCircle.h` (`shuffle(all(ps), rng)`) use them instead of `rand()` / `mt19937(time(0))`; the unprinted `Hashing-codeforces.h` and the comment variant in `HashMap.h` too |
| `stress-tests/utilities/template.h` | includes `<cassert>`, which GCC 16's `<bits/stdc++.h>` no longer does; now includes `macros.cpp` itself, and `-DLLINT` adds `#define int long long`; renames the template's `rng` / `rnd` while including it, since many tests define their own seeded globals with those names |
| `content/contest/hash.sh` | takes a file argument (`./hash.sh file.cpp`; stdin still works for the book build); no guard against unreadable files (a missing file prints `d41d8c`, the hash of empty input; removed by the team to save lines); same hash as before for the same input |
| `doc/scripts/prelude.h` | new: what `macros.cpp` assumes before it (includes, `using namespace std`, optional `#define int long long`), used by `make test-compiles` |
| 8 printed headers + 3 unprinted | work with `#define int long long` as well as without it (see below) |

### Compatibility with `#define int long long`

The team usually adds `#define int long long` (with `signed main`) after the includes. It is **not** in `macros.cpp`, but the whole library compiles and passes its tests both ways (`make test`, `make test-compiles`, and the same with `LLINT=1`). What had to change:

| Problem under the define | Files | Fix (works in both modes) |
|---|---|---|
| `int(x)` becomes `long long(x)` | `RectangleUnion`, `FastEratosthenes`, `FastFourierTransformMod` | `(int)(x)` |
| `max(int_var, 0)`: the literal stays 32-bit | `MaximumClique`, `MinRotation`, `SuffixArray`, `FastKnapsack` | `max<int>(...)` |
| `#include <bits/extc++.h>` after the define breaks the std headers | `HashMap`, `OrderStatisticTree`, `MinCostMaxFlow` (include line), `SIMD` | wrap the include in `#pragma push_macro("int")`, `#undef int`, `#pragma pop_macro("int")` |

Gotchas for your own code with the define: `max(x, 0)` / `min(x, 1)` need `0LL` or `<int>`, `int(x)` casts need `(int)(x)`, `__builtin_popcount` / `clz` take 32 bits (use the `ll` versions for wide masks), `1 << k` is still a 32-bit shift, and an `#include` of an extra std/ext header must come before the define.

## New stress tests (all pass; each was mutation-checked)

`IntervalMap`, `DynCon`, `PersistentSegmentTree`, `CentroidDecomposition`, `DsuOnTree`, `SuffixAutomaton`,
`HalfPlane`, `MinkowskiSum`, `LinearSieve`, `ExLucas`, `XorBasis`, `RadixConversion` (incl. `radixToPerm` / `permToRadix`), `Int128` (file only, not printed), `Lucy`, `DuSieve`, `ModularArithmetic` (rewritten for `mint`), `IntPerm`, `TreapLazy`, `BostanMori`, `LazySegTree` (4 tests, incl. `maxRight`: beats block, affine, clamp, min query), `RectangleUnion`, `PolyOps`,
`SolveLinearMod`, `Binomial`, `LagrangeInterpolation`, `PrimitiveRoot`, `LiChao`, `BlockCutTree`, `PalindromicTree`,
`DominatorTree`, `ChromaticNumber`, `SubsetConvolution`, `CircleUnion` (2026-11-15, brute force or numeric integration),
and for original KACTL files that had no test of the real header: `MatrixInverse`, `MatrixInverse-mod`, `Determinant`, `IntDeterminant`, `SolveLinear` (real header added to the old test), `Polynomial`, `PolyInterpolate`, `Integrate`, `HillClimbing`, `TernarySearch`, `BiconnectedComponents`, `CompressTree`, `GeneralMatching`, `Manacher`, `DivideAndConquerDP`, `IntervalCover`, `HashMap`, `OrderStatisticTree`, `Matrix`, `phiFunction`, `multinomial`, `linearTransformation`, `kdTree`, `Angle`, `3dHull` (with `Point3D` and `PolyhedronVolume`), `IntegrateAdaptive`, `Simplex` (not printed)
(in `stress-tests/<chapter>/`). The whole suite passes: `make test` 145/145 and `make test-compiles` 167/167, both also with `LLINT=1` (2026-12-06).

## Layout changes (2026-11-09)

Applied on top of the original KACTL layout (details, pictures and the rejected experiments: `doc/overnight-2026-11-09/REPORT.md`):

- File header: name, include list beside it and hash + line count flush right, then a thin rule, then the description with `Time:` behind it
  and `Usage:` at the bottom; 2.5pt of space before the code rule.
- Tighter spacing above and below listings, smaller section and subsection headings, a compact table of contents, 6pt column gap, 3pt above and below
  display equations (and a stray `\\` removed from the first trigonometry equations).
- Bug fixes: overlapping lines in text sections (the `\subsection` skip had negative stretch), the page 20 header ran into "NTU", two `Time:` lines ran
  into the hash, file titles stranded at the bottom of a column, figures in 4 geometry files overlapping the header. The "Contents" title on the first page was cut off at the top edge (fixed 2026-11-12).
- Shorter descriptions for 17 files (patch 09), 27 code lines shortened so they no longer wrap (the hashes of 15 files changed).
- Descriptions of all 126 files shortened (2026-11-11, level H of `doc/overnight-2026-11-10/`): the useful facts of the original text are kept, and facts that belong to one function (index base, return value, precondition) moved into trailing comments on its signature line (36 files, 42 comments); hashes unchanged. Two text-only headers keep their text.
- *Techniques* page: replaced by a 180-entry list of non-obvious techniques, each with a one-line hint (from the original page, the OI-wiki list and our own); `doc/overnight-2026-11-10/techniques/techniques.csv` has every candidate, kept or not, with the reason.

## Syntax highlighting (2026-12-03)

The code is printed in the colours of VS Code's *Light+* theme, with variables in black (team choice from the 12 schemes in
`doc/highlighting-2026-11-15/`): `int`, `const`, `struct`, `#define` blue; `if`, `for`, `return` purple; types teal; functions brown;
numbers green; strings dark red; comments green, in the code font (they were serif italic). `\kactlhighlighting` in `content/kactl.tex`
turns it on; without that line the code prints in black as before.

- `listings` alone only knows keywords, comments and strings, so `content/tex/preprocessor.py` adds the rest for each C++ file: its
  function names (a name followed by `(` more often than not, e.g. `rep`, `sz`, `push_back`, but not `dfs` in `dfs(dfs, r)` or an array
  declared as `vi num(n)`) and type names (STL types, `ll` / `vi` / `pii`, and names from `struct`, `typedef`, `using`) as `emph` classes,
  and wraps number literals outside comments, strings and names in backticks, which the listings language `hlcpp`
  (`content/tex/kactlpkg.sty`) prints invisibly in the number colour. So `10`, `0x1F`, `1e-9` are green but the digits of `x1` are not.
- Hashes and line counts are computed from the plain source first, so they are unchanged; the page layout is unchanged too
  (every character of a listing has the same width).
- The shell scripts (`stress.sh`, `interactive.sh`) use the existing bash keywords, so they are coloured as well.

## Page headers (2026-12-08)

Every page header reads `NTU` on the left, the page number on the right and, centred, the chapter(s) on the page in
bold, each followed by the files that start on the page (`Data structures: RMQ MoQueries · Numerical: ...`).
Chapters without code on the page are named too, and a page with no new file shows the chapter it is in. Page 1 (the
table of contents) has a header now; the original left it empty and listed its files on page 2. The pages come from
the `.aux` (each file title and chapter heading writes `\kactlhdrentry{page}{F|C}{name}` when its page is shipped out,
like `\label`) instead of TeX marks, which can point past the page in multicols. 9pt, 8pt when too wide, two lines
at 8pt as a last resort. The *Contents* title moved from -24pt to -12pt so it clears the header. Preview and details:
`doc/headers-2026-12-08/`.

## Cover pictures (2026-12-08)

Three pictures around the NTU crest on the cover (`content/tex/cover1.png` to `cover3.png`, 600x600, trimmed to
squares), each 3cm tall like the crest: Endmin (`cover3`) above it, the two Gojos (`cover1`, `cover2`) left and
right, 0.2cm from it. `\coverimages{cover3}{cover1}{cover2}` (above, left, right) in `content/kactl.tex`; remove that line for the
old cover. Rendered cover: `doc/cover-2026-12-08.png`.

## Dinic comment (2026-12-08)

The scaling comment in `Dinic.h` now reads `often faster: L=30 only (no scaling)` (was `'int L=30' maybe faster for
random data`). Measured in `doc/flow-bench-2026-12-08/`: without scaling Dinic is the fastest or close on 7 of 9
graph families. The same benchmark is why `PushRelabel` stays cut: it is 10-20x slower than Dinic on grids and long
chains (no global relabeling). Dinic's `dfs` is recursive: a 1e6-long augmenting path needs more than an 8 MB stack.

## Rearrangement (2026-12-08)

Applied from `doc/rearrange-2026-12-08/` (its README lists every move). Within each section: dependencies first, then how
often it is used, then simpler first; families stay together. *Data structures* now has sections (Basics, Segment trees,
Convex hull trick, Other). *Combinatorial* is Binomials, Permutations, Partitions, Classic counts, Generating functions,
without the empty *Factorial* and *Radix conversion* headings. In Graph, *Shortest paths* (`KShortestPath`, `MinMeanCycle`)
comes after *DFS algorithms*. In Number theory, *Primes* and *Estimates* follow *Primality* and *Mobius* comes before *Floor
blocks*. The page header also names text sections in italics (`\hsection{label}{title}`, `\hsubsection{label}{title}` in
`kactlpkg.sty`; 39 labels). Same content: 26 pages, 17pt left (the section titles took 124pt).

## Things to know

- `FenwickTree2d.h` was **removed entirely** (file and test; team decision 2026-11-12, it needed `fakeUpdate` for every cell before `init`). `FenwickTree.h` stays 0-indexed:
  `query(pos)` sums `[0, pos)`, like every range in the template (0-based, half-open `[l, r)`; the closed `[a, b]` of `TernarySearch` is documented there).

- There is **one** modulus convention now: a header that needs a modulus uses the global `const ll mod` that your solution declares first, and no header defines it
  (originally each of `ModPow`, NTT, `IntDeterminant` and `LinearRecurrence` defined its own, so two of them could not be included together). Used by `mint`,
  `modpow`, NTT, `PolyOps`, `BostanMori`, `IntDeterminant`, `LinearRecurrence`, `SolveLinearMod`, `LagrangeInterpolation`, ... `ModPow.h` is only `modpow` now.
  NTT has a `static_assert` that `mod = c * 2^k + 1`. The test prelude declares it (998244353, `-DTEST_MOD` overrides).
- The page limit of the Danang contest is 26 PDF pages (25 + cover), confirmed by the team on 2026-11-08. The book is at the limit now (2026-12-03).
- `make kactl` runs LaTeX three times: from an empty `build/` the table of contents needs a third pass to get the page numbers right.
- The cover page (`content/kactl.tex`) now names the NTU team.
- On GCC 16 or newer, add `#include <cassert>` to the contest template if you use `assert`.
- **Print colours (2026-12-08):** a test print showed the VS Code Light+ token colours were too pale on paper (the function colour #795E26 was only about 6:1 contrast on white). Every highlighting colour keeps its hue, darkened to about 12:1: keyword 0000BD, control 5D0075, type 123B47, function 433415, number 043E29, string 6F0E0E, comment 004000.
- **Final check fixes (2026-12-08)** (review and patch in `doc/final-check-2026-12-08/`; every fix was reproduced first, all suites pass in both modes, still 26 pages with 17pt free):
  - Bugs: TOC chapter page numbers (entry now written from inside the heading); `HalfPlane` lost a line at large coordinates (lines now passed to `lineInter` in one order);
    `CircleUnion` gave wrong totals for near-coincident circles (exact containment with index tie-break, no eps); `ModSqrt` includes `ModMulLL.h` (the printed
    `ModPow.h` has a 2-argument `modpow`); `Hashing` uses `unsigned long long` (clashed with `ModMulLL` and others) and a random base `rnd(1e10, 1e18)`;
    `SubsetConvolution` 552 MB at n = 20 down to 208 MB (32-bit storage, product in place); `fdiv`/`cdiv` renamed `floordiv`/`ceildiv` (ambiguous with glibc's `fdiv`);
    NTT bound `< 2^k`; Stirling list and Bernoulli sum (`i^m`) typos; slope trick now updates `m`; Garner pseudo-code reduces mod `m[i]`; `FracBinarySearch` and
    `PersistentSegmentTree` Usage lines; `GeneralMatching` skips self-loops; `GlobalMinCut` and `SegmentTree` sentinels via `numeric_limits`; `LazySegTree` n = 0;
    `LinearRecurrence` empty `tr`; `AhoCorasick` default alphabet `'a'`.
  - About 40 descriptions clarified (sizes of `x` in SolveLinear*, euclid sign, ModLog range, memory figures, beats complexity, ...), two include lines fixed
    (`CirclePolygonIntersection`, `InsidePolygon`), a duplicate law-of-tangents line removed, headings in sentence case, Möbius spelled one way.
  - Stress tests updated: `FloorDiv`, `AhoCorasick` (lowercase), `Hashing` (`rnd`), `ModSqrt` (uses the printed include).
  - Coverage of ~300 past Vietnamese problems (2018-2026) was checked; the team chose to add nothing (parity on the rollback DSU, the one wanted item, was already there).
