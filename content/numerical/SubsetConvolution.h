/**
 * Author: Claude
 * Date: 2026-11-15
 * License: CC0
 * Source: ranked zeta transform (folklore)
 * Description: $c[S] = \sum_{T \subseteq S} a[T] \, b[S \setminus T]$ modulo \texttt{mod} $< 2^{32}$ ($n = 20$: 200 MB).
 * Sizes $2^n$, values in $[0, mod)$.
 * Time: O(2^N N^2)
 * Status: stress-tested
 */
#pragma once

vector<ll> subsetConv(vector<ll> a, vector<ll> b) {
	int N = sz(a), n = __builtin_ctzll(N);
	vector<vector<unsigned>> A(n + 1, vector<unsigned>(N)), B = A;
	auto pc = [](int m) { return __builtin_popcountll(m); };
	auto zeta = [&](vector<unsigned>& f, ll s) { // s = mod-1: inverse
		rep(i,0,n) rep(m,0,N) if (m >> i & 1)
			f[m] = (f[m] + s * f[m ^ 1 << i]) % mod;
	};
	rep(m,0,N) A[pc(m)][m] = a[m], B[pc(m)][m] = b[m];
	rep(k,0,n+1) zeta(A[k], 1), zeta(B[k], 1);
	rep(m,0,N) for (int k = n; k >= 0; k--) { // A[k] = sum A[i] B[k-i]
		ll c = 0; rep(i,0,k+1) c = (c + (ll)A[i][m] * B[k - i][m]) % mod;
		A[k][m] = c; }
	rep(k,0,n+1) zeta(A[k], mod - 1);
	rep(m,0,N) a[m] = A[pc(m)][m];
	return a;
}
