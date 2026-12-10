/**
 * Author: Benjamin Qi, chilli
 * Date: 2020-04-04
 * License: CC0
 * Source: https://github.com/bqi343/USACO/blob/master/Implementations/content/graphs%20(12)/Matching/Hungarian.h
 * Description: Hungarian algorithm. Given a weighted bipartite graph, matches every node on
 * the left with a node on the right such that no
 * nodes are in two matchings and the sum of the edge weights is minimal. Takes
 * cost[N][M], where cost[i][j] = cost for L[i] to be matched with R[j] and
 * returns (min cost, match), where L[i] is matched with
 * R[match[i]]. Negate costs for max cost. Requires $N \le M$.
 * Time: O(N^2M)
 * Status: Tested on kattis:cordonbleu, stress-tested
 */
#pragma once

pair<long long, vector<int>> hungarian(
	const vector<vector<long long>>& cost) {
	if (cost.empty()) return {0, {}};
	int n = (int)cost.size() + 1, m = (int)cost[0].size() + 1;
	vector<long long> u(n), v(m);
	vector<int> row_of(m), ans(n - 1);
	for (int i = 1; i < n; i++) {
		row_of[0] = i;
		int col = 0; // add "dummy" worker 0
		vector<long long> dist(m, LLONG_MAX);
		vector<int> prev(m, -1);
		vector<bool> done(m + 1);
		do { // dijkstra
			done[col] = true;
			int row = row_of[col], next;
			long long delta = LLONG_MAX;
			for (int j = 1; j < m; j++)
				if (!done[j]) {
					auto cur = cost[row - 1][j - 1] - u[row] - v[j];
					if (cur < dist[j]) { dist[j] = cur; prev[j] = col; }
					if (dist[j] < delta) { delta = dist[j]; next = j; }
				}
			for (int j = 0; j < m; j++) {
				if (done[j]) { u[row_of[j]] += delta; v[j] -= delta; }
				else dist[j] -= delta;
			}
			col = next;
		} while (row_of[col]);
		while (col) { // update alternating path
			int next = prev[col];
			row_of[col] = row_of[next]; col = next;
		}
	}
	for (int j = 1; j < m; j++)
		if (row_of[j]) ans[row_of[j] - 1] = j - 1;
	return {-v[0], ans}; // min cost
}
