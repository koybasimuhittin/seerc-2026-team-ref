/**
 * Author: Muhittin Koybasi
 * Description: Segment tree that only creates the nodes it needs, so positions can go up to $10^9$.
 * Node 0 is the empty tree. \texttt{merge} joins two trees into $a$ ($b$ cannot be used after that).
 * Usage: root = update(root, 0, MX, pos, x);
 *  root[node] = merge(root[node], root[child]);
 * Time: O(\log MX) per operation, all merges together $O(\log MX)$ per update
 * Status: stress-tested
 */
#pragma once

struct Node {
	int l, r;
	long long sum;
};
vector<Node> seg(1);

int update(int v, int tl, int tr, int pos, long long x) {
	if (!v) { v = seg.size(); seg.push_back({0, 0, 0}); }
	seg[v].sum += x;
	if (tl == tr) return v;
	int tm = (tl + tr) / 2;
	if (pos <= tm) {
		int child = update(seg[v].l, tl, tm, pos, x);
		seg[v].l = child;
	} else {
		int child = update(seg[v].r, tm + 1, tr, pos, x);
		seg[v].r = child;
	}
	return v;
}
long long get(int v, int tl, int tr, int l, int r) {
	if (!v || l > tr || r < tl) return 0;
	if (l <= tl && tr <= r) return seg[v].sum;
	int tm = (tl + tr) / 2;
	return get(seg[v].l, tl, tm, l, r) +
		get(seg[v].r, tm + 1, tr, l, r);
}
int merge(int a, int b) {
	if (!a || !b) return a + b;
	seg[a].sum += seg[b].sum;
	seg[a].l = merge(seg[a].l, seg[b].l);
	seg[a].r = merge(seg[a].r, seg[b].r);
	return a;
}
