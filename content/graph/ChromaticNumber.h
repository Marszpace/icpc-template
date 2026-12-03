/**
 * Author: Claude
 * Date: 2026-11-15
 * License: CC0
 * Source: Bjorklund, Husfeldt, Koivisto (2009), inclusion-exclusion
 * Description: Chromatic number; \texttt{adj[v]} is the bitmask of the neighbours of $v$.
 * Counts $k$-colourings modulo \texttt{mod}, so a wrong answer has probability about $N/mod$.
 * Time: O(2^N N)
 * Status: stress-tested
 */
#pragma once

int chromatic(vi adj) {
	int n = sz(adj), N = 1 << n;
	vector<ll> I(N, 1), p(N, 1); // I[m]: # independent sets in m
	rep(m,1,N) {
		int v = __builtin_ctzll(m), o = m ^ 1 << v;
		I[m] = (I[o] + I[o & ~adj[v]]) % mod;
	}
	rep(k,0,n) {
		ll s = 0;
		rep(m,0,N) {
			p[m] = p[m] * I[m] % mod;
			s += __builtin_parityll(m) ^ (n & 1) ? mod - p[m] : p[m];
		}
		if (s % mod) return k + 1;
	}
	return 0;
}
