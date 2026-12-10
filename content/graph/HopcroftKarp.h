/**
 * Author: Adam Soltan
 * Date: 2026-01-13
 * License: CC0
 * Description: Fast bipartite matching algorithm. Graph $adj$ should be a list
 * of neighbors of the left partition, and $match$ should be a vector full of
 * $-1$'s of the same size as the right partition. Returns the size of
 * the matching. $match[i]$ will be the match for vertex $i$ on the right side,
 * or $-1$ if it's not matched.
 * Time: O(E \sqrt{V})
 * Status: stress-tested by MinimumVertexCover and tested on Library Checker
 */
#pragma once

int hopcroft_karp(
	vector<vector<int>>& adj, vector<int>& match) {
	int n = adj.size(), res = 0;
	vector<int> left_match(n, -1), q(n), level(n);
	auto dfs = [&](auto dfs, int u) -> bool {
		int next = exchange(level[u], 0) + 1;
		for (int v : adj[u]) {
			int w = match[v];
			if (w == -1 || (level[w] == next && dfs(dfs, w))) {
				left_match[u] = v; match[v] = u; return 1;
			}
		}
		return 0;
	};
	while (true) {
		int tail = 0, found = 0;
		level.assign(n, 0);
		for (int u = 0; u < n; u++)
			if (left_match[u] == -1) { q[tail++] = u; level[u] = 1; }
		for (int head = 0; head < tail; head++)
			for (int v : adj[q[head]]) {
				int w = match[v];
				if (w == -1) found = 1;
				else if (!level[w]) {
					level[w] = level[q[head]] + 1; q[tail++] = w;
				}
			}
		if (!found) return res;
		for (int u = 0; u < n; u++)
			if (left_match[u] == -1) res += dfs(dfs, u);
	}
}
