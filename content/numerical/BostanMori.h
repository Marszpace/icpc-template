/**
 * Author: Claude
 * Date: 2026-12-04
 * License: CC0
 * Source: Bostan, Mori: A simple and fast algorithm for computing the N-th term of a linearly recurrent sequence
 * Description: $[x^n] \, P(x)/Q(x)$ modulo an NTT prime, $Q[0] \ne 0$, values in $[0, mod)$: halves $n$ via
 * $P(x)Q(-x) / Q(x)Q(-x)$. Linear recurrence (as \texttt{linearRec}): $Q = 1 - tr_0 x - tr_1 x^2 - \dots$,
 * $P = S \cdot Q \bmod x^{|tr|}$.
 * Usage: bostanMori({0, 1}, {1, mod-1, mod-1}, n) // Fibonacci
 * Time: O(d \log d \log n), $d = \deg P + \deg Q$
 * Status: stress-tested
 */
#pragma once

#include "NumberTheoreticTransform.h"

ll bostanMori(vl P, vl Q, ll n) {
	for (; n; n /= 2) {
		vl R = Q;
		rep(i,0,sz(R)) if (i % 2) R[i] = (mod - R[i]) % mod;
		vl U = conv(P, R), V = conv(Q, R);
		P.clear(), Q.clear();
		for (ll i = n % 2; i < sz(U); i += 2) P.push_back(U[i]);
		for (int i = 0; i < sz(V); i += 2) Q.push_back(V[i]);
	}
	return sz(P) ? P[0] * modpow(Q[0], mod - 2) % mod : 0;
}
