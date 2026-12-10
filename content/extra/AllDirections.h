/**
 * Author: Berk Sel
 * Description: Rotating sweep line over all directions. Points are kept sorted by their distance to a line turning
 * through 180 degrees. $f(i, j, pos, id)$ is called once for each pair $i, j$ with $p_i < p_j$, when the line becomes
 * parallel to $p_i p_j$, before $i$ and $j$ swap. Then $pos_j = pos_i + 1$, $id$ is the order ($pos$ its inverse),
 * points before $pos_i$ are on the right of $p_i \to p_j$ and points after $pos_j$ on its left (points on the line
 * itself may be on either side). Use Point<long long> and distinct points. Collinear points are handled.
 * Time: O(n^2 \log n)
 * Status: stress-tested
 */
#pragma once

#include "../geometry/Point.h"

template<class P, class F>
void all_directions(vector<P> p, F f) {
	int n = p.size();
	vector<int> id(n), pos(n), rk(n);
	iota(id.begin(), id.end(), 0);
	sort(id.begin(), id.end(),
		[&](int a, int b) { return p[a] < p[b]; });
	for (int i = 0; i < n; i++) pos[id[i]] = rk[id[i]] = i;
	vector<pair<int, int>> pairs;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			if (rk[i] < rk[j]) pairs.push_back({i, j});
	sort(pairs.begin(), pairs.end(), [&](auto a, auto b) {
		auto c = (p[a.second] - p[a.first]).cross(
			p[b.second] - p[b.first]);
		if (c) return c > 0;
		return make_pair(rk[a.first], rk[a.second]) <
			make_pair(rk[b.first], rk[b.second]);
	});
	for (auto [i, j] : pairs) {
		f(i, j, pos, id);
		swap(id[pos[i]], id[pos[j]]); swap(pos[i], pos[j]);
	}
}
