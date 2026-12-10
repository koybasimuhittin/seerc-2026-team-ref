/**
 * Author: Simon Lindholm
 * Date: 2015-02-24
 * License: CC0
 * Source: Wikipedia, tinyKACTL
 * Description: Push-relabel using the highest label selection rule and the gap heuristic. Quite fast in practice.
 *  To obtain the actual flow, look at positive values only.
 * Time: $O(V^2\sqrt E)$
 * Status: Tested on Kattis and SPOJ, and stress-tested
 */
#pragma once

struct PushRelabel {
	struct Edge {
		int to, back;
		long long flow, cap;
	};
	vector<vector<Edge>> adj;
	vector<long long> excess;
	vector<Edge*> cur;
	vector<vector<int>> bucket;
	vector<int> h; // heights
	PushRelabel(int n) :
		adj(n), excess(n), cur(n), bucket(2 * n), h(n) {}
	void add_edge(
		int s, int t, long long cap, long long rcap = 0) {
		if (s == t) return;
		adj[s].push_back({t, (int)adj[t].size(), 0, cap});
		adj[t].push_back({s, (int)adj[s].size() - 1, 0, rcap});
	}
	void add_flow(Edge& e, long long f) {
		Edge& back = adj[e.to][e.back];
		if (!excess[e.to] && f) bucket[h[e.to]].push_back(e.to);
		e.flow += f; e.cap -= f; excess[e.to] += f;
		back.flow -= f; back.cap += f; excess[back.to] -= f;
	}
	long long calc(int s, int t) {
		int v = adj.size();
		vector<int> count(2 * v);
		h[s] = v; excess[t] = 1; count[0] = v - 1;
		for (int i = 0; i < v; i++) cur[i] = adj[i].data();
		for (Edge& e : adj[s]) add_flow(e, e.cap);
		for (int hi = 0;;) {
			while (bucket[hi].empty())
				if (!hi--) return -excess[s];
			int u = bucket[hi].back();
			bucket[hi].pop_back();
			while (excess[u] > 0) // discharge u
				if (cur[u] == adj[u].data() + (int)adj[u].size()) {
					h[u] = 1e9;
					for (Edge& e : adj[u])
						if (e.cap && h[u] > h[e.to] + 1) {
							h[u] = h[e.to] + 1; cur[u] = &e;
						}
					if (++count[h[u]], !--count[hi] && hi < v)
						for (int i = 0; i < v; i++)
							if (hi < h[i] && h[i] < v) {
								--count[h[i]]; h[i] = v + 1;
							}
					hi = h[u];
				} else if (cur[u]->cap && h[u] == h[cur[u]->to] + 1)
					add_flow(*cur[u], min(excess[u], cur[u]->cap));
				else ++cur[u];
		}
	}
	bool left_of_min_cut(int a) { return h[a] >= adj.size(); }
};
