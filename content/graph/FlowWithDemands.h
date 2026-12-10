/**
 * Author: Muhittin Koybasi
 * Description: Max flow where each edge must carry between \texttt{low} and \texttt{cap}.
 * Returns -1 if it is impossible. Without $s$ and $t$ (a circulation), it is possible iff \texttt{dinic.calc(n, n + 1) == total}.
 * The flow on an edge is \texttt{low} + its flow in \texttt{dinic}.
 * Time: two max flows
 * Status: stress-tested
 */
#pragma once

#include "Dinic.h"

struct FlowWithDemands {
	int n;
	long long total = 0;
	Dinic dinic;
	FlowWithDemands(int n) : n(n), dinic(n + 2) {}
	void add_edge(int a, int b, long long low, long long cap) {
		dinic.add_edge(a, b, cap - low); dinic.add_edge(n, b, low);
		dinic.add_edge(a, n + 1, low); total += low;
	}
	long long calc(int s, int t) {
		dinic.add_edge(t, s, 1e18);
		if (dinic.calc(n, n + 1) != total) return -1;
		return dinic.calc(s, t);
	}
};
