/**
 * Author: Per Austrin
 * Date: 2004-02-08
 * License: CC0
 * Description: Finds the real roots to a polynomial.
 * Usage: poly_roots({{2,-3,1}},-1e9,1e9) // solve x^2-3x+2 = 0
 * Time: O(n^2 \log(1/\epsilon))
 */
#pragma once

#include "Polynomial.h"

vector<double> poly_roots(Poly p, double xmin, double xmax) {
	if (p.a.size() == 2) return {-p.a[0] / p.a[1]};
	vector<double> ret;
	Poly der = p; der.diff();
	auto points = poly_roots(der, xmin, xmax);
	points.push_back(xmin - 1); points.push_back(xmax + 1);
	sort(begin(points), end(points));
	for (int i = 0; i < points.size() - 1; i++) {
		double lo = points[i], hi = points[i + 1];
		bool sign = p(lo) > 0;
		if (sign ^ (p(hi) > 0)) {
			for (int it = 0; it < 60; it++) {
				double mid = (lo + hi) / 2, val = p(mid);
				if ((val <= 0) ^ sign) lo = mid;
				else hi = mid;
			}
			ret.push_back((lo + hi) / 2);
		}
	}
	return ret;
}
