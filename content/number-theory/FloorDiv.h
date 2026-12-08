/**
 * Author: Claude
 * Date: 2026-12-06
 * License: CC0
 * Source: folklore
 * Description: $\lfloor a/b \rfloor$, $\lceil a/b \rceil$ for any signs ($b \ne 0$; C++ rounds toward 0), and exact
 * $\lfloor \sqrt n \rfloor$ for $0 \le n < 2^{63}$ (\texttt{sqrtl} alone can be 1 off).
 * Status: stress-tested
 */
#pragma once

ll floordiv(ll a, ll b) { return a / b - ((a ^ b) < 0 && a % b); }
ll ceildiv(ll a, ll b) { return a / b + ((a ^ b) > 0 && a % b); }
ll isqrt(ll n) {
	ll r = (ll)sqrtl((long double)n);
	while (r * r > n) r--;
	while (r + 1 <= n / (r + 1)) r++;
	return r;
}
