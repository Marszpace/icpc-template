#include "../utilities/template.h"

#include "../../content/graph/KShortestPath.h"

typedef vector<vector<pair<int, ll>>> G;
// brute force: Dijkstra in which every vertex may be popped k times
vector<ll> naive(G& g, int s, int t, int k) {
	vector<ll> res;
	vi cnt(sz(g));
	priority_queue<pli, vector<pli>, greater<pli>> pq;
	pq.push({0, s});
	while (sz(pq) && sz(res) < k) {
		auto [c, u] = pq.top(); pq.pop();
		if (cnt[u]++ >= k) continue;
		if (u == t) res.push_back(c);
		for (auto [v, w] : g[u]) pq.push({c + w, v});
	}
	return res;
}

signed main() {
	rep(it,0,20000) {
		int n = 1 + rand() % 7, m = rand() % 16, k = 1 + rand() % 40, W = it % 3 ? 6 : 1000000000;
		G g(n);
		rep(i,0,m) g[rand() % n].push_back({rand() % n, rand() % W}); // loops, parallel, 0 weights
		int s = rand() % n, t = rand() % n;
		T.resize(1);
		assert(kShortest(g, s, t, k) == naive(g, s, t, k));
	}
	// big: layered graph with many walks, speed
	int n = 100000, k = 200000;
	G g(n);
	mt19937 rng(3);
	rep(i,0,n - 1) {
		g[i].push_back({i + 1, (ll)(rng() % 1000)});
		g[i].push_back({(int)(rng() % n), (ll)(rng() % 1000000)});
		g[i].push_back({i + 1, (ll)(rng() % 1000)});
	}
	T.resize(1);
	auto r = kShortest(g, 0, n - 1, k);
	assert(sz(r) == k && is_sorted(all(r)));
	cout << "Tests passed!" << endl;
}
