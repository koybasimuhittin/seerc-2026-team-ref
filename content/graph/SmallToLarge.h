/**
 * Author: Muhittin Koybasi
 * Description: Number of different colors in each subtree: the smaller map is merged into the larger one.
 * At the end of \texttt{dfs(node)}, \texttt{cnt[node]} has how many times each color appears in the subtree; the parent clears it.
 * Time: O(N \log^2 N)
 * Status: stress-tested
 */
#pragma once

vector<int> adj[N];
map<int, int> cnt[N];
int color[N], ans[N];

void dfs(int node, int parent) {
	cnt[node][color[node]] = 1;
	for (auto child : adj[node]) {
		if (child == parent) continue;
		dfs(child, node);
		if (cnt[node].size() < cnt[child].size())
			swap(cnt[node], cnt[child]);
		for (auto [col, x] : cnt[child]) cnt[node][col] += x;
		cnt[child].clear();
	}
	ans[node] = cnt[node].size();
}
