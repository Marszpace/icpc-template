/**
 * Author: Mattias de Zalenski
 * Date: 2002-11-04
 * Description: Volume of a polyhedron with triangular faces pointing outwards, e.g. from \texttt{hull3d}.
 * Status: stress-tested
 */
#pragma once

template<class V, class L>
double signedPolyVolume(const V& p, const L& trilist) {
	double v = 0;
	for (auto i : trilist) v += p[i.a].cross(p[i.b]).dot(p[i.c]);
	return v / 6;
}
