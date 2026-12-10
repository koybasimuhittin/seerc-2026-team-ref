/**
 * Author: Muhittin Koybasi
 * Description: Smallest weight of a spanning tree that is strictly larger than the MST, \texttt{INF} if there is none.
 * The graph must be connected, nodes are $0..n-1$. \texttt{top} has the two largest different edges of a jump.
 * Time: O(E \log E)
 * Status: stress-tested
 */
#pragma once

const long long INF = 1e18;
struct Edge {
	int a, b;
	long long w;
};
typedef pair<long long, long long> P;
vector<pair<int, long long>> adj[N];
int lca[N][20], depth[N], dsu[N];
P top[N][20];

P combine(P a, P b) {
	if (a.first < b.first) swap(a, b);
	if (a.first > b.first)
		return {a.first, max(a.second, b.first)};
	return {a.first, max(a.second, b.second)};
}
void dfs(int node, int parent, long long w) {
	lca[node][0] = parent; top[node][0] = {w, -INF};
	for (int i = 1; i < 20; i++) {
		int mid = lca[node][i - 1];
		lca[node][i] = lca[mid][i - 1];
		top[node][i] = combine(top[node][i - 1], top[mid][i - 1]);
	}
	for (auto [child, weight] : adj[node]) {
		if (child == parent) continue;
		depth[child] = depth[node] + 1;
		dfs(child, node, weight);
	}
}
P get_max(int a, int b) { // largest two edges on the path
	P res = {-INF, -INF};
	if (depth[a] > depth[b]) swap(a, b);
	for (int i = 19; i >= 0; i--)
		if (depth[b] - (1 << i) >= depth[a]) {
			res = combine(res, top[b][i]); b = lca[b][i];
		}
	if (a == b) return res;
	for (int i = 19; i >= 0; i--)
		if (lca[a][i] != lca[b][i]) {
			res = combine(res, combine(top[a][i], top[b][i]));
			a = lca[a][i]; b = lca[b][i];
		}
	return combine(res, combine(top[a][0], top[b][0]));
}
int get_parent(int a) {
	return dsu[a] == a ? a : dsu[a] = get_parent(dsu[a]);
}
long long second_best(int n, vector<Edge> edges) {
	sort(edges.begin(), edges.end(),
		[](const Edge& x, const Edge& y) { return x.w < y.w; });
	for (int i = 0; i < n; i++) dsu[i] = i;
	vector<Edge> rest;
	long long mst = 0, res = INF;
	for (auto& e : edges) {
		int a = get_parent(e.a), b = get_parent(e.b);
		if (a == b) { rest.push_back(e); continue; }
		dsu[a] = b; mst += e.w;
		adj[e.a].push_back({e.b, e.w});
		adj[e.b].push_back({e.a, e.w});
	}
	dfs(0, 0, -INF);
	for (auto& e : rest) {
		auto [x, y] = get_max(e.a, e.b);
		if (x == e.w) x = y;
		if (x != -INF) res = min(res, mst - x + e.w);
	}
	return res;
}
