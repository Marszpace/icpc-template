/**
 * Author: Claude
 * Date: 2026-12-06
 * License: CC0
 * Source: rotating calipers (Toussaint)
 * Description: Minimum width and minimum-area bounding rectangle of a ccw hull without collinear points; both have
 * a side on a hull edge. 0 for fewer than 3 points.
 * Time: O(n)
 * Status: stress-tested
 */
#pragma once
#include "Point.h"

template<class P>
pair<double, double> hullWidth(vector<P> h) { // {width, area}
	int n = sz(h), j = 1, k = 1, l = 0;
	if (n < 3) return {0, 0};
	double w = 1e300, a = 1e300;
	auto at = [&](int t) { return h[t % n]; };
	rep(i,0,n) {
		P o = h[i], e = at(i + 1) - o;
		while (e.cross(at(j + 1) - o) > e.cross(at(j) - o)) j++;
		while (e.dot(at(k + 1) - o) > e.dot(at(k) - o)) k++;
		if (!i) l = j;
		while (e.dot(at(l + 1) - o) < e.dot(at(l) - o)) l++;
		double d = e.dist(), hi = (double)e.cross(at(j) - o) / d;
		w = min(w, hi);
		a = min(a, hi * (double)e.dot(at(k) - at(l)) / d);
	}
	return {w, a};
}
