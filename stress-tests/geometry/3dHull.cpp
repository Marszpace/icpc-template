#include "../utilities/template.h"

#include "../../content/geometry/3dHull.h"
#include "../../content/geometry/PolyhedronVolume.h"

double rd() { return rand() / (double)RAND_MAX * 20 - 10; }

signed main() {
	srand(13);
	rep(it,0,3000) {
		int n = 4 + rand() % 10;
		vector<P3> A(n);
		for (auto& p : A) p = P3(rd(), rd(), rd());
		vector<F> h = hull3d(A);
		// brute force: faces are the triples with all other points on one side
		set<array<int, 3>> bf, hf;
		double vol = 0;
		rep(i,0,n) rep(j,i+1,n) rep(k,j+1,n) {
			P3 q = (A[j] - A[i]).cross(A[k] - A[i]);
			int pos = 0, neg = 0;
			rep(l,0,n) if (l != i && l != j && l != k)
				(q.dot(A[l] - A[i]) > 0 ? pos : neg)++;
			if (pos && neg) continue;
			bf.insert({i, j, k});
			vol += (pos ? -1 : 1) * A[i].cross(A[j]).dot(A[k]) / 6; // outward orientation
		}
		for (F& f : h) {
			array<int, 3> t = {f.a, f.b, f.c}; sort(all(t));
			assert(!hf.count(t)); hf.insert(t);
			// outward: every point is on the inner side, and a, b, c is ccw seen from outside
			rep(l,0,n) assert(f.q.dot(A[l] - A[f.a]) < 1e-9);
			assert((A[f.b] - A[f.a]).cross(A[f.c] - A[f.a]).dot(f.q) > 0);
		}
		assert(hf == bf);
		double v = signedPolyVolume(A, h);
		assert(v > 0 && abs(v - vol) < 1e-6);
	}
	// volume of the unit cube, slightly perturbed so no four points are coplanar
	vector<P3> C;
	rep(m,0,8) C.push_back(P3(m & 1, m >> 1 & 1, m >> 2 & 1) + P3(rd(), rd(), rd()) * 1e-7);
	assert(abs(signedPolyVolume(C, hull3d(C)) - 1) < 1e-5);
	// Point3D
	P3 x(1, 0, 0), y(0, 1, 0), z(0, 0, 1);
	assert((x.rotate(M_PI / 2, z) - y).dist() < 1e-12); // ccw around the axis
	assert((y.rotate(M_PI / 2, x) - z).dist() < 1e-12);
	assert(x.cross(y) == z && abs(P3(3, 4, 12).dist() - 13) < 1e-12);
	assert((x.normal(y) - z).dist() < 1e-12 && abs(P3(2, 3, 6).unit().dist() - 1) < 1e-12);
	assert(abs(y.phi() - M_PI / 2) < 1e-12 && abs(P3(1, 0, sqrt(3)).theta() - M_PI / 6) < 1e-12);
	// big input
	vector<P3> B(2000);
	for (auto& p : B) p = P3(rd(), rd(), rd());
	vector<F> h = hull3d(B);
	for (F& f : h) for (auto& p : B) assert(f.q.dot(p - B[f.a]) < 1e-9);
	cout << "Tests passed!" << endl;
}
