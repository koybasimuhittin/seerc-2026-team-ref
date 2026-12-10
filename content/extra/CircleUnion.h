/**
 * Author: Berk Sel
 * Description: Area of the union of circles (centers c, radii r). Equal circles are counted once.
 * Each circle adds the arcs of its border that no other circle covers, by Green's theorem.
 * Time: O(n^2 \log n)
 * Status: stress-tested
 */
#pragma once

#include "../geometry/Point.h"

typedef Point<double> P;
double circle_union(vector<P> c, vector<double> r) {
	int n = c.size();
	double res = 0, e = 1e-9;
	for (int i = 0; i < n; i++) {
		vector<pair<double, double>> s;
		bool in = false;
		for (int j = 0; j < n && !in; j++) {
			if (j == i) continue;
			double d = (c[j] - c[i]).dist(), x = d + r[i] - r[j];
			if (x < -e || (x <= e && j < i))
				in = true; // circle i is covered by circle j
			else if (d < r[i] + r[j] - e && d + r[j] > r[i] + e) {
				double q = r[i] * r[i] + d * d - r[j] * r[j];
				q = max(-1.0, min(1.0, q / (2 * r[i] * d)));
				double a = (c[j] - c[i]).angle(), b = acos(q);
				double lo = a - b, hi = a + b, T = 2 * M_PI;
				if (lo < -M_PI) {
					s.push_back({lo + T, M_PI}); lo = -M_PI;
				}
				if (hi > M_PI) {
					s.push_back({-M_PI, hi - T}); hi = M_PI;
				}
				s.push_back({lo, hi});
			}
		}
		if (in) continue;
		sort(s.begin(), s.end());
		s.push_back({M_PI, M_PI});
		auto F = [&](double t) {
			P o = c[i] * r[i];
			return r[i] * r[i] * t + o.x * sin(t) - o.y * cos(t);
		};
		double at = -M_PI;
		for (auto [l, h] : s) {
			if (l > at) res += F(l) - F(at);
			at = max(at, h);
		}
	}
	return res / 2;
}
