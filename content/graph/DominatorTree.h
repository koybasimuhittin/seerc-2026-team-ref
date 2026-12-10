/**
 * Author: Muhittin Koybasi
 * Description: \texttt{dom[v]} is the last node before $v$ that is on every path from the root to $v$ (its parent in the dominator tree).
 * For the root and the nodes that cannot be reached, it is -1.
 * Time: O((V + E) \log V)
 * Status: stress-tested
 */
#pragma once

vector<int> adj[N], rev_adj[N], bucket[N];
int tin[N], order[N], par[N], sdom[N], idom[N];
int up[N], best[N], dom[N], timer;

void dfs(int u) {
	tin[u] = ++timer; order[timer] = u;
	up[timer] = best[timer] = sdom[timer] = timer;
	for (int v : adj[u]) {
		if (!tin[v]) { dfs(v); par[tin[v]] = tin[u]; }
		rev_adj[tin[v]].push_back(tin[u]);
	}
}
void compress(int u) {
	if (up[up[u]] == up[u]) return;
	compress(up[u]);
	if (sdom[best[up[u]]] < sdom[best[u]]) best[u] = best[up[u]];
	up[u] = up[up[u]];
}
int find_best(int u) {
	compress(u);
	return best[u];
}
void build(int n, int root) {
	fill(dom, dom + n, -1);
	dfs(root); // from here on the nodes are their tin
	for (int i = timer; i >= 1; i--) {
		for (int j : rev_adj[i])
			sdom[i] = min(sdom[i], sdom[find_best(j)]);
		if (i > 1) bucket[sdom[i]].push_back(i);
		for (int j : bucket[i]) {
			int v = find_best(j);
			idom[j] = sdom[v] == i ? i : v;
		}
		if (i > 1) up[i] = par[i];
	}
	for (int i = 2; i <= timer; i++) {
		if (idom[i] != sdom[i]) idom[i] = idom[idom[i]];
		dom[order[i]] = order[idom[i]];
	}
}
