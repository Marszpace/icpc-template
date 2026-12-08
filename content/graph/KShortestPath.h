/**
 * Author: Claude
 * Date: 2026-12-06
 * License: CC0
 * Source: Eppstein, Finding the k shortest paths; persistent leftist heaps
 * Description: Lengths of the $k$ shortest $s$--$t$ walks (vertices may repeat), weights $\ge 0$, directed;
 * fewer if fewer exist; $s = t$: empty walk first. A walk = shortest-path tree to $t$ + sorted ``sidetrack'' edges.
 * Time: O((m + k) \log m)
 * Status: stress-tested
 */
#pragma once

struct Node { ll key; int to, l, r, s; };
vector<Node> T{{0, 0, 0, 0, 0}}; // node 0 = empty heap
int meld(int a, int b) {
	if (!a || !b) return a ^ b;
	if (T[a].key > T[b].key) swap(a, b);
	T.push_back(T[a]);
	int c = sz(T) - 1, r = meld(T[c].r, b);
	T[c].r = r;
	if (T[T[c].l].s < T[r].s) swap(T[c].l, T[c].r);
	T[c].s = T[T[c].r].s + 1;
	return c;
}
typedef pair<ll, int> pli;
vector<ll> kShortest(vector<vector<pair<int, ll>>>& g, int s,
		int t, int k) {
	int n = sz(g);
	vector<vector<array<ll, 3>>> rg(n);
	rep(u,0,n) rep(i,0,sz(g[u]))
		rg[g[u][i].first].push_back({u, g[u][i].second, i});
	vector<ll> d(n, LLONG_MAX), res;
	vi pe(n, -1), ord, h(n);
	priority_queue<pli, vector<pli>, greater<pli>> pq;
	pq.push({d[t] = 0, t});
	while (sz(pq)) {
		auto [c, v] = pq.top(); pq.pop();
		if (c > d[v]) continue;
		ord.push_back(v);
		for (auto [u, w, i] : rg[v]) if (c + w < d[u])
			d[u] = c + w, pe[u] = (int)i, pq.push({d[u], (int)u});
	}
	for (int u : ord) {
		if (u != t) h[u] = h[g[u][pe[u]].first];
		rep(i,0,sz(g[u])) {
			auto [v, w] = g[u][i];
			if (i == pe[u] || d[v] == LLONG_MAX) continue;
			T.push_back({w + d[v] - d[u], v, 0, 0, 1});
			h[u] = meld(h[u], sz(T) - 1);
		}
	}
	if (d[s] == LLONG_MAX || k < 1) return res;
	res.push_back(d[s]);
	if (h[s]) pq.push({d[s] + T[h[s]].key, h[s]});
	while (sz(res) < k && sz(pq)) {
		auto [c, x] = pq.top(); pq.pop();
		res.push_back(c);
		for (int y : {T[x].l, T[x].r})
			if (y) pq.push({c - T[x].key + T[y].key, y});
		if (int y = h[T[x].to]) pq.push({c + T[y].key, y});
	}
	return res;
}
