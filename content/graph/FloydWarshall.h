/**
 * Author: Simon Lindholm
 * Date: 2016-12-15
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Floyd–Warshall_algorithm
 * Description: Calculates all-pairs shortest path in a directed graph that might have negative edge weights.
 * Input is an distance matrix $m$, where $m[i][j] = \texttt{inf}$ if $i$ and $j$ are not adjacent.
 * As output, $m[i][j]$ is set to the shortest distance between $i$ and $j$, \texttt{inf} if no path,
 * or \texttt{-inf} if the path goes through a negative-weight cycle.
 * Time: O(N^3)
 * Status: slightly tested
 */
#pragma once

const long long INF = 1LL << 62;
void floyd_warshall(vector<vector<long long>>& d) {
	int n = d.size();
	for (int i = 0; i < n; i++) d[i][i] = min(d[i][i], 0LL);
	for (int k = 0; k < n; k++)
		for (int i = 0; i < n; i++)
			for (int j = 0; j < n; j++)
				if (d[i][k] != INF && d[k][j] != INF) {
					auto new_dist = max(d[i][k] + d[k][j], -INF);
					d[i][j] = min(d[i][j], new_dist);
				}
	for (int k = 0; k < n; k++)
		if (d[k][k] < 0)
			for (int i = 0; i < n; i++)
				for (int j = 0; j < n; j++)
					if (d[i][k] != INF && d[k][j] != INF) d[i][j] = -INF;
}
