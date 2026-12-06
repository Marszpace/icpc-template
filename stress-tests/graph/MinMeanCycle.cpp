#include "../utilities/template.h"

#include "../../content/graph/MinMeanCycle.h"

// brute force: every simple cycle (min mean is always attained by a simple cycle)
int n;
vector<vector<pair<int, ll>>> g;
pair<ll, ll> best;
void dfs(int s, int u, ll w, int len, vector<bool>& vis) {
	for (auto [v, c] : g[u]) {
		if (v == s) {
			pair<ll, ll> f{w + c, len + 1};
			if (!best.second || (__int128)f.first * best.second < (__int128)best.first * f.second) best = f;
		} else if (v > s && !vis[v]) {
			vis[v] = 1;
			dfs(s, v, w + c, len + 1, vis);
			vis[v] = 0;
		}
	}
}

mt19937_64 rnd(7);

signed main() {
	rep(it,0,30000) {
		n = 1 + rand() % 7;
		int m = rand() % 14;
		ll W = it % 3 ? 10 : it % 2 ? 1000000000 : 200000000000000000LL; // 2e17: p q overflows ll
		vector<array<ll, 3>> ed;
		g.assign(n, {});
		rep(i,0,m) {
			ll u = rand() % n, v = rand() % n, w = (ll)(rnd() % (2 * W + 1)) - W;
			if (it % 5 == 0) w = rand() % 2 ? W : -W;
			ed.push_back({u, v, w});
			g[u].push_back({(int)v, w});
		}
		best = {0, 0};
		vector<bool> vis(n);
		rep(s,0,n) vis[s] = 1, dfs(s, s, 0, 0, vis), vis[s] = 0;
		auto r = minMeanCycle(n, ed);
		assert(!!r.second == !!best.second && r.second >= 0 && (r.second || r.first == 1));
		if (best.second) assert((__int128)r.first * best.second == (__int128)best.first * r.second);
	}
	// larger: n = 1000, m = 5000, weights up to 1e9 (no overflow), one planted cycle
	int N = 1000;
	vector<array<ll, 3>> ed;
	rep(i,0,5000) ed.push_back({rand() % N, rand() % N, 1000000000 - rand() % 1000});
	rep(i,0,7) ed.push_back({10 + i, 10 + (i + 1) % 7, -1000000000LL + i});
	auto r = minMeanCycle(N, ed);
	assert(r.second && (__int128)r.first * 7 == (__int128)(-7000000000LL + 21) * r.second);
	cout << "Tests passed!" << endl;
}
