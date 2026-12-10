/**
 * Author: Muhittin Koybasi
 * Description: Disjoint-set data structure with undo. Set parent[i] = i, sz[i] = 1 first.
 * If undo is not needed, skip history and rollback() and add path compression.
 * Usage: int time = history.size(); ...; rollback(time);
 * Time: $O(\log(N))$
 */
#pragma once

int parent[N], sz[N];
vector<int> history;

int get_parent(int a) {
	while (parent[a] != a) a = parent[a];
	return a;
}
bool merge(int a, int b) {
	a = get_parent(a); b = get_parent(b);
	if (a == b) return false;
	if (sz[a] < sz[b]) swap(a, b);
	history.push_back(b); parent[b] = a; sz[a] += sz[b];
	return true;
}
void rollback(int time) {
	while (history.size() > time) {
		int b = history.back(); history.pop_back();
		sz[parent[b]] -= sz[b]; parent[b] = b;
	}
}
