/**
 * Author: Muhittin Koybasi
 * Description: Min-cost max-flow. Costs can be negative, but negative cost cycles are not supported.
 * The flow on an edge is the \texttt{cap} of its reverse edge.
 * Usage: MCMF g(n); g.add_edge(a, b, cap, cost);
 *  auto [flow, cost] = g.calc(s, t);
 * Time: $O(F E \log(V))$ where F is max flow, plus $O(VE)$ for the Bellman-Ford.
 * Status: stress-tested against KACTL's MinCostMaxFlow
 */
#pragma once

const long long INF = 1e18;

struct MCMF {
	struct Edge {
		int to, rev;
		long long cap, cost;
	};
	vector<vector<Edge>> adj;
	MCMF(int n) : adj(n) {}
	void add_edge(int a, int b, long long cap, long long cost) {
		if (a == b) return;
		adj[a].push_back({b, (int)adj[b].size(), cap, cost});
		adj[b].push_back({a, (int)adj[a].size() - 1, 0, -cost});
	}
	pair<long long, long long> calc(int s, int t) {
		int n = adj.size();
		long long flow = 0, cost = 0;
		vector<long long> pot(n, INF);
		pot[s] = 0;
		bool changed = true; // Bellman-Ford for negative costs
		for (int i = 0; i < n && changed; i++) {
			changed = false;
			for (int u = 0; u < n; u++)
				if (pot[u] < INF)
					for (auto& e : adj[u])
						if (e.cap && pot[u] + e.cost < pot[e.to]) {
							pot[e.to] = pot[u] + e.cost; changed = true;
						}
		}
		while (true) {
			vector<long long> dist(n, INF);
			vector<Edge*> par(n);
			priority_queue<pair<long long, int>> q;
			dist[s] = 0; q.push({0, s});
			while (!q.empty()) {
				auto [d, u] = q.top(); q.pop();
				if (-d != dist[u]) continue;
				for (auto& e : adj[u]) {
					auto val = dist[u] + e.cost + pot[u] - pot[e.to];
					if (!e.cap || val >= dist[e.to]) continue;
					dist[e.to] = val; par[e.to] = &e;
					q.push({-val, e.to});
				}
			}
			if (dist[t] == INF) return {flow, cost};
			for (int i = 0; i < n; i++)
				pot[i] = min(pot[i] + dist[i], INF);
			long long f = LLONG_MAX;
			for (int v = t; v != s; v = adj[v][par[v]->rev].to)
				f = min(f, par[v]->cap);
			for (int v = t; v != s; v = adj[v][par[v]->rev].to) {
				par[v]->cap -= f; adj[v][par[v]->rev].cap += f;
			}
			flow += f; cost += f * pot[t];
		}
	}
};
