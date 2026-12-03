#include "../utilities/template.h"

#include "../../content/geometry/CircleUnion.h"

// area by integrating over x: union of y-intervals, Gauss-Legendre per piece
// between all critical x (circle ends, intersection points).
double brute(vector<P>& c, vector<double>& r) {
	int n = sz(c);
	vector<double> xs;
	rep(i,0,n) xs.push_back(c[i].x - r[i]), xs.push_back(c[i].x + r[i]);
	rep(i,0,n) rep(j,0,i) {
		double d = (c[i] - c[j]).dist();
		if (d < 1e-12 || d > r[i] + r[j] || d < abs(r[i] - r[j])) continue;
		double a = (r[i]*r[i] - r[j]*r[j] + d*d) / (2*d), h = sqrt(max(0.0, r[i]*r[i] - a*a));
		P m = c[i] + (c[j] - c[i]) * (a / d), p = (c[j] - c[i]).perp() * (h / d);
		xs.push_back((m + p).x), xs.push_back((m - p).x);
	}
	sort(all(xs));
	auto f = [&](double x) {
		vector<pair<double, double>> iv;
		rep(i,0,n) if (abs(x - c[i].x) < r[i]) {
			double h = sqrt(r[i]*r[i] - (x - c[i].x) * (x - c[i].x));
			iv.push_back({c[i].y - h, c[i].y + h});
		}
		sort(all(iv));
		double len = 0, cur = -1e18;
		for (auto [l, h] : iv) { if (h > cur) len += h - max(l, cur), cur = h; }
		return len;
	};
	// Gauss-Legendre (20 nodes, 4 sub-intervals) after x = a + (b-a)(1-cos t)/2,
	// which removes the sqrt end singularities: the integrand is smooth in t
	static vector<double> X, W;
	if (X.empty()) rep(i,0,20) {
		double z = cos(M_PI * (i + 0.75) / 20.5), pp = 0;
		rep(it,0,100) {
			double p1 = 1, p2 = 0;
			rep(j,0,20) { double p3 = p2; p2 = p1; p1 = ((2*j + 1) * z * p2 - j * p3) / (j + 1); }
			pp = 20 * (z * p1 - p2) / (z * z - 1);
			z -= p1 / pp;
		}
		X.push_back(z), W.push_back(2 / ((1 - z * z) * pp * pp));
	}
	double res = 0;
	rep(k,0,sz(xs)-1) {
		double a = xs[k], b = xs[k+1];
		if (b - a < 1e-12) continue;
		rep(q,0,4) rep(i,0,20) {
			double lo = q * M_PI / 4, t = lo + (X[i] + 1) * M_PI / 8;
			res += W[i] * M_PI / 8 * f(a + (b - a) * (1 - cos(t)) / 2) * (b - a) * sin(t) / 2;
		}
	}
	return res;
}

signed main() {
	srand(11);
	rep(it,0,3000) {
		int n = rand() % 6 + 1, R = it % 2 ? 5 : 20;
		vector<P> c; vector<double> r;
		rep(i,0,n) {
			if (i && rand() % 5 == 0) { // duplicate, concentric or tangent cases
				int j = rand() % i;
				c.push_back(c[j]);
				r.push_back(rand() % 2 ? r[j] : (double)(rand() % R + 1));
				continue;
			}
			c.push_back(P(rand() % (2 * R) - R, rand() % (2 * R) - R));
			r.push_back(rand() % R + (it % 7 == 0 ? 0 : 1));
		}
		double a = circleUnion(c, r), b = brute(c, r);
		if (abs(a - b) > 1e-6 * max(1.0, b)) {
			cout << a << " " << b << endl;
			rep(i,0,n) cout << c[i] << " " << r[i] << endl;
			assert(0);
		}
	}
	// exact checks
	vector<P> c = {P(0, 0), P(0, 0), P(1, 0)}; vector<double> r = {1, 1, 1};
	assert(abs(circleUnion(c, r) - (4 * M_PI / 3 + sqrt(3) / 2)) < 1e-9);
	c = {P(0, 0), P(2, 0)}, r = {1, 1}; // tangent
	assert(abs(circleUnion(c, r) - 2 * M_PI) < 1e-9);
	cout << "Tests passed!" << endl;
}
