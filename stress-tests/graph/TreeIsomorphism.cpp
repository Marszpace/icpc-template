#include "../utilities/template.h"

#include "../../content/graph/TreeIsomorphism.h"

// brute force: is some bijection an isomorphism (fixing roots if rooted)
bool iso(vector<pii>& a, vector<pii>& b, int n, int ra, int rb) {
	vector<vector<bool>> B(n, vector<bool>(n));
	for (auto [u, v] : b) B[u][v] = B[v][u] = 1;
	vi p(n);
	iota(all(p), 0);
	do {
		if (ra >= 0 && p[ra] != rb) continue;
		bool ok = 1;
		for (auto [u, v] : a) ok &= B[p[u]][p[v]];
		if (ok) return 1;
	} while (next_permutation(all(p)));
	return 0;
}
vector<pii> rndTree(int n) {
	vector<pii> e;
	vi lab(n);
	iota(all(lab), 0);
	shuffle(all(lab), mt19937(rand()));
	rep(i,1,n) e.push_back({lab[i], lab[rand() % i]});
	return e;
}
vector<vi> adj(vector<pii>& e, int n) {
	vector<vi> g(n);
	for (auto [u, v] : e) g[u].push_back(v), g[v].push_back(u);
	return g;
}
vi unrootedId(vector<vi>& g) {
	vi r;
	for (int c : centers(g)) r.push_back(treeId(g, c));
	sort(all(r));
	return r;
}

signed main() {
	rep(it,0,20000) {
		int n = 1 + rand() % 8;
		auto a = rndTree(n), b = rndTree(n);
		if (it % 4 == 0) { // b = relabelled a: always isomorphic
			vi p(n);
			iota(all(p), 0);
			shuffle(all(p), mt19937(it));
			b = a;
			for (auto& [u, v] : b) u = p[u], v = p[v];
		}
		auto ga = adj(a, n), gb = adj(b, n);
		int ra = rand() % n, rb = rand() % n;
		assert((treeId(ga, ra) == treeId(gb, rb)) == iso(a, b, n, ra, rb));
		assert((unrootedId(ga) == unrootedId(gb)) == iso(a, b, n, -1, -1));
		// centres: exactly the vertices of minimum eccentricity
		vi ecc(n);
		rep(s,0,n) {
			vi d(n, -1), q = {s};
			d[s] = 0;
			rep(i,0,sz(q)) for (int v : ga[q[i]]) if (d[v] < 0) d[v] = d[q[i]] + 1, q.push_back(v);
			ecc[s] = *max_element(all(d));
		}
		vi want;
		rep(v,0,n) if (ecc[v] == *min_element(all(ecc))) want.push_back(v);
		vi got = centers(ga);
		sort(all(got));
		assert(got == want);
	}
	// long path and star: recursion and speed
	int n = 100000;
	vector<pii> path, star;
	rep(i,1,n) path.push_back({i - 1, i}), star.push_back({0, i});
	auto gp = adj(path, n), gs = adj(star, n);
	assert(centers(gp) == vi({n / 2 - 1, n / 2}) || centers(gp) == vi({n / 2, n / 2 - 1}));
	assert(treeId(gp, 0) != treeId(gs, 0) && centers(gs) == vi({0}));
	cout << "Tests passed!" << endl;
}
