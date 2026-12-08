/**
 * Author: Claude
 * Date: 2026-12-06
 * License: CC0
 * Source: Karp, A characterization of the minimum cycle mean in a digraph
 * Description: Minimum mean weight of a directed cycle as $p/q$ (not reduced); $1/0$ if acyclic. Edges $\{u, v, w\}$.
 * $d_k(v)$ = lightest walk with $k$ edges to $v$; answer $\min_v \max_k \frac{d_n(v) - d_k(v)}{n - k}$.
 * Time: O(VE), memory O(V^2)
 * Status: stress-tested
 */
#pragma once

pair<ll, ll> minMeanCycle(int n, vector<array<ll, 3>>& ed) {
	typedef __int128 L;
	const ll INF = LLONG_MAX / 4;
	vector<vector<ll>> d(n + 1, vector<ll>(n, INF));
	d[0].assign(n, 0);
	rep(k,0,n) for (auto [u, v, w] : ed) if (d[k][u] < INF)
		d[k + 1][v] = min(d[k + 1][v], d[k][u] + w);
	auto lt = [](pair<ll, ll> a, pair<ll, ll> b) {
		return (L)a.first * b.second < (L)b.first * a.second; };
	pair<ll, ll> best{1, 0}; // 1/0 = none
	rep(v,0,n) if (d[n][v] < INF) {
		pair<ll, ll> m{d[n][v], n};
		rep(k,1,n) if (d[k][v] < INF)
			m = max(m, {d[n][v] - d[k][v], n - k}, lt);
		best = min(best, m, lt);
	}
	return best;
}
