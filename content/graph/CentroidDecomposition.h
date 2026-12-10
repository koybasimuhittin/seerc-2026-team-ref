/**
 * Author: Muhittin Koybasi
 * Description: Every node becomes a centroid once; \texttt{solve(c)} must handle the paths through $c$
 * in its current component (skip \texttt{removed} nodes), in time linear in the component.
 * In \texttt{solve}, for each child first count its paths with the earlier children, then add it.
 * Usage: build_centroid(root);
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

vector<int> adj[N];
int subtree_size[N];
bool removed[N];

int get_subtree_size(int node, int parent = -1) {
	subtree_size[node] = 1;
	for (auto child : adj[node]) {
		if (child == parent || removed[child]) continue;
		subtree_size[node] += get_subtree_size(child, node);
	}
	return subtree_size[node];
}
int get_centroid(int node, int tree_size, int parent = -1) {
	for (auto child : adj[node]) {
		if (child == parent || removed[child]) continue;
		if (subtree_size[child] * 2 > tree_size)
			return get_centroid(child, tree_size, node);
	}
	return node;
}
void build_centroid(int node) {
	int c = get_centroid(node, get_subtree_size(node));
	removed[c] = true; solve(c);
	for (auto child : adj[c])
		if (!removed[child]) build_centroid(child);
}
