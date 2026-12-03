#include "../utilities/template.h"

#include "../../content/graph/DominatorTree.h"

// reachable set from r when vertex `ban` is removed
vector<bool> reach(vector<vi>& g, int r, int ban) {
	vector<bool> vis(sz(g));
	if (r == ban) return vis;
	vi st = {r}; vis[r] = 1;
	while (!st.empty()) {
		int v = st.back(); st.pop_back();
		for (int u : g[v]) if (u != ban && !vis[u]) vis[u] = 1, st.push_back(u);
	}
	return vis;
}

signed main() {
	srand(7);
	rep(it,0,20000) {
		int n = rand() % 9 + 1, m = rand() % (3 * n + 1), r = rand() % n;
		vector<vi> g(n);
		rep(i,0,m) g[rand() % n].push_back(rand() % n); // loops and multi-edges too
		vi idom = dominators(g, r);
		vector<bool> all0 = reach(g, r, -1);
		// D[v] = strict dominators of v
		vector<vi> D(n);
		rep(d,0,n) {
			vector<bool> w = reach(g, r, d);
			rep(v,0,n) if (v != d && all0[v] && !w[v]) D[v].push_back(d);
		}
		rep(v,0,n) {
			if (!all0[v] || v == r) { assert(idom[v] == -1); continue; }
			// idom = the strict dominator with the most strict dominators itself
			int best = -1;
			for (int d : D[v]) if (best < 0 || sz(D[d]) > sz(D[best])) best = d;
			assert(sz(D[best]) == sz(D[v]) - 1);
			assert(idom[v] == best);
		}
	}
	// long path and big random graph: recursion depth and speed
	int n = 200000;
	vector<vi> g(n);
	rep(i,0,n-1) g[i].push_back(i + 1);
	vi idom = dominators(g, 0);
	rep(i,1,n) assert(idom[i] == i - 1);
	rep(i,0,n) rep(k,0,4) g[i].push_back(rand() % n);
	dominators(g, 0);
	cout << "Tests passed!" << endl;
}
