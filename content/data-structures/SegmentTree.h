/**
 * Author: Muhittin Koybasi
 * Description: Point update, range query on arr[0..n-1].
 * All ranges are inclusive. Change \texttt{combine} and the identity in \texttt{get}.
 * Usage: build(1, 0, n - 1); update(1, 0, n - 1, pos, val);
 * get(1, 0, n - 1, l, r);
 * Time: O(\log N)
 */
#pragma once

int seg[4 * N];

int combine(int a, int b) { return max(a, b); }
void build(int v, int tl, int tr) {
	if (tl == tr) {
		seg[v] = arr[tl];
		return;
	}
	int tm = (tl + tr) / 2;
	build(v * 2, tl, tm);
	build(v * 2 + 1, tm + 1, tr);
	seg[v] = combine(seg[v * 2], seg[v * 2 + 1]);
}
void update(int v, int tl, int tr, int pos, int val) {
	if (tl == tr) {
		seg[v] = val;
		return;
	}
	int tm = (tl + tr) / 2;
	if (pos <= tm) update(v * 2, tl, tm, pos, val);
	else update(v * 2 + 1, tm + 1, tr, pos, val);
	seg[v] = combine(seg[v * 2], seg[v * 2 + 1]);
}
int get(int v, int tl, int tr, int l, int r) {
	if (l > tr || r < tl) return LLONG_MIN; // identity
	if (l <= tl && tr <= r) return seg[v];
	int tm = (tl + tr) / 2;
	return combine(get(v * 2, tl, tm, l, r),
		get(v * 2 + 1, tm + 1, tr, l, r));
}
