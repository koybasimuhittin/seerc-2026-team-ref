/**
 * Author: Simon Lindholm
 * Date: 2017-04-17
 * License: CC0
 * Source: folklore
 * Description: Finds all biconnected components in an undirected graph, and
 *  runs a callback for the edges in each. In a biconnected component there
 *  are at least two internally disjoint paths between any two nodes (a cycle
 *  exists through them). Note that a node can be in several components. An
 *  edge which is not in a component is a bridge, i.e., not part of any cycle.
 * Usage:
 *  int eid = 0; adj.resize(N);
 *  for each edge (a,b) {
 *    adj[a].emplace_back(b, eid);
 *    adj[b].emplace_back(a, eid++); }
 *  bicomps([\&](const vector<int>\& edgelist) {...});
 * Time: O(E + V)
 * Status: tested during MIPT ICPC Workshop 2017
 */
#pragma once

vector<int> num, st;
vector<vector<pair<int, int>>> adj;
int Time;
template<class F>
int dfs(int node, int par, F& f) {
	int me = num[node] = ++Time, top = me;
	for (auto [to, e] : adj[node])
		if (e != par) {
			if (num[to]) {
				top = min(top, num[to]);
				if (num[to] < me) st.push_back(e);
			} else {
				int si = st.size();
				int up = dfs(to, e, f);
				top = min(top, up);
				if (up == me) {
					st.push_back(e);
					f(vector<int>(st.begin() + si, st.end()));
					st.resize(si);
				} else if (up < me) st.push_back(e);
				else { /* e is a bridge */ }
			}
		}
	return top;
}

template<class F>
void bicomps(F f) {
	num.assign(adj.size(), 0);
	for (int i = 0; i < adj.size(); i++)
		if (!num[i]) dfs(i, -1, f);
}
