# Rearrangement (2026-12-08)

**Applied 2026-12-08** with the *Data structures* section titles. The text below is the preview report.

- `preview.pdf`: the whole book, rearranged
- `headers.png`: the header strip of every page (1-25)
- `combinatorial.png`: the new Combinatorial page (11)
- `rearrange.diff`: the change (`content/*/chapter.tex`, `content/tex/kactlpkg.sty`)

```bash
git apply doc/rearrange-2026-12-08/rearrange.diff
```

## Result

**26 pages, 17pt left** (today: 141pt). 0 overfull boxes, `layout-check.py` clean, every header on one line.
The four *Data structures* section titles cost exactly those 124pt: without them (same order) the room is 141pt again.
Nothing else in the rearrangement costs space. Only `.tex` files changed, no code, so the test suites are unaffected.

## Rule

Within a section: dependencies first, then how often you reach for it (core, standard, safety net), then simpler
first; families stay together; notes sit right after the code they explain.

## What moved

- **Data structures**, now in sections:
  - *Basics*: OrderStatisticTree, FenwickTree, RMQ, UnionFindRollback
  - *Segment trees*: SegmentTree, LazySegTreeBlock, LazySegTree, PersistentSegmentTree
  - *Convex hull trick*: LineContainer, LiChao
  - *Other*: Treap, DynCon, MoQueries, Matrix
- **Numerical**:
  - Recurrences: LagrangeInterpolation, BerlekampMassey, LinearRecurrence, BostanMori, PolyInterpolate
  - Matrices: XorBasis first, then SolveLinearMod, SolveLinear, SolveLinear2, SolveLinearBinary, IntDeterminant, MatrixInverse-mod
  - Fourier: NTT first, then FFT, FFTMod, PolyOps, FastSubsetTransform, SubsetConvolution
- **Number theory**:
  - Sections: Modular arithmetic, Primality, *Primes*, *Estimates*, Divisibility, *Mobius*, Floor blocks, Fractions, *Pythagorean triples*
  - Modular arithmetic starts with ModPow; Primality with LinearSieve
  - Divisibility: FloorDiv, euclid, *Bézout*, CRT, *Garner*, *Exponents*, ExLucas
- **Combinatorial**, restructured with no content changed:
  - *Binomials*: Lucas, multinomial
  - *Permutations*: Derangements, Cycles, Stirling 1st kind, Eulerian
  - *Partitions*: Stirling 2nd kind, Bell, Partition function
  - *Classic counts*: Catalan, Labeled trees, Burnside
  - *Generating functions*: as before, plus Bernoulli & Euler–Maclaurin at the end
  - The empty *Factorial* and *Radix conversion* headings are gone. The chapter now starts at the top of page 11 and
    fills it.
- **Graph**:
  - Sections: Network flow, Matching, DFS algorithms, **Shortest paths** (KShortestPath + MinMeanCycle, together
    again: it fits now), Heuristics, Trees, Math
  - Flow: Dinic, MinCut, MinCostMaxFlow, GomoryHu, GlobalMinCut
  - DFS: SCC, 2sat, BiconnectedComponents, BlockCutTree, EulerWalk, DominatorTree
  - Trees: BinaryLifting, LCA, CompressTree, HLD, CentroidDecomposition, DsuOnTree, TreeIsomorphism, LinkCutTree, DirectedMST
- **Geometry**:
  - Primitives: Point, sideOf, OnSegment, lineIntersection, SegmentIntersection, lineDistance, SegmentDistance,
    LineProjectionReflection, Angle, linearTransformation
  - Circles: circumcircle, MinimumEnclosingCircle first
  - Polygons: area, inside, center, cut, then the hull family, then HalfPlane, PolygonUnion
  - Misc: ClosestPair, RectangleUnion, ManhattanMST, kdTree
- **Strings**: Hashing, KMP, Zfunc, Manacher, MinRotation, AhoCorasick, SuffixArray, SuffixAutomaton, PalindromicTree, facts.

**Deviation from the agreed order (layout):** in *Binomials* the Lucas note comes before `multinomial`. Code first left
the 5-line file split across pages 10 and 11 (title and one line at the bottom of page 10). Lucas first puts the whole
chapter on page 11.

## Headers (H2)

Text sections and subsections now appear in the header in *italics*, next to the files, with a short label:
*Trigonometry*, *Triangles*, ..., *Bézout*, *Garner*, *Lucas*, *Derangements*, *Stirling 1st*, *Bell*, *p(n)*,
*Catalan*, *Cayley*, *Burnside*, *Matrix-tree*, *Lower bounds*, *Min cut models*, *Erdős–Gallai*, *SA facts*,
*Slope trick*, *SOS DP*, *Python*, ... (39 in all). The page 11 header:

`Combinatorial: Lucas multinomial Derangements Cycles Stirling 1st Eulerian Stirling 2nd Bell p(n) Catalan Cayley Burnside Gen. functions Lagrange`

Every header fits on one line (some at 8pt). Each label was checked against the page where its heading is printed:
39 of 39 match.

In the source: `\hsection{label}{title}` and `\hsubsection{label}{title}` are `\section` / `\subsection` with a header
label. The label is written from inside the heading, so it is always on the heading's page. Plain `\section` and
`\subsection` work as before; *Common series* and *Counting structures* have no label (they share a page with
*Gen. functions*).
