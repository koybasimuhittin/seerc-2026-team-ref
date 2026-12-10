/**
 * Author: chilli, Takanori MAEHARA, Benq, Simon Lindholm
 * Date: 2019-05-10
 * License: CC0
 * Source: https://github.com/spaghetti-source/algorithm/blob/master/graph/arborescence.cc
 * and https://github.com/bqi343/USACO/blob/42d177dfb9d6ce350389583cfa71484eb8ae614c/Implementations/content/graphs%20(12)/Advanced/DirectedMST.h for the reconstruction
 * Description: Finds a minimum spanning
 * tree/arborescence of a directed graph, given a root node. If no MST exists, returns -1.
 * Time: O(E \log V)
 * Status: Stress-tested, also tested on NWERC 2018 fastestspeedrun
 */
#pragma once

#include "../data-structures/UnionFindRollback.h"

struct Edge {
	int a, b;
	long long w;
};
struct Node {
	Edge key;
	Node *l, *r;
	long long delta;
	void prop() {
		key.w += delta;
		if (l) l->delta += delta;
		if (r) r->delta += delta;
		delta = 0;
	}
	Edge top() { prop(); return key; }
};
Node* merge(Node* a, Node* b) {
	if (!a || !b) return a ?: b;
	a->prop(); b->prop();
	if (a->key.w > b->key.w) swap(a, b);
	swap(a->l, (a->r = merge(b, a->r)));
	return a;
}
void pop(Node*& a) { a->prop(); a = merge(a->l, a->r); }

pair<long long, vector<int>> dmst(
	int n, int root, vector<Edge>& g) {
	for (int i = 0; i < n; i++) { parent[i] = i; sz[i] = 1; }
	vector<Node*> heap(n);
	for (Edge e : g) heap[e.b] = merge(heap[e.b], new Node{e});
	long long res = 0;
	vector<int> seen(n, -1), path(n), par(n);
	seen[root] = root;
	vector<Edge> Q(n), in(n, {-1, -1}), comp;
	deque<tuple<int, int, vector<Edge>>> cycs;
	for (int s = 0; s < n; s++) {
		int u = s, qi = 0, w;
		while (seen[u] < 0) {
			if (!heap[u]) return {-1, {}};
			Edge e = heap[u]->top();
			heap[u]->delta -= e.w; pop(heap[u]);
			Q[qi] = e; path[qi++] = u; seen[u] = s;
			res += e.w; u = get_parent(e.a);
			if (seen[u] == s) {
				Node* cyc = 0;
				int end = qi, time = history.size();
				do cyc = merge(cyc, heap[w = path[--qi]]);
				while (merge(u, w));
				u = get_parent(u); heap[u] = cyc; seen[u] = -1;
				cycs.push_front({u, time, {&Q[qi], &Q[end]}});
			}
		}
		for (int i = 0; i < qi; i++) in[get_parent(Q[i].b)] = Q[i];
	}
	for (auto& [u, t, comp] : cycs) { // restore sol (optional)
		rollback(t);
		Edge in_edge = in[u];
		for (auto& e : comp) in[get_parent(e.b)] = e;
		in[get_parent(in_edge.b)] = in_edge;
	}
	for (int i = 0; i < n; i++) par[i] = in[i].a;
	return {res, par};
}
