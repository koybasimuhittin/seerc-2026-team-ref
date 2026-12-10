/**
 * Author: Muhittin Koybasi
 * Description: Range set, range add, range max on arr[0..n-1].
 * All ranges are inclusive. \texttt{lazy\_set[v] == INF} means no pending set.
 * Usage: build(1, 0, n - 1);
 * update(1, 0, n - 1, l, r, INF, x); // add x to [l, r]
 * update(1, 0, n - 1, l, r, x, 0); // set [l, r] to x
 * get(1, 0, n - 1, l, r);
 * Time: O(\log N)
 */
#pragma once

const long long INF = 1e18;
long long seg[4 * N], lazy[4 * N], lazy_set[4 * N];

void build(int v, int tl, int tr) {
	lazy[v] = 0; lazy_set[v] = INF;
	if (tl == tr) { seg[v] = arr[tl]; return; }
	int tm = (tl + tr) / 2;
	build(v * 2, tl, tm); build(v * 2 + 1, tm + 1, tr);
	seg[v] = max(seg[v * 2], seg[v * 2 + 1]);
}
void apply(int v, long long set_val, long long add_val) {
	if (set_val != INF) {
		seg[v] = lazy_set[v] = set_val; lazy[v] = 0;
	}
	seg[v] += add_val; lazy[v] += add_val;
}
void push(int v) {
	apply(v * 2, lazy_set[v], lazy[v]);
	apply(v * 2 + 1, lazy_set[v], lazy[v]);
	lazy[v] = 0; lazy_set[v] = INF;
}
void update(int v, int tl, int tr, int l, int r,
	long long set_val, long long add_val) {
	if (l > tr || r < tl) return;
	if (l <= tl && tr <= r) {
		apply(v, set_val, add_val); return;
	}
	push(v);
	int tm = (tl + tr) / 2;
	update(v * 2, tl, tm, l, r, set_val, add_val);
	update(v * 2 + 1, tm + 1, tr, l, r, set_val, add_val);
	seg[v] = max(seg[v * 2], seg[v * 2 + 1]);
}
long long get(int v, int tl, int tr, int l, int r) {
	if (l > tr || r < tl) return -INF;
	if (l <= tl && tr <= r) return seg[v];
	push(v);
	int tm = (tl + tr) / 2;
	return max(get(v * 2, tl, tm, l, r),
		get(v * 2 + 1, tm + 1, tr, l, r));
}
