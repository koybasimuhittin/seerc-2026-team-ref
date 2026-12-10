/**
 * Author: Muhittin Koybasi
 * Description: Kosaraju. Finds the strongly connected components of a directed graph.
 * component[] is in topological order: edges go from smaller to larger components.
 * Usage: adj[a].push_back(b); adj_rev[b].push_back(a); scc(n);
 * Time: O(E + V)
 */
#pragma once

vector<int> adj[N], adj_rev[N], order;
int component[N], scc_count;
bool visited[N];

void dfs1(int node) {
	visited[node] = true;
	for (auto child : adj[node])
		if (!visited[child]) dfs1(child);
	order.push_back(node);
}
void dfs2(int node, int color) {
	component[node] = color;
	for (auto child : adj_rev[node])
		if (component[child] == -1) dfs2(child, color);
}
void scc(int n) {
	fill(component, component + n, -1);
	for (int i = 0; i < n; i++) if (!visited[i]) dfs1(i);
	for (int i = n - 1; i >= 0; i--)
		if (component[order[i]] == -1) dfs2(order[i], scc_count++);
}
