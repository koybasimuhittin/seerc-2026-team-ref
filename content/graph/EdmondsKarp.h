/**
 * Author: Chen Xing
 * Date: 2009-10-13
 * License: CC0
 * Source: N/A
 * Description: Flow algorithm with guaranteed complexity $O(VE^2)$. To get edge flow values, compare
 * capacities before and after, and take the positive values only.
 * Status: stress-tested
 */
#pragma once

template<class T> T edmonds_karp(
	vector<unordered_map<int, T>>& adj, int source, int sink) {
	assert(source != sink);
	T flow = 0;
	vector<int> par(adj.size()), q = par;
	for (;;) {
		fill(begin(par), end(par), -1);
		par[source] = 0;
		int ptr = 1;
		q[0] = source;
		for (int i = 0; i < ptr; i++) {
			int u = q[i];
			for (auto e : adj[u]) {
				if (par[e.first] == -1 && e.second > 0) {
					par[e.first] = u; q[ptr++] = e.first;
					if (e.first == sink) goto out;
				}
			}
		}
		return flow;
out:
		T inc = numeric_limits<T>::max();
		for (int v = sink; v != source; v = par[v])
			inc = min(inc, adj[par[v]][v]);
		flow += inc;
		for (int v = sink; v != source; v = par[v]) {
			int p = par[v];
			if ((adj[p][v] -= inc) <= 0) adj[p].erase(v);
			adj[v][p] += inc;
		}
	}
}
