/**
 * Author: chilli
 * Date: 2019-04-26
 * License: CC0
 * Source: https://cp-algorithms.com/graph/dinic.html
 * Description: Flow algorithm with complexity $O(VE\log U)$ where $U = \max |\text{cap}|$.
 * $O(\min(E^{1/2}, V^{2/3})E)$ if $U = 1$; $O(\sqrt{V}E)$ for bipartite matching.
 * Status: Tested on SPOJ FASTFLOW and SPOJ MATCHING, stress-tested
 */
#pragma once

struct Dinic {
	struct Edge {
		int to, rev;
		long long cap, orig_cap;
		long long flow() {
			return max(orig_cap - cap, 0LL);
		} // if you need flows
	};
	vector<int> level, ptr, q;
	vector<vector<Edge>> adj;
	Dinic(int n) : level(n), ptr(n), q(n), adj(n) {}
	void add_edge(
		int a, int b, long long cap, long long rcap = 0) {
		adj[a].push_back({b, (int)adj[b].size(), cap, cap});
		adj[b].push_back({a, (int)adj[a].size() - 1, rcap, rcap});
	}
	long long dfs(int v, int t, long long limit) {
		if (v == t || !limit) return limit;
		for (int& i = ptr[v]; i < adj[v].size(); i++) {
			Edge& e = adj[v][i];
			if (level[e.to] == level[v] + 1)
				if (long long p = dfs(e.to, t, min(limit, e.cap))) {
					e.cap -= p; adj[e.to][e.rev].cap += p; return p;
				}
		}
		return 0;
	}
	long long calc(int s, int t) {
		long long flow = 0;
		q[0] = s;
		for (int L = 0; L < 31; L++)
			do { // 'int L=30' maybe faster for random data
				level = ptr = vector<int>(q.size());
				int head = 0, tail = level[s] = 1;
				while (head < tail && !level[t]) {
					int v = q[head++];
					for (Edge e : adj[v])
						if (!level[e.to] && e.cap >> (30 - L)) {
							q[tail++] = e.to; level[e.to] = level[v] + 1;
						}
				}
				while (long long p = dfs(s, t, LLONG_MAX)) flow += p;
			} while (level[t]);
		return flow;
	}
	bool left_of_min_cut(int a) { return level[a] != 0; }
};
