/**
 * Author: Simon Lindholm
 * Date: 2018-07-18
 * License: CC0
 * Source: https://en.wikipedia.org/wiki/Bron%E2%80%93Kerbosch_algorithm
 * Description: Runs a callback for all maximal cliques in a graph (given as a
 * symmetric bitset matrix; self-edges not allowed). Callback is given a bitset
 * representing the maximal clique.
 * Time: O(3^{n/3}), much faster for sparse graphs
 * Status: stress-tested
 */
#pragma once

typedef bitset<128> B;
template<class F>
void cliques(vector<B>& adj, F f, B cand = ~B(),
	B excl = {}, B clique = {}) {
	if (!cand.any()) {
		if (!excl.any()) f(clique);
		return;
	}
	auto pivot = (cand | excl)._Find_first();
	auto todo = cand & ~adj[pivot];
	for (int i = 0; i < adj.size(); i++)
		if (todo[i]) {
			clique[i] = 1;
			cliques(adj, f, cand & adj[i], excl & adj[i], clique);
			clique[i] = cand[i] = 0; excl[i] = 1;
		}
}
