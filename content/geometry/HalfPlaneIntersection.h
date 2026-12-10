/**
 * Author: Muhittin Koybasi
 * Description: Returns the convex polygon (ccw) that is on the left of all the lines $p \to q$; empty if there is none.
 * Coordinates must be smaller than \texttt{BIG}. If the answer is not bounded, it has corners at \texttt{BIG}.
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

#include "Point.h"
#include "lineIntersection.h"

typedef Point<long double> P;
typedef pair<P, P> Line;
const double EPS = 1e-9, BIG = 1e6;

int half(P a) { return a.y < 0 || (a.y == 0 && a.x < 0); }
P inter(Line a, Line b) {
	return line_inter(a.first, a.second,
		b.first, b.second).second;
}
bool out(Line a, P p) {
	P dir = a.second - a.first;
	return dir.cross(p - a.first) < -EPS * dir.dist();
}
vector<P> half_planes(vector<Line> lines) {
	P c = P(BIG, -BIG);
	for (int i = 0; i < 4; i++) {
		lines.push_back({c, c.perp()}); c = c.perp();
	}
	sort(lines.begin(), lines.end(), [](Line a, Line b) {
		P d1 = a.second - a.first, d2 = b.second - b.first;
		if (half(d1) != half(d2)) return half(d1) < half(d2);
		return d1.cross(d2) > 0;
	});
	deque<Line> d;
	for (Line l : lines) {
		while (d.size() > 1 &&
			out(l, inter(d.back(), d[d.size() - 2]))) d.pop_back();
		while (d.size() > 1 && out(l, inter(d[0], d[1])))
			d.pop_front();
		if (!d.empty()) {
			P d1 = d.back().second - d.back().first;
			P d2 = l.second - l.first;
			if (d1.cross(d2) == 0) { // parallel
				if (d1.dot(d2) < 0) return {};
				if (out(l, d.back().first)) d.back() = l;
				continue;
			}
		}
		d.push_back(l);
	}
	while (d.size() > 2 &&
		out(d[0], inter(d.back(), d[d.size() - 2]))) d.pop_back();
	while (d.size() > 2 && out(d.back(), inter(d[0], d[1])))
		d.pop_front();
	if (d.size() < 3) return {};
	vector<P> res;
	for (int i = 0; i < d.size(); i++)
		res.push_back(inter(d[i], d[(i + 1) % d.size()]));
	return res;
}
