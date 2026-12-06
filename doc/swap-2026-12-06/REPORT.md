# Swap test (2026-12-06)

**Applied 2026-12-06:** the team chose variant C (`preview-C.pdf`, `swap-C.diff`); it is in the book. The text below is the original proposal.

Preview only: **the book (`content/`, `kactl.pdf`) is unchanged.** This folder shows the book with the team's noted cuts
and the additions they make room for. Built in a separate git worktree. To apply, see *Files* below.

## Result

| Preview | Pages | Room left within 26 pages |
|---|---:|---:|
| Today's book (`kactl.pdf`) | 26 | 141pt (0.25 columns) |
| Cuts only | 25 | 2262pt (4.1 columns) |
| **`preview-A.pdf`**: cuts + every addition except `MinMeanCycle` | **26** | 314pt (0.56 columns) |
| **`preview-B.pdf`**: cuts + every addition except `ContinuedFractions` | **26** | 314pt (0.56 columns) |
| Everything (A + `MinMeanCycle`), `MinMeanCycle` under *Shortest paths* | 27 | -16pt (two lines over) |
| **`preview-C.pdf`**: everything, `MinMeanCycle` after `EulerWalk` | **26** | 141pt (0.25 columns) |

A, B and C: 0 overfull boxes, no orphan titles (`layout-check.py`). Placed under *Shortest paths*, everything is two lines
over, and trimming my own new descriptions (3 lines) or `isqrt` (5 lines) does not change that: the overflow moves in
file-sized lumps. **Placed after `EulerWalk` (end of *DFS algorithms*), everything fits with no cut: variant C.** After
`2sat`, after `ChromaticNumber` or at the end of the chapter also fits (141pt); after `DominatorTree`, `MinCostMaxFlow`,
`GlobalMinCut` or `WeightedMatching` does not.

If MinMeanCycle stays under *Shortest paths*, one more cut fits it (room left within 26 pages, with everything):

| Cut | Room |
|---|---:|
| `kdTree` | 548pt |
| `ExLucas` | 448pt |
| `DsuOnTree` | 314pt |
| `MaximalCliques`, `multinomial`, `linearTransformation` or `IntervalCover` | 141pt |
| `MinRotation`, `TernarySearch` or `PolygonCenter` | 45pt |
| `PolyInterpolate` or `SegmentTree` | still 27 pages |

Measured by building A without each item (room left within 26 pages; A itself: 314pt):

| Dropped from A | Room |
|---|---:|
| `Simplex` | 865pt |
| `KShortestPath` | 692pt |
| `FracBinarySearch`, `ContinuedFractions`, `TreeIsomorphism` or `HullWidth` | 548pt |
| `FloorDiv` | 448pt |

## Cut (as noted by the team)

The files stay in the repository; only the `\kactlimport` lines are commented out.

| Item | Printed lines | Why |
|---|---:|---|
| `Polynomial.h` | 17 | its only user, `PolyRoots`, is already cut |
| `MatrixInverse.h` (doubles) | 35 | real inverses are rare; `MatrixInverse-mod` stays (`GeneralMatching` needs it) |
| `phiFunction.h` | 8 | `LinearSieve` already fills `tot` (phi) |
| `Integrate.h` | 7 | `IntegrateAdaptive` does the same job and handles kinks |
| `PushRelabel.h` | 48 | `Dinic` stays. **`GomoryHu` now uses `Dinic`** (same `addEdge` / `calc` / `leftOfMinCut` interface; its test passes in both modes) |
| `Determinant.h` (doubles) | 15 | `IntDeterminant` (mod p) is the one that gets used |
| `RadixConversion.h` | 44 | use Python if it is ever needed |
| `IntPerm.h` (`permToInt` / `intToPerm`) | 18 | `OrderStatisticTree` (or a Fenwick tree) makes it a few lines |

192 printed lines in all.

## Added

Every new file has a stress test against brute force, run in both modes (`LLINT=1` too) and mutation-checked.

Full suites on variant A (all new tests included): `make test` 145/145 and `make test-compiles` 167/167, both also with
`LLINT=1`.

| Item | Printed lines | What | Test |
|---|---:|---|---|
| `FracBinarySearch.h` (restored, Stern-Brocot) | 25 | smallest p/q with p, q <= N where a monotone predicate turns true | existing test (all n <= 300); description shortened |
| `ContinuedFractions.h` (restored, Stern-Brocot) | 21 | closest p/q to a real x with p, q <= N | existing test; description shortened. **A only** |
| `FloorDiv.h` (new) | 8 | `fdiv`, `cdiv` for any signs, exact `isqrt` up to 2^63 - 1 | `__int128` reference on all small pairs, extremes, 1e6 random; `isqrt` on all n < 1e5, r^2 - 1, r^2, r^2 + 1 for r spread up to 3037000499 (every r in the last 1000), 1e6 random |
| `TreeIsomorphism.h` (new) | 20 | AHU ids for rooted trees (deterministic, no hash collisions), `centers` for unrooted ones | all bijections on 20000 random trees (rooted and unrooted); centres = min eccentricity; 1e5 path and star |
| `HullWidth.h` (new) | 18 | rotating calipers: minimum width and minimum-area bounding rectangle | each hull edge against all points on 30000 sets; 64 sampled directions never beat it; exact square and 3-4-5 triangle; 1e9 coordinates |
| `Simplex.h` (restored) | 68 | LP | existing test (all vertices of 20000 random LPs) |
| `KShortestPath.h` (new) | 51 | Eppstein: lengths of the k shortest s-t **walks**, persistent leftist heaps, O((m + k) log m) | "pop every vertex k times" Dijkstra on 20000 random graphs with loops, parallel and zero edges; n = 1e5, k = 2e5 (whole test 0.3 s) |
| `MinMeanCycle.h` (new) | 18 | Karp, exact fraction | every simple cycle on 30000 random graphs (weights up to 2e17, so the fraction compare needs `__int128`); n = 1000 planted cycle. **B only** |
| Lens area | 0 | one sentence in `CircleUnion`: lens = pi r1^2 + pi r2^2 - union of the two | |

New sections: *Shortest paths* (graph) holds `KShortestPath` and `MinMeanCycle`; *Fractions* (number theory) is printed
again.

### K shortest paths

`KShortestPath.h` takes 51 printed lines (about three quarters of a column). It counts **walks**: vertices and edges may
repeat, which is what "k shortest paths" means in most contest problems and what Eppstein's algorithm gives. If a problem
asks for k shortest **simple** paths, this does not apply: that is Yen's algorithm (k times n Dijkstras, a different
~40-line file), which is not here.

### What the tests caught

- `HullWidth` started its minimum at 1e18, which is smaller than the true area for coordinates near 1e9 (about 4e18). The
  big-coordinate test failed; it now starts at 1e300.
- My first `floor` reference in the `FloorDiv` test was itself wrong for negative divisors. The test failed and I fixed
  the reference.
- The `isqrt` correction loops never run on x87 `long double` (as on this machine), so mutants that remove them survive.
  With a plain `double` square root, removing either loop fails the test, so the loops do the job they are there for
  (for judges whose `long double` is 64-bit).

## Files

- `preview-A.pdf`, `preview-B.pdf`, `preview-C.pdf`
- `swap-C.diff`: variant C (everything). `git apply doc/swap-2026-12-06/swap-C.diff`
- `swap.diff`: variant A (the import of `MinMeanCycle.h` is there but commented out). Applies to the branch as it is now:

```bash
git apply doc/swap-2026-12-06/swap.diff
```

For B, swap the comment marks on the `MinMeanCycle.h` (graph) and `ContinuedFractions.h` (number theory) imports, then
run `make kactl`.
