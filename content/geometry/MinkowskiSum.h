/**
 * Author: Muhittin Koybasi
 * Description: Convex polygon of all the points $a + b$ with $a$ in A and $b$ in B. Both must be convex and ccw, like the result of ConvexHull.
 * The distance between A and B is the distance from the origin to the sum of A and $-$B (0 if it is inside).
 * Time: O(N + M)
 * Status: stress-tested
 */
#pragma once

#include "Point.h"

template<class P>
vector<P> minkowski(vector<P> a, vector<P> b) {
	for (auto* v : {&a, &b}) { // start at the lowest point
		rotate(v->begin(), min_element(v->begin(), v->end(),
			[](P x, P y) { return tie(x.y, x.x) < tie(y.y, y.x); }),
			v->end());
		v->push_back((*v)[0]);
	}
	vector<P> res;
	int n = (int)a.size() - 1, m = (int)b.size() - 1;
	int i = 0, j = 0;
	while (i < n || j < m) {
		res.push_back(a[i] + b[j]);
		int side = 0;
		if (i == n) side = -1;
		else if (j == m) side = 1;
		else side = sgn((a[i + 1] - a[i]).cross(b[j + 1] - b[j]));
		if (side >= 0) i++;
		if (side <= 0) j++;
	}
	return res;
}
