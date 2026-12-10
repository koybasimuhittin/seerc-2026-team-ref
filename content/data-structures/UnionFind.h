/**
 * Author: Muhittin Koybasi
 * Description: Disjoint-set data structure. Set p[i] = i, sz[i] = 1 first.
 * \texttt{merge} returns false if a and b were already together.
 * Time: $O(\alpha(N))$
 */
#pragma once

int p[N], sz[N];

int get_parent(int a) {
	if (p[a] == a) return a;
	return p[a] = get_parent(p[a]);
}
bool merge(int a, int b) {
	a = get_parent(a);
	b = get_parent(b);
	if (a == b) return false;
	if (sz[a] < sz[b]) swap(a, b);
	p[b] = a;
	sz[a] += sz[b];
	return true;
}
