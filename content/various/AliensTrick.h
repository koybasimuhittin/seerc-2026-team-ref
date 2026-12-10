/**
 * Author: Muhittin Koybasi
 * Description: Largest total when exactly $k$ items are taken, if the answer is concave in $k$.
 * \texttt{f(x)} must return the largest total when any number of items can be taken and each one costs $x$,
 * and the smallest number of items that gives it. All the answers' differences must be in [lo, hi]. For minimums, negate the values.
 * Usage: aliens(-1e9, 1e9, k, f);
 * Time: O(\log(hi - lo)) calls of \texttt{f}
 * Status: stress-tested
 */
#pragma once

template<class F>
long long aliens(long long lo, long long hi, int k, F f) {
	while (lo < hi) {
		long long cost = lo + (hi - lo) / 2;
		if (f(cost).second <= k) hi = cost;
		else lo = cost + 1;
	}
	return f(lo).first + lo * k;
}
