#include "../utilities/template.h"

#include "../../content/number-theory/DiscreteRoot.h"

bool isPrime(ll p) {
	if (p < 2) return false;
	for (ll d = 2; d * d <= p; d++) if (p % d == 0) return false;
	return true;
}

ll pw(ll b, ll e, ll p) { return (ll)modpow(b, e, p); }

signed main() {
	// all primes below 250, all k in [1, p] (k = p covers k = 1 mod p-1), all a: existence against brute force,
	// and the description's formula gives exactly the set of roots
	for (ll p = 2; p < 250; p++) if (isPrime(p)) {
		ll g = primitiveRoot(p);
		rep(k,1,p+1) {
			vector<vector<ll>> roots(p);
			rep(x,0,p) roots[pw(x, k, p)].push_back(x);
			rep(a,0,p) {
				ll x = discreteRoot(k, a, p);
				if (roots[a].empty()) { assert(x == -1); continue; }
				assert(0 <= x && x < p && pw(x, k, p) == a);
				if (!a) continue;
				ll d = __gcd((ll)k, p - 1);
				vector<ll> all;
				rep(i,0,d) all.push_back(x * pw(g, i * (p - 1) / d, p) % p);
				sort(all.begin(), all.end());
				assert(all == roots[a]);
			}
		}
	}
	// big primes, up to the 3e9 limit: random roots that exist, and non-residues
	mt19937_64 rng(5);
	for (ll p : {998244353LL, 1000000007LL, 2147483647LL, 2999999929LL}) {
		assert(isPrime(p));
		rep(it,0,30) {
			ll k = (ll)(rng() % 1000000000) + 1, y = (ll)(rng() % (p - 1)) + 1, a = pw(y, k, p);
			if (it % 3 == 0) k = 2 * (ll)(rng() % 20 + 1); // even k: many roots
			a = pw(y, k, p);
			ll x = discreteRoot(k, a, p);
			assert(x > 0 && pw(x, k, p) == a);
		}
		// a = g is a k-th power only if gcd(k, p-1) = 1
		ll g = primitiveRoot(p);
		assert(discreteRoot(2, g, p) == -1);
		assert(discreteRoot(p - 1, 1, p) != -1 && discreteRoot(p - 1, 2, p) == -1);
		assert(discreteRoot(1, 12345, p) == 12345);
	}
	assert(discreteRoot(5, 0, 7) == 0 && discreteRoot(3, 1, 2) == 1);
	cout << "Tests passed!" << endl;
}
