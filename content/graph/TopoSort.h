/**
 * Author: Muhittin Koybasi
 * Description: Topological sorting. If there are cycles, the returned
 * list will have size smaller than $n$ -- nodes reachable from cycles will not be returned.
 * Time: $O(|V|+|E|)$
 */
#pragma once

vector<int> adj[N];
int indeg[N];

vector<int> topo_sort(int n) {
	vector<int> order;
	queue<int> q;
	for (int i = 0; i < n; i++)
		for (auto child : adj[i]) indeg[child]++;
	for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
	while (!q.empty()) {
		int node = q.front(); q.pop();
		order.push_back(node);
		for (auto child : adj[node])
			if (--indeg[child] == 0) q.push(child);
	}
	return order;
}
