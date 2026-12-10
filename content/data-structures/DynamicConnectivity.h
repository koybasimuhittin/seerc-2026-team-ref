/**
 * Author: Muhittin Koybasi
 * Description: Offline: edges are added and removed, \texttt{answer(t)} is called for each moment $t$
 * with the DSU of that moment ready. Set \texttt{components} to the number of nodes first.
 * Usage: add_edge(1, 0, q - 1, l, r, {a, b}); // the edge exists at moments l..r
 *  solve(1, 0, q - 1);
 * Time: O(Q \log^2 Q)
 * Status: stress-tested
 */
#pragma once

#include "UnionFindRollback.h"

vector<pair<int, int>> edges[4 * N];
int components;

void add_edge(int v, int tl, int tr, int l, int r,
	pair<int, int> edge) {
	if (l > tr || r < tl) return;
	if (l <= tl && tr <= r) { edges[v].push_back(edge); return; }
	int tm = (tl + tr) / 2;
	add_edge(v * 2, tl, tm, l, r, edge);
	add_edge(v * 2 + 1, tm + 1, tr, l, r, edge);
}
void solve(int v, int tl, int tr) {
	int time = history.size(), old_components = components;
	for (auto [a, b] : edges[v]) if (merge(a, b)) components--;
	if (tl == tr) answer(tl);
	else {
		int tm = (tl + tr) / 2;
		solve(v * 2, tl, tm); solve(v * 2 + 1, tm + 1, tr);
	}
	rollback(time); components = old_components;
}
