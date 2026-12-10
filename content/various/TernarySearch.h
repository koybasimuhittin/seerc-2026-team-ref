/**
 * Author: Simon Lindholm
 * Date: 2015-05-12
 * License: CC0
 * Source: own work
 * Description:
 * Find the smallest i in $[a,b]$ that maximizes $f(i)$, assuming that $f(a) < \dots < f(i) \ge \dots \ge f(b)$.
 * To reverse which of the sides allows non-strict inequalities, change the < marked with (A) to <=, and reverse the loop at (B).
 * To minimize $f$, change it to >, also at (B).
 * Usage:
	int ind = tern_search(0,n-1,[\&](int i){return a[i];});
 * Time: O(\log(b-a))
 * Status: tested
 */
#pragma once

template<class F>
int tern_search(int lo, int hi, F f) {
	assert(lo <= hi);
	while (hi - lo >= 5) {
		int mid = (lo + hi) / 2;
		if (f(mid) < f(mid + 1)) lo = mid; // (A)
		else hi = mid + 1;
	}
	for (int i = lo + 1; i < hi + 1; i++)
		if (f(lo) < f(i)) lo = i; // (B)
	return lo;
}
