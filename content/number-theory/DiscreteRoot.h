/**
 * Author: Claude
 * Date: 2026-12-04
 * License: CC0
 * Source: folklore
 * Description: Some $x$ with $x^k \equiv a \pmod p$ for prime $p$, $k \ge 1$, $0 \le a < p$; $-1$ if none.
 * With $g$ the primitive root and $d = \gcd(k, p-1)$, all roots are $x g^{i(p-1)/d}$, $0 \le i < d$.
 * Time: O(\sqrt p)
 * Status: stress-tested
 */
#pragma once

#include "ModLog.h"
#include "PrimitiveRoot.h"

ll discreteRoot(ll k, ll a, ll p) { // p < 3e9
	if (!a) return 0;
	ll g = primitiveRoot(p), t = modLog(modpow(g, k, p), a, p);
	return t < 0 ? -1 : modpow(g, t, p);
}
