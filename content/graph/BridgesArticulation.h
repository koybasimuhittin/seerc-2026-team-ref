/**
 * Author: Muhittin Koybasi
 * Description: Finds the bridges and the articulation points (cut vertices) of an undirected graph.
 * Works with multiple edges and self loops.
 * Usage: for each node: if (!tin[node]) dfs(node);
 * Time: O(V + E)
 * Status: stress-tested
 */
#pragma once

vector<int> adj[N];
int tin[N], low[N], timer;
vector<pair<int, int>> bridges;
bool is_articulation[N];

void dfs(int node, int parent = -1) {
	tin[node] = low[node] = ++timer;
	int children = 0;
	bool parent_skipped = false;
	for (auto to : adj[node]) {
		if (to == parent && !parent_skipped) {
			parent_skipped = true; continue;
		}
		if (tin[to]) low[node] = min(low[node], tin[to]);
		else {
			dfs(to, node);
			low[node] = min(low[node], low[to]);
			children++;
			if (low[to] > tin[node]) bridges.push_back({node, to});
			if (low[to] >= tin[node] && parent != -1)
				is_articulation[node] = true;
		}
	}
	if (parent == -1 && children > 1)
		is_articulation[node] = true;
}
