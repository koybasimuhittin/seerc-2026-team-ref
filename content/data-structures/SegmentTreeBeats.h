/**
 * Author: Muhittin Koybasi
 * Description: Range \texttt{arr[i] = min(arr[i], x)}, range add, range sum. All ranges are inclusive.
 * \texttt{max1} is the maximum, \texttt{max\_cnt} is how many times it appears, \texttt{max2} is the largest value below it.
 * For \texttt{arr[i] \%= x} use a normal segment tree and go down to the leaves while \texttt{max1 >= x}.
 * Usage: build(1, 0, n - 1); chmin(1, 0, n - 1, l, r, x);
 * Time: O(\log^2 N) amortized, $O(\log N)$ without range add
 * Status: stress-tested
 */
#pragma once

const long long INF = 1e18;
struct Node {
	long long sum, max1, max2, add_max, add;
	int max_cnt, len;
};
Node seg[4 * N];

void pull(int v) {
	Node &a = seg[v * 2], &b = seg[v * 2 + 1], &cur = seg[v];
	cur.sum = a.sum + b.sum; cur.len = a.len + b.len;
	cur.max1 = max(a.max1, b.max1);
	cur.max2 = max(a.max2, b.max2);
	cur.max_cnt = 0;
	if (a.max1 == cur.max1) cur.max_cnt += a.max_cnt;
	else cur.max2 = max(cur.max2, a.max1);
	if (b.max1 == cur.max1) cur.max_cnt += b.max_cnt;
	else cur.max2 = max(cur.max2, b.max1);
}
void build(int v, int tl, int tr) {
	if (tl == tr) {
		seg[v] = {arr[tl], arr[tl], -INF, 0, 0, 1, 1};
		return;
	}
	int tm = (tl + tr) / 2;
	build(v * 2, tl, tm); build(v * 2 + 1, tm + 1, tr);
	seg[v].add_max = seg[v].add = 0;
	pull(v);
}
// adds add_max to the maximums and add to the others
void apply(int v, long long add_max, long long add) {
	Node& cur = seg[v];
	cur.sum += add_max * cur.max_cnt +
		add * (cur.len - cur.max_cnt);
	cur.max1 += add_max;
	if (cur.max2 != -INF) cur.max2 += add;
	cur.add_max += add_max; cur.add += add;
}
void push(int v) {
	long long max1 = max(seg[v * 2].max1, seg[v * 2 + 1].max1);
	for (int c = v * 2; c <= v * 2 + 1; c++)
		apply(c, seg[c].max1 == max1 ? seg[v].add_max : seg[v].add,
			seg[v].add);
	seg[v].add_max = seg[v].add = 0;
}
void chmin(int v, int tl, int tr, int l, int r, long long x) {
	if (l > tr || r < tl || seg[v].max1 <= x) return;
	if (l <= tl && tr <= r && seg[v].max2 < x) {
		apply(v, x - seg[v].max1, 0); return;
	}
	push(v);
	int tm = (tl + tr) / 2;
	chmin(v * 2, tl, tm, l, r, x);
	chmin(v * 2 + 1, tm + 1, tr, l, r, x);
	pull(v);
}
void add(int v, int tl, int tr, int l, int r, long long x) {
	if (l > tr || r < tl) return;
	if (l <= tl && tr <= r) { apply(v, x, x); return; }
	push(v);
	int tm = (tl + tr) / 2;
	add(v * 2, tl, tm, l, r, x);
	add(v * 2 + 1, tm + 1, tr, l, r, x);
	pull(v);
}
long long get(int v, int tl, int tr, int l, int r) {
	if (l > tr || r < tl) return 0;
	if (l <= tl && tr <= r) return seg[v].sum;
	push(v);
	int tm = (tl + tr) / 2;
	return get(v * 2, tl, tm, l, r) +
		get(v * 2 + 1, tm + 1, tr, l, r);
}
