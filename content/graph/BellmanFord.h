/**
 * Author: Simon Lindholm
 * Date: 2015-02-23
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Bellman-Ford_algorithm
 * Description: Calculates shortest paths from $s$ in a graph that might have negative edge weights.
 * Unreachable nodes get dist = inf; nodes reachable through negative-weight cycles get dist = -inf.
 * Assumes $V^2 \max |w_i| < \tilde{} 2^{63}$.
 * Time: O(VE)
 * Status: Tested on kattis:shortestpath3
 */
#pragma once

const long long inf = LLONG_MAX;
struct Edge {
	int a, b, w, s() { return a < b ? a : -a; }
};
struct Node {
	long long dist = inf;
	int prev = -1;
};

void bellman_ford(
	vector<Node>& nodes, vector<Edge>& edges, int s) {
	nodes[s].dist = 0;
	sort(begin(edges), end(edges),
		[](Edge a, Edge b) { return a.s() < b.s(); });
	// nodes.size() / 3 + 100 with shuffled vertices
	int rounds = nodes.size() / 2 + 2;
	for (int i = 0; i < rounds; i++)
		for (Edge e : edges) {
			Node cur = nodes[e.a], &dest = nodes[e.b];
			if (abs(cur.dist) == inf) continue;
			long long d = cur.dist + e.w;
			if (d < dest.dist) {
				dest.prev = e.a;
				dest.dist = (i < rounds - 1 ? d : -inf);
			}
		}
	for (int i = 0; i < rounds; i++)
		for (Edge e : edges)
			if (nodes[e.a].dist == -inf) nodes[e.b].dist = -inf;
}
