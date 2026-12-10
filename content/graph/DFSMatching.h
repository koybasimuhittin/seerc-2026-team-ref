/**
 * Author: Lukas Polacek
 * Date: 2009-10-28
 * License: CC0
 * Source:
 * Description: Simple bipartite matching algorithm. Graph $adj$ should be a list
 * of neighbors of the left partition, and $btoa$ should be a vector full of
 * -1's of the same size as the right partition. Returns the size of
 * the matching. $btoa[i]$ will be the match for vertex $i$ on the right side,
 * or $-1$ if it's not matched.
 * Time: O(VE)
 * Usage: vector<int> btoa(m, -1); dfs_matching(adj, btoa);
 * Status: works
 */
#pragma once

bool find(int b, vector<vector<int>>& adj, vector<int>& btoa,
	vector<int>& vis) {
	if (btoa[b] == -1) return 1;
	vis[b] = 1;
	int a = btoa[b];
	for (int next : adj[a])
		if (!vis[next] && find(next, adj, btoa, vis)) {
			btoa[next] = a; return 1;
		}
	return 0;
}
int dfs_matching(vector<vector<int>>& adj, vector<int>& btoa) {
	vector<int> vis;
	for (int i = 0; i < adj.size(); i++) {
		vis.assign(btoa.size(), 0);
		for (int b : adj[i])
			if (find(b, adj, btoa, vis)) { btoa[b] = i; break; }
	}
	return (int)btoa.size() -
		(int)count(begin(btoa), end(btoa), -1);
}
