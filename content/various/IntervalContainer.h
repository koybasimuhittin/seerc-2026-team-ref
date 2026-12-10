/**
 * Author: Simon Lindholm
 * License: CC0
 * Description: Add and remove intervals from a set of disjoint intervals.
 * Will merge the added interval with any overlapping intervals in the set when adding.
 * Intervals are [inclusive, exclusive).
 * Time: O(\log N)
 * Status: stress-tested
 */
#pragma once

set<pair<int, int>>::iterator add_interval(
	set<pair<int, int>>& segs, int L, int R) {
	if (L == R) return segs.end();
	auto it = segs.lower_bound({L, R}), before = it;
	while (it != segs.end() && it->first <= R) {
		R = max(R, it->second); before = it = segs.erase(it);
	}
	if (it != segs.begin() && (--it)->second >= L) {
		L = min(L, it->first); R = max(R, it->second);
		segs.erase(it);
	}
	return segs.insert(before, {L, R});
}

void remove_interval(set<pair<int, int>>& segs, int L, int R) {
	if (L == R) return;
	auto it = add_interval(segs, L, R);
	auto old_r = it->second;
	if (it->first == L) segs.erase(it);
	else (int&)it->second = L;
	if (R != old_r) segs.emplace(R, old_r);
}
