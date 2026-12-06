/**
 * Author: Claude
 * Date: 2026-12-06
 * License: CC0
 * Source: AHU (Aho, Hopcroft, Ullman)
 * Description: Rooted trees are isomorphic iff \texttt{treeId}s are equal (same \texttt{ids} map, deterministic).
 * For unrooted trees, root at each of the 1 or 2 \texttt{centers} and compare the sorted id lists.
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

map<vi, int> ids;
int treeId(vector<vi>& g, int u, int p = -1) {
	vi c;
	for (int v : g[u]) if (v != p) c.push_back(treeId(g, v, u));
	sort(all(c));
	return ids.emplace(c, sz(ids)).first->second;
}
vi centers(vector<vi>& g) {
	int n = sz(g), left = n;
	vi d(n), q;
	rep(i,0,n) if ((d[i] = sz(g[i])) <= 1) q.push_back(i);
	while (left > 2) {
		vi nq;
		left -= sz(q);
		for (int u : q) for (int v : g[u])
			if (--d[v] == 1) nq.push_back(v);
		q = nq;
	}
	return q;
}
