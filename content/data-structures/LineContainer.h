/**
 * Author: Simon Lindholm
 * Date: 2017-04-20
 * License: CC0
 * Source: own work
 * Description: Container where you can add lines of the form kx+m, and query maximum values at points x.
 *  Useful for dynamic programming (``convex hull trick'').
 * Time: O(\log N)
 * Status: stress-tested
 */
#pragma once

struct Line {
	mutable long long k, m, p; // best until x = p
	bool operator<(const Line& o) const { return k < o.k; }
	bool operator<(long long x) const { return p < x; }
};

struct LineContainer : multiset<Line, less<>> {
	// (for doubles, use inf = 1/.0, div(a,b) = a/b)
	static const long long inf = LLONG_MAX;
	long long div(long long a, long long b) { // floored division
		return a / b - ((a ^ b) < 0 && a % b);
	}
	bool intersect(iterator cur, iterator next) {
		if (next == end()) { cur->p = inf; return 0; }
		if (cur->k == next->k)
			cur->p = cur->m > next->m ? inf : -inf;
		else cur->p = div(next->m - cur->m, cur->k - next->k);
		return cur->p >= next->p;
	}
	void add(long long k, long long m) {
		auto next = insert({k, m, 0}), cur = next++, prev = cur;
		while (intersect(cur, next)) next = erase(next);
		if (prev != begin() && intersect(--prev, cur))
			intersect(prev, cur = erase(cur));
		while ((cur = prev) != begin() && (--prev)->p >= cur->p)
			intersect(prev, erase(cur));
	}
	long long query(long long x) {
		assert(!empty());
		auto line = *lower_bound(x);
		return line.k * x + line.m;
	}
};
