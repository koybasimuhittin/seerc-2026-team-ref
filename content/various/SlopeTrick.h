/**
 * Author: Muhittin Koybasi
 * Description: Keeps a convex function $f$ that is the sum of functions like $|x - a|$, starts with $f = 0$. \texttt{min\_f} is its minimum,
 * at every $x$ from \texttt{L.top() + add\_l} to \texttt{R.top() + add\_r}.
 * For $f(x) = \min_{y \le x} f(y)$ clear R, for $\min_{y \ge x}$ clear L.
 * Time: O(\log N)
 * Status: stress-tested
 */
#pragma once

struct SlopeTrick {
	long long min_f = 0, add_l = 0, add_r = 0;
	priority_queue<long long> L;
	priority_queue<long long, vector<long long>,
		greater<long long>> R;
	void add_right(long long a) { // f(x) += max(0, x - a)
		L.push(a - add_l);
		long long x = L.top() + add_l;
		L.pop(); min_f += x - a; R.push(x - add_r);
	}
	void add_left(long long a) { // f(x) += max(0, a - x)
		R.push(a - add_r);
		long long x = R.top() + add_r;
		R.pop(); min_f += a - x; L.push(x - add_l);
	}
	void add_abs(long long a) { // f(x) += |x - a|
		add_left(a); add_right(a);
	}
	// f(x) = min of f(y) for x - b <= y <= x - a
	void shift(long long a, long long b) {
		add_l += a; add_r += b;
	}
};
