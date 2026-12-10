/**
 * Author: Johan Sannemo, Simon Lindholm
 * Description: Given a rooted tree and a subset S of nodes, compute the minimal
 * subtree that contains all the nodes by adding all (at most $|S|-1$)
 * pairwise LCA's and compressing edges.
 * Returns a list of (par, orig\_index) representing a tree rooted at 0.
 * The root points to itself.
 * Time: $O(|S| \log |S|)$
 */
#pragma once

#include "LCA.h"

int idx[N];

vector<pair<int, int>> compress_tree(vector<int> v) {
	auto cmp = [&](int a, int b) { return tin[a] < tin[b]; };
	sort(begin(v), end(v), cmp);
	int old_size = v.size();
	for (int i = 0; i + 1 < old_size; i++)
		v.push_back(get_lca(v[i], v[i + 1]));
	sort(begin(v), end(v), cmp);
	v.erase(unique(begin(v), end(v)), end(v));
	for (int i = 0; i < v.size(); i++) idx[v[i]] = i;
	vector<pair<int, int>> edges = {{0, v[0]}};
	for (int i = 0; i + 1 < v.size(); i++)
		edges.push_back({idx[get_lca(v[i], v[i + 1])], v[i + 1]});
	return edges;
}
