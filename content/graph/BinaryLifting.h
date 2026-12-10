/**
 * Author: Muhittin Koybasi
 * Description: Binary lifting. \texttt{jump(a, k)} is the k-th ancestor of a.
 * Call dfs(root, root) first.
 * Time: construction $O(N \log N)$, queries $O(\log N)$
 */
#pragma once

int lca[N][20], depth[N];
vector<int> adj[N];

void dfs(int node, int parent) {
	lca[node][0] = parent;
	for (int i = 1; i < 20; i++)
		lca[node][i] = lca[lca[node][i - 1]][i - 1];
	for (auto child : adj[node]) {
		if (child == parent) continue;
		depth[child] = depth[node] + 1; dfs(child, node);
	}
}
int jump(int a, int k) {
	for (int i = 0; i < 20; i++) if (k & (1 << i)) a = lca[a][i];
	return a;
}
int get_lca(int a, int b) {
	if (depth[a] > depth[b]) swap(a, b);
	b = jump(b, depth[b] - depth[a]);
	if (a == b) return a;
	for (int i = 19; i >= 0; i--) {
		if (lca[a][i] != lca[b][i]) {
			a = lca[a][i]; b = lca[b][i];
		}
	}
	return lca[a][0];
}
