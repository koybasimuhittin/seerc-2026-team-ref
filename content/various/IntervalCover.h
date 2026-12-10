/**
 * Author: Johan Sannemo
 * License: CC0
 * Description: Compute indices of smallest set of intervals covering another interval.
 * Intervals should be [inclusive, exclusive). To support [inclusive, inclusive],
 * change (A) to add \texttt{|| res.empty()}. Returns empty set on failure (or if target is empty).
 * Time: O(N \log N)
 * Status: Tested on kattis:intervalcover
 */
#pragma once

template<class T>
vector<int> cover(pair<T, T> target, vector<pair<T, T>> segs) {
	vector<int> order(segs.size()), res;
	iota(begin(order), end(order), 0);
	sort(begin(order), end(order),
		[&](int a, int b) { return segs[a] < segs[b]; });
	T cur = target.first;
	int i = 0;
	while (cur < target.second) { // (A)
		pair<T, int> best = make_pair(cur, -1);
		while (i < segs.size() && segs[order[i]].first <= cur) {
			best = max(best, {segs[order[i]].second, order[i]});
			i++;
		}
		if (best.second == -1) return {};
		cur = best.first; res.push_back(best.second);
	}
	return res;
}
