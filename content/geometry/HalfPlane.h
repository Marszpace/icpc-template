/**
 * Author: Claude
 * Date: 2026-10-29
 * License: CC0
 * Source: https://cp-algorithms.com/geometry/halfplane-intersection.html
 * Description: Half-plane $(s, e)$ = left of $s \to e$. Returns the intersection in ccw order, empty if empty (or degenerate).
 * Use doubles; add a big bounding box if it may be unbounded.
 * Usage: vector<P> poly = halfPlanes({{s1, e1}, {s2, e2}, ...});
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

#include "lineIntersection.h"

template<class P> vector<P> halfPlanes(vector<pair<P, P>> h) {
	typedef pair<P, P> H;
	const double eps = 1e-9;
	auto dir = [](H& l) { return l.second - l.first; };
	auto out = [&](H& l, P p) { return dir(l).cross(p - l.first) < -eps; };
	auto inter = [](H& a, H& b) {
		return lineInter(a.first, a.second, b.first, b.second).second; };
	sort(all(h), [&](H a, H b) { return dir(a).angle() < dir(b).angle(); });
	vector<H> q(sz(h));
	int a = 0, b = 0;
	for (H& l : h) {
		for (; b - a > 1 && out(l, inter(q[b-2], q[b-1])); b--);
		for (; b - a > 1 && out(l, inter(q[a], q[a+1])); a++);
		if (b > a && fabs(dir(l).cross(dir(q[b-1]))) < eps) {
			if (dir(l).dot(dir(q[b-1])) < 0) return {};
			if (out(l, q[b-1].first)) b--; // same dir, l tighter
			else continue;
		}
		q[b++] = l;
	}
	for (; b - a > 2 && out(q[a], inter(q[b-2], q[b-1])); b--);
	for (; b - a > 2 && out(q[b-1], inter(q[a], q[a+1])); a++);
	if (b - a < 3) return {};
	rep(i,a,b) // bounded: turns left by < pi at each corner
		if (dir(q[i]).cross(dir(q[i+1 == b ? a : i+1])) < eps) return {};
	vector<P> r;
	rep(i,a,b) r.push_back(inter(q[i], q[i+1 == b ? a : i+1]));
	return r;
}
