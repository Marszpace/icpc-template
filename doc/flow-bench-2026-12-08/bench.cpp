// Max flow benchmark: the book's Dinic against KACTL's PushRelabel.
// Usage: bench <family> <dinic|pr> <seed>   prints: flow  milliseconds (calc only, graph build excluded)
// Build: g++ -O2 -std=gnu++20 bench.cpp -o bench   (from this folder)
#include "../../stress-tests/utilities/template.h"
#include "../../content/graph/Dinic.h"
#include "../../content/graph/PushRelabel.h"

struct E { int a, b; ll c, rc; };
mt19937_64 R;
ll rnd(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(R); }
const ll INF = 1e15;

// Each family returns n, s, t and the edges.
int n, s, t; vector<E> ed;
void add(int a, int b, ll c, ll rc = 0) { ed.push_back({a, b, c, rc}); }

void gen(const string& f) {
	if (f == "sparse") { // random, V = 1e4, E = 2e5, caps up to 1e9
		n = 10000; s = 0; t = n - 1;
		rep(i,0,200000) add(rnd(0, n-1), rnd(0, n-1), rnd(1, 1e9));
	} else if (f == "dense") { // random, V = 1000, E = 5e5
		n = 1000; s = 0; t = n - 1;
		rep(i,0,500000) add(rnd(0, n-1), rnd(0, n-1), rnd(1, 1e9));
	} else if (f == "layered") { // 40 layers of 60, complete between consecutive layers
		int L = 40, W = 60; n = L * W + 2; s = n - 2; t = n - 1;
		rep(j,0,W) add(s, j, INF), add((L-1)*W + j, t, INF);
		rep(l,0,L-1) rep(a,0,W) rep(b,0,W) add(l*W + a, (l+1)*W + b, rnd(1, 1e6));
	} else if (f == "matching") { // unit bipartite, 1e5 + 1e5 vertices, 5e5 edges
		int L = 100000; n = 2*L + 2; s = n - 2; t = n - 1;
		rep(i,0,L) add(s, i, 1), add(L + i, t, 1);
		rep(i,0,500000) add(rnd(0, L-1), L + rnd(0, L-1), 1);
	} else if (f == "grid") { // min cut on a 400 x 400 grid (segmentation / project selection on a grid)
		int H = 400, W = 400; n = H*W + 2; s = n - 2; t = n - 1;
		rep(i,0,H) rep(j,0,W) {
			int v = i*W + j;
			add(s, v, rnd(0, 1000)), add(v, t, rnd(0, 1000));
			if (i + 1 < H) { ll c = rnd(1, 300); add(v, v + W, c, c); }
			if (j + 1 < W) { ll c = rnd(1, 300); add(v, v + 1, c, c); }
		}
	} else if (f == "closure") { // max-weight closure: 2e4 items, 2e5 dependencies
		int N = 20000; n = N + 2; s = N; t = N + 1;
		rep(i,0,N) { ll w = rnd(-1e6, 1e6); if (w > 0) add(s, i, w); else add(i, t, -w); }
		rep(i,0,200000) { int a = rnd(0, N-1), b = rnd(0, N-1); if (a != b) add(a, b, INF); }
	} else if (f == "timeline") { // time-expanded network: chain of 1e5 days, storage edges, supply / demand per day
		int T = 100000; n = T + 2; s = T; t = T + 1;
		rep(i,0,T) {
			add(s, i, rnd(0, 1000)), add(i, t, rnd(0, 1000));
			if (i + 1 < T) add(i, i + 1, rnd(0, 500));
		}
	} else if (f == "staircase") { // Dinic's bad case: s -> every chain vertex (cap 1), chain to t; one BFS phase per path length
		int K = 30000; n = K + 2; s = K; t = K + 1;
		rep(i,0,K) add(s, i, 1);
		rep(i,0,K-1) add(i, i + 1, INF);
		add(K - 1, t, INF);
	} else if (f == "gomoryhu") { // 499 flows on V = 500, E = 3000 (what GomoryHu does), undirected
		n = 500; s = t = -1;
		rep(i,0,3000) { int a = rnd(0, n-1), b = rnd(0, n-1); ll c = rnd(1, 1e6); add(a, b, c, c); }
	} else if (f == "deep") { // one path of 1e6 vertices: recursion depth for Dinic's dfs
		n = 1000000; s = 0; t = n - 1;
		rep(i,0,n-1) add(i, i + 1, rnd(1, 1e9));
	} else { fprintf(stderr, "unknown family\n"); exit(1); }
}

signed main(signed argc, char** argv) {
	string f = argv[1], algo = argv[2];
	R.seed(atoi(argv[3]));
	gen(f);
	auto t0 = chrono::steady_clock::now();
	ll flow = 0;
	if (f == "gomoryhu") { // the n - 1 flows of gomoryHu, including building each network (as GomoryHu does)
		vi par(n);
		rep(i,1,n) {
			if (algo == "dinic") {
				Dinic D(n); for (auto& e : ed) D.addEdge(e.a, e.b, e.c, e.rc);
				flow += D.calc(i, par[i]);
				rep(j,i+1,n) if (par[j] == par[i] && D.leftOfMinCut(j)) par[j] = i;
			} else {
				PushRelabel D(n); for (auto& e : ed) D.addEdge(e.a, e.b, e.c, e.rc);
				flow += D.calc(i, par[i]);
				rep(j,i+1,n) if (par[j] == par[i] && D.leftOfMinCut(j)) par[j] = i;
			}
		}
	} else {
		// build outside the timer
		if (algo == "dinic") {
			Dinic g(n); for (auto& e : ed) g.addEdge(e.a, e.b, e.c, e.rc);
			t0 = chrono::steady_clock::now(); flow = g.calc(s, t);
		} else {
			PushRelabel g(n); for (auto& e : ed) g.addEdge(e.a, e.b, e.c, e.rc);
			t0 = chrono::steady_clock::now(); flow = g.calc(s, t);
		}
	}
	double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
	printf("%lld %.0f\n", flow, ms);
}
