/**
 * Author: Muhittin Koybasi
 * Description: Point add, range sum; \texttt{update} returns the root of the new version and the old ones stay.
 * Version 0 is empty. \texttt{find\_kth} counts only what was added after version $a$, up to version $b$.
 * Usage: root[0] = 0;
 *  root[i + 1] = update(root[i], 0, MX, arr[i], 1);
 *  find_kth(root[l], root[r + 1], 0, MX, k); // k-th smallest in arr[l..r]
 * Time: O(\log MX) time and memory per update
 * Status: stress-tested
 */
#pragma once

struct Node {
	int l, r;
	long long sum;
};
vector<Node> seg(1);

int update(int v, int tl, int tr, int pos, long long x) {
	int id = seg.size();
	seg.push_back(seg[v]); seg[id].sum += x;
	if (tl == tr) return id;
	int tm = (tl + tr) / 2;
	if (pos <= tm) {
		int child = update(seg[v].l, tl, tm, pos, x);
		seg[id].l = child;
	} else {
		int child = update(seg[v].r, tm + 1, tr, pos, x);
		seg[id].r = child;
	}
	return id;
}
long long get(int v, int tl, int tr, int l, int r) {
	if (!v || l > tr || r < tl) return 0;
	if (l <= tl && tr <= r) return seg[v].sum;
	int tm = (tl + tr) / 2;
	return get(seg[v].l, tl, tm, l, r) +
		get(seg[v].r, tm + 1, tr, l, r);
}
int find_kth(int a, int b, int tl, int tr, long long k) {
	if (tl == tr) return tl;
	int tm = (tl + tr) / 2;
	long long cnt = seg[seg[b].l].sum - seg[seg[a].l].sum;
	if (k <= cnt) return find_kth(seg[a].l, seg[b].l, tl, tm, k);
	return find_kth(seg[a].r, seg[b].r, tm + 1, tr, k - cnt);
}
