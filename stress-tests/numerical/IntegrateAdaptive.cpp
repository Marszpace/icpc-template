#include "../utilities/template.h"

#include "../../content/numerical/IntegrateAdaptive.h"

signed main() {
	srand(19);
	auto near = [](double a, double b) { return abs(a - b) < 1e-6 * max(1.0, abs(b)); };
	assert(near(quad(0, 1, [](double x) { return x * x; }), 1.0 / 3));
	int cnt = 0; // adaptive: few evaluations on a smooth function (357 now)
	assert(near(quad(0, M_PI, [&](double x) { cnt++; return sin(x); }), 2));
	assert(cnt < 1000);
	assert(near(quad(-1, 2, [](double x) { return abs(x - 0.3); }), (1.3 * 1.3 + 1.7 * 1.7) / 2));
	assert(near(quad(0, 1, [](double x) { return sqrt(x); }), 2.0 / 3));
	assert(near(quad(-5, 5, [](double x) { return exp(-x * x); }), sqrt(M_PI) * erf(5)));
	assert(near(quad(-1, 1, [](double x) { return 2 * sqrt(max(0.0, 1 - x * x)); }), M_PI));
	// kink in the middle of a big interval: max of two lines
	assert(near(quad(0, 10, [](double x) { return max(x, 7.3); }), 7.3 * 7.3 + (100 - 7.3 * 7.3) / 2));
	// nested: area of the unit disk as a double integral of an indicator-free function
	double disk = quad(-1, 1, [&](double x) {
		double h = sqrt(max(0.0, 1 - x * x));
		return quad(-h, h, [](double) { return 1.0; }); });
	assert(near(disk, M_PI));
	// random polynomials
	rep(it,0,1000) {
		int deg = rand() % 7; vector<double> p(deg + 1);
		for (auto& v : p) v = rand() % 21 - 10;
		double a = rand() % 11 - 5, b = a + rand() % 6 + 1, ex = 0;
		rep(i,0,deg+1) ex += p[i] * (pow(b, i + 1) - pow(a, i + 1)) / (i + 1);
		double got = quad(a, b, [&](double x) {
			double s = 0; for (int i = deg; i >= 0; i--) s = s * x + p[i]; return s; });
		assert(near(got, ex));
	}
	cout << "Tests passed!" << endl;
}
