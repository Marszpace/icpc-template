#include "../utilities/template.h"

#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/HullWidth.h"

signed main() {
	rep(it,0,30000) {
		int n = 1 + rand() % 12, R = it % 2 ? 6 : 1000;
		vector<P> ps(n);
		for (auto& p : ps) p = P(rand() % (2 * R + 1) - R, rand() % (2 * R + 1) - R);
		vector<P> h = convexHull(ps);
		auto [w, a] = hullWidth(h);
		int m = sz(h);
		if (m < 3) { assert(w == 0 && a == 0); continue; }
		// brute: each hull edge against all points
		double bw = 1e18, ba = 1e18;
		rep(i,0,m) {
			P o = h[i], e = h[(i + 1) % m] - o;
			double hi = 0, lo = 1e18, up = -1e18;
			for (P p : ps) {
				hi = max(hi, (double)e.cross(p - o) / e.dist());
				lo = min(lo, (double)e.dot(p - o) / e.dist());
				up = max(up, (double)e.dot(p - o) / e.dist());
			}
			bw = min(bw, hi), ba = min(ba, hi * (up - lo));
		}
		assert(fabs(w - bw) <= 1e-9 * max(1.0, bw));
		assert(fabs(a - ba) <= 1e-9 * max(1.0, ba));
		// no direction does better (sampled)
		rep(t,0,64) {
			double th = M_PI * t / 64, c = cos(th), s = sin(th);
			double x0 = 1e18, x1 = -1e18, y0 = 1e18, y1 = -1e18;
			for (P p : ps) {
				double x = (double)p.x * c + (double)p.y * s, y = -(double)p.x * s + (double)p.y * c;
				x0 = min(x0, x), x1 = max(x1, x), y0 = min(y0, y), y1 = max(y1, y);
			}
			assert(w <= min(x1 - x0, y1 - y0) + 1e-7);
			assert(a <= (x1 - x0) * (y1 - y0) + 1e-6);
		}
	}
	// exact cases: unit square, right triangle 3-4-5
	auto [w1, a1] = hullWidth(vector<P>{P(0, 0), P(1, 0), P(1, 1), P(0, 1)});
	assert(fabs(w1 - 1) < 1e-12 && fabs(a1 - 1) < 1e-12);
	auto [w2, a2] = hullWidth(vector<P>{P(0, 0), P(4, 0), P(0, 3)});
	assert(fabs(w2 - 2.4) < 1e-12 && fabs(a2 - 12) < 1e-12);
	// large hull: speed
	vector<P> big;
	rep(i,0,200000) {
		double th = 2 * M_PI * i / 200000;
		big.push_back(P((ll)(1e9 * cos(th)), (ll)(1e9 * sin(th))));
	}
	big = convexHull(big);
	auto [w3, a3] = hullWidth(big);
	assert(fabs(w3 - 2e9) < 1e3 && a3 > 3.9e18);
	cout << "Tests passed!" << endl;
}
