/**
 * Author: Oleksandr Bacherikov, chilli
 * Date: 2019-05-07
 * License: Boost Software License
 * Source: https://github.com/AlCash07/ACTL/blob/master/include/actl/geometry/algorithm/intersect/line_convex_polygon.hpp
 * Description: Line-convex polygon intersection. The polygon must be ccw and have no collinear points.
 * line\_hull(a, b, poly) returns a pair describing the intersection of a line with the polygon:
 *  \begin{itemize*}
 *    \item $(-1, -1)$ if no collision,
 *    \item $(i, -1)$ if touching the corner $i$,
 *    \item $(i, i)$ if along side $(i, i+1)$,
 *    \item $(i, j)$ if crossing sides $(i, i+1)$ and $(j, j+1)$.
 *  \end{itemize*}
 *  In the last case, if a corner $i$ is crossed, this is treated as happening on side $(i, i+1)$.
 *  The points are returned in the same order as the line hits the polygon.
 * \texttt{extr\_vertex} returns the point of a hull with the max projection onto a line.
 * Time: O(\log n)
 * Status: stress-tested
 */
#pragma once

#include "Point.h"

#define cmp(i, j) \
	sgn(dir.perp().cross(poly[(i) % n] - poly[(j) % n]))
#define extr(i) cmp(i + 1, i) >= 0 && cmp(i, i - 1 + n) < 0
template<class P> int extr_vertex(vector<P>& poly, P dir) {
	int n = poly.size(), lo = 0, hi = n;
	if (extr(0)) return 0;
	while (lo + 1 < hi) {
		int m = (lo + hi) / 2;
		if (extr(m)) return m;
		int ls = cmp(lo + 1, lo), ms = cmp(m + 1, m);
		(ls < ms || (ls == ms && ls == cmp(lo, m)) ? hi : lo) = m;
	}
	return lo;
}

#define cmp_l(i) sgn(a.cross(poly[i], b))
template<class P>
array<int, 2> line_hull(P a, P b, vector<P>& poly) {
	int end_a = extr_vertex(poly, (a - b).perp());
	int end_b = extr_vertex(poly, (b - a).perp());
	if (cmp_l(end_a) < 0 || cmp_l(end_b) > 0) return {-1, -1};
	array<int, 2> res;
	for (int i = 0; i < 2; i++) {
		int lo = end_b, hi = end_a, n = poly.size();
		while ((lo + 1) % n != hi) {
			int m = ((lo + hi + (lo < hi ? 0 : n)) / 2) % n;
			(cmp_l(m) == cmp_l(end_b) ? lo : hi) = m;
		}
		res[i] = (lo + !cmp_l(hi)) % n; swap(end_a, end_b);
	}
	if (res[0] == res[1]) return {res[0], -1};
	if (!cmp_l(res[0]) && !cmp_l(res[1]))
		switch ((res[0] - res[1] + (int)poly.size() + 1) %
			(int)poly.size()) {
		case 0: return {res[0], res[0]};
		case 2: return {res[1], res[1]};
		}
	return res;
}
