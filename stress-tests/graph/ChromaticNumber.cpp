#include "../utilities/template.h"

#include "../../content/graph/ChromaticNumber.h"

int brute(int n, vi& adj) {
	if (n == 0) return 0;
	for (int k = 1;; k++) {
		vi col(n);
		// try all k^n colourings
		ll total = 1; rep(i,0,n) total *= k;
		rep(c,0,total) {
			ll x = c;
			rep(i,0,n) col[i] = (int)(x % k), x /= k;
			bool ok = 1;
			rep(i,0,n) rep(j,0,n) if (adj[i] >> j & 1 && col[i] == col[j]) ok = 0;
			if (ok) return k;
		}
	}
}

signed main() {
	srand(3);
	rep(it,0,3000) {
		int n = rand() % 8, p = rand() % 101;
		vi adj(n);
		rep(i,0,n) rep(j,0,i) if (rand() % 100 < p) adj[i] |= 1 << j, adj[j] |= 1 << i;
		assert(chromatic(adj) == brute(n, adj));
	}
	// known graphs on 20 vertices
	rep(k,1,21) { // complete graph K_k
		vi adj(k); rep(i,0,k) adj[i] = ((1 << k) - 1) ^ (1 << i);
		assert(chromatic(adj) == k);
	}
	vi cyc(19); rep(i,0,19) cyc[i] = 1 << (i + 1) % 19 | 1 << (i + 18) % 19;
	assert(chromatic(cyc) == 3); // odd cycle
	vi ev(20); rep(i,0,20) ev[i] = 1 << (i + 1) % 20 | 1 << (i + 19) % 20;
	assert(chromatic(ev) == 2);
	cout << "Tests passed!" << endl;
}
