#include "../utilities/template.h"

#include "../../content/number-theory/FloorDiv.h"

typedef __int128 L;
// floor: largest q with q b <= a (b > 0) or q b >= a (b < 0); ceil: smallest q the other way
ll flo(ll a, ll b) {
	L q = (L)a / b, s = b > 0 ? 1 : -1;
	while (s * q * b > s * a) q--;
	while (s * (q + 1) * b <= s * a) q++;
	return (ll)q;
}
ll cei(ll a, ll b) {
	L q = (L)a / b, s = b > 0 ? 1 : -1;
	while (s * q * b < s * a) q++;
	while (s * (q - 1) * b >= s * a) q--;
	return (ll)q;
}

signed main() {
	mt19937_64 rng(1);
	vector<ll> sp = {0, 1, -1, 2, -2, 3, -3, 7, -7, LLONG_MAX, LLONG_MIN + 1, LLONG_MAX - 1, 1LL << 62, -(1LL << 62)};
	auto check = [&](ll a, ll b) {
		if (!b) return;
		assert(floordiv(a, b) == flo(a, b));
		assert(ceildiv(a, b) == cei(a, b));
	};
	for (ll a : sp) for (ll b : sp) check(a, b);
	rep(a,-60,61) rep(b,-60,61) check(a, b);
	rep(it,0,1000000) {
		ll a = (ll)rng(), b = (ll)rng() >> (rng() % 63);
		if (it % 3 == 0) a >>= rng() % 63;
		check(a, b);
		if (a == LLONG_MIN) continue;
		check(-a, b);
	}
	auto ok = [&](ll n) {
		ll r = isqrt(n);
		assert(r >= 0 && (L)r * r <= n && (L)(r + 1) * (r + 1) > n);
	};
	rep(n,0,100000) ok(n);
	for (ll r = 1; r <= 3037000499LL; r += (r >> 6) + 1)
		for (ll d : {-1LL, 0LL, 1LL}) ok(r * r + d);
	for (ll r = 3037000499LL - 1000; r <= 3037000499LL; r++) ok(r * r), ok(r * r - 1);
	ok(LLONG_MAX), ok(LLONG_MAX - 1);
	rep(it,0,1000000) ok((ll)(rng() >> 1) >> (rng() % 63));
	assert(isqrt(LLONG_MAX) == 3037000499LL);
	cout << "Tests passed!" << endl;
}
