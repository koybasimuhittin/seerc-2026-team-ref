/**
 * Author: Muhittin Koybasi
 * Description: Add the line $kx + m$ for $x \in [l, r]$, get the minimum at a point.
 * $x$ is in $[0, n - 1]$; compress the points or use a dynamic segment tree for more.
 * Usage: add_line(1, 0, n - 1, l, r, {k, m}); get_min(1, 0, n - 1, x);
 * Time: O(\log N) for whole lines, $O(\log^2 N)$ for segments
 * Status: stress-tested
 */
#pragma once

struct Line {
	long long k = 0, m = 4e18;
	long long at(long long x) { return k * x + m; }
};
Line seg[4 * N];

void add_line(int v, int tl, int tr, int l, int r, Line line) {
	if (l > tr || r < tl) return;
	int tm = (tl + tr) / 2;
	if (tl < l || r < tr) {
		add_line(v * 2, tl, tm, l, r, line);
		add_line(v * 2 + 1, tm + 1, tr, l, r, line);
		return;
	}
	if (line.at(tm) < seg[v].at(tm)) swap(line, seg[v]);
	if (tl == tr) return;
	if (line.at(tl) < seg[v].at(tl))
		add_line(v * 2, tl, tm, l, r, line);
	if (line.at(tr) < seg[v].at(tr))
		add_line(v * 2 + 1, tm + 1, tr, l, r, line);
}
long long get_min(int v, int tl, int tr, int x) {
	long long res = seg[v].at(x);
	if (tl == tr) return res;
	int tm = (tl + tr) / 2;
	if (x <= tm) return min(res, get_min(v * 2, tl, tm, x));
	return min(res, get_min(v * 2 + 1, tm + 1, tr, x));
}
