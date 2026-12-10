/**
 * Author: Muhittin Koybasi
 * Description: Constant time LCA using a sparse table over the dfs order.
 * Call dfs(root, root) and \texttt{build\_sparse(n)} first.
 * dist(a, b) = depth[a] + depth[b] - 2 * depth[\texttt{get\_lca(a, b)}].
 * Time: $O(N \log N + Q)$
 */
#pragma once

#include "../data-structures/RMQ.h"

int tin[N], order[N], timer;
vector<int> adj[N];

void dfs(int node, int parent) {
	order[timer] = node; arr[timer] = tin[parent];
	tin[node] = timer++;
	for (auto child : adj[node])
		if (child != parent) dfs(child, node);
}
int get_lca(int a, int b) {
	if (a == b) return a;
	a = tin[a]; b = tin[b];
	if (a > b) swap(a, b);
	return order[get_min(a + 1, b)];
}
