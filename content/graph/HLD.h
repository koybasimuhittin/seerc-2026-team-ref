/**
 * Author: Muhittin Koybasi
 * Description: Decomposes a tree into vertex disjoint heavy paths and light
 * edges such that the path from any leaf to the root contains at most log(n)
 * light edges. Supports commutative path and subtree updates/queries.
 * $n$ is the number of nodes. Set EDGES to 1 if the values are on the edges (stored in the deeper node).
 * Usage: dfs(root, 0); decompose(root, root);
 * arr[pos[i]] = value of node i; build(1, 0, n - 1);
 * Time: O((\log N)^2)
 */
#pragma once

#include "../data-structures/LazySegmentTree.h"

const int EDGES = 0;
vector<int> adj[N];
int sz[N], par[N], depth[N], heavy[N], head[N], pos[N], timer;

void dfs(int node, int parent) {
	sz[node] = 1; par[node] = parent; heavy[node] = -1;
	for (auto child : adj[node]) {
		if (child == parent) continue;
		depth[child] = depth[node] + 1; dfs(child, node);
		sz[node] += sz[child];
		if (heavy[node] == -1 || sz[child] > sz[heavy[node]])
			heavy[node] = child;
	}
}
void decompose(int node, int h) {
	head[node] = h; pos[node] = timer++;
	if (heavy[node] != -1) decompose(heavy[node], h);
	for (auto child : adj[node])
		if (child != par[node] && child != heavy[node])
			decompose(child, child);
}
void update_path(int a, int b, long long val) {
	while (head[a] != head[b]) {
		if (depth[head[a]] < depth[head[b]]) swap(a, b);
		update(1, 0, n - 1, pos[head[a]], pos[a], INF, val);
		a = par[head[a]];
	}
	if (depth[a] > depth[b]) swap(a, b);
	update(1, 0, n - 1, pos[a] + EDGES, pos[b], INF, val);
}
long long get_path(int a, int b) {
	long long res = -INF;
	while (head[a] != head[b]) {
		if (depth[head[a]] < depth[head[b]]) swap(a, b);
		res = max(res, get(1, 0, n - 1, pos[head[a]], pos[a]));
		a = par[head[a]];
	}
	if (depth[a] > depth[b]) swap(a, b);
	return max(res, get(1, 0, n - 1, pos[a] + EDGES, pos[b]));
}
long long get_subtree(int a) {
	return get(1, 0, n - 1, pos[a] + EDGES, pos[a] + sz[a] - 1);
}
