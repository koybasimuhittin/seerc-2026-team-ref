/**
 * Author: Simon Lindholm
 * Date: 2021-01-09
 * License: CC0
 * Source: https://en.wikipedia.org/wiki/Stoer%E2%80%93Wagner_algorithm
 * Description: Find a global minimum cut in an undirected graph, as represented by an adjacency matrix.
 * Time: O(V^3)
 * Status: Stress-tested together with GomoryHu
 */
#pragma once

pair<long long, vector<int>> global_min_cut(
	vector<vector<long long>> mat) {
	pair<long long, vector<int>> best = {LLONG_MAX, {}};
	int n = mat.size();
	vector<vector<int>> grp(n);
	for (int i = 0; i < n; i++) grp[i] = {i};
	for (int phase = 1; phase < n; phase++) {
		vector<long long> w = mat[0];
		size_t s = 0, t = 0;
		for (int it = 0; it < n - phase; it++) {
			// O(V^2) -> O(E log V) with priority queue
			w[t] = LLONG_MIN; s = t;
			t = max_element(begin(w), end(w)) - w.begin();
			for (int i = 0; i < n; i++) w[i] += mat[t][i];
		}
		best = min(best, {w[t] - mat[t][t], grp[t]});
		grp[s].insert(grp[s].end(), begin(grp[t]), end(grp[t]));
		for (int i = 0; i < n; i++) mat[s][i] += mat[t][i];
		for (int i = 0; i < n; i++) mat[i][s] = mat[s][i];
		mat[0][t] = LLONG_MIN;
	}
	return best;
}
