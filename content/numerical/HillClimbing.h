/**
 * Author: Simon Lindholm
 * Date: 2015-02-04
 * License: CC0
 * Source: Johan Sannemo
 * Description: Poor man's optimization for unimodal functions.
 * Status: used with great success
 */
#pragma once

typedef array<double, 2> P;

template<class F> pair<double, P> hill_climb(P start, F f) {
	pair<double, P> best(f(start), start);
	for (double step = 1e9; step > 1e-20; step /= 2) {
		for (int j = 0; j < 100; j++)
			for (int dx = -1; dx < 2; dx++)
				for (int dy = -1; dy < 2; dy++) {
					P next = best.second;
					next[0] += dx * step; next[1] += dy * step;
					best = min(best, make_pair(f(next), next));
				}
	}
	return best;
}
