/**
 * Author: Simon Lindholm
 * Date: 2019-12-31
 * License: CC0
 * Source: folklore
 * Description: Eulerian undirected/directed path/cycle algorithm.
 * Input should be a vector of (dest, global edge index), where
 * for undirected graphs, forward/backward edges have the same index.
 * Returns a list of nodes in the Eulerian path/cycle starting at src (a cycle also ends there), or
 * empty list if no cycle/path exists.
 * To get edge indices back, add .second to st and path.
 * Time: O(V + E)
 * Status: stress-tested
 */
#pragma once

vector<int> euler_walk(vector<vector<pair<int, int>>>& adj,
	int nedges, int src = 0) {
	int n = adj.size();
	vector<int> deg(n), ptr(n), used(nedges), path, st = {src};
	deg[src]++; // to allow Euler paths, not just cycles
	while (!st.empty()) {
		int node = st.back(), &i = ptr[node];
		if (i == adj[node].size()) {
			path.push_back(node); st.pop_back(); continue;
		}
		auto [to, e] = adj[node][i++];
		if (used[e]) continue;
		deg[node]--; deg[to]++; used[e] = 1; st.push_back(to);
	}
	for (int d : deg)
		if (d < 0 || (int)path.size() != nedges + 1) return {};
	return {path.rbegin(), path.rend()};
}
