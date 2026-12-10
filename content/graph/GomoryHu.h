/**
 * Author: chilli, Takanori MAEHARA
 * Date: 2020-04-03
 * License: CC0
 * Source: https://github.com/spaghetti-source/algorithm/blob/master/graph/gomory_hu_tree.cc#L102
 * Description: Given a list of edges representing an undirected flow graph,
 * returns edges of the Gomory-Hu tree. The max flow between any pair of
 * vertices is given by minimum edge weight along the Gomory-Hu tree path.
 * Time: $O(V)$ Flow Computations
 * Status: Tested on CERC 2015 J, stress-tested
 *
 * Details: The implementation used here is not actually the original
 * Gomory-Hu, but Gusfield's simplified version: "Very simple methods for all
 * pairs network flow analysis". PushRelabel is used here, but any flow
 * implementation that supports `left\_of\_min\_cut` also works.
 */
#pragma once

#include "PushRelabel.h"

typedef array<long long, 3> Edge;
vector<Edge> gomory_hu(int N, vector<Edge> edges) {
	vector<Edge> tree;
	vector<int> par(N);
	for (int i = 1; i < N; i++) {
		PushRelabel D(N); // Dinic also works
		for (Edge e : edges) D.add_edge(e[0], e[1], e[2], e[2]);
		tree.push_back({i, par[i], D.calc(i, par[i])});
		for (int j = i + 1; j < N; j++)
			if (par[j] == par[i] && D.left_of_min_cut(j)) par[j] = i;
	}
	return tree;
}
