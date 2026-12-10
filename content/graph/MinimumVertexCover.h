/**
 * Author: Johan Sannemo, Simon Lindholm
 * Date: 2016-12-15
 * License: CC0
 * Description: Finds a minimum vertex cover in a bipartite graph.
 *  The size is the same as the size of a maximum matching, and
 *  the complement is a maximum independent set.
 * Status: stress-tested
 */
#pragma once

#include "HopcroftKarp.h"

vector<int> cover(vector<vector<int>>& adj, int n, int m) {
	vector<int> match(m, -1);
	int res = hopcroft_karp(adj, match);
	vector<bool> lseen(n, true), rseen(m);
	for (int it : match) if (it != -1) lseen[it] = false;
	vector<int> st, cover;
	for (int i = 0; i < n; i++) if (lseen[i]) st.push_back(i);
	while (!st.empty()) {
		int i = st.back(); st.pop_back();
		lseen[i] = 1;
		for (int e : adj[i])
			if (!rseen[e] && match[e] != -1) {
				rseen[e] = true; st.push_back(match[e]);
			}
	}
	for (int i = 0; i < n; i++)
		if (!lseen[i]) cover.push_back(i);
	for (int i = 0; i < m; i++)
		if (rseen[i]) cover.push_back(n + i);
	assert((int)cover.size() == res);
	return cover;
}
