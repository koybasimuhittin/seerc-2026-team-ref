/**
 * Author: Muhittin Koybasi
 * Description: Each edge of the MST becomes a new node, the parent of the two components it joins.
 * Nodes 0..n-1 are the leaves. \texttt{weight[lca(a, b)]} is the smallest possible maximum edge on a path from $a$ to $b$.
 * The nodes reachable from $a$ with edges $\le w$ are the leaves below the highest ancestor with \texttt{weight} $\le w$.
 *
 * \textbf{Second best MST} (strictly heavier): for each edge $(a, b, w)$ outside the MST let $x$ be the largest weight on the
 * tree path $a$--$b$ with $x < w$. The answer is $\min(\textrm{MST} - x + w)$. Usually $x$ is \texttt{weight[lca(a, b)]}, but if that is $w$, it is the
 * second largest: in BinaryLifting also keep the two largest different weights of every jump.
 * Usage: build_tree(n, edges); // edges are {w, a, b}; N must be twice as big
 * Time: O(E \log E)
 * Status: stress-tested
 */
#pragma once

vector<int> adj[N];
int parent[N], weight[N], dsu[N], node_count;

int get_parent(int a) {
	return dsu[a] == a ? a : dsu[a] = get_parent(dsu[a]);
}
void build_tree(int n, vector<array<int, 3>> edges) {
	for (int i = 0; i < 2 * n; i++) dsu[i] = parent[i] = i;
	node_count = n;
	sort(edges.begin(), edges.end());
	for (auto [w, a, b] : edges) {
		a = get_parent(a); b = get_parent(b);
		if (a == b) continue;
		int v = node_count++;
		dsu[a] = dsu[b] = parent[a] = parent[b] = v;
		weight[v] = w; adj[v] = {a, b};
	}
}
