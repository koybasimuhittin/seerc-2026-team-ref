/**
 * Author: Muhittin Koybasi
 * Description: Finds two segments that intersect or touch, returns their indices, or $\{-1, -1\}$ if there are none.
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

#include "Point.h"
#include "OnSegment.h"

typedef Point<long long> P;
struct Seg {
	P a, b; // a < b
	int id;
	bool operator<(const Seg& o) const { // the lower one first
		if (a.x == o.a.x) return a.y < o.a.y;
		if (a.x < o.a.x) return a.cross(b, o.a) > 0;
		return o.a.cross(o.b, a) < 0;
	}
};
bool intersect(Seg s, Seg t) {
	P a = s.a, b = s.b, c = t.a, d = t.b;
	return on_segment(a, b, c) || on_segment(a, b, d) ||
		on_segment(c, d, a) || on_segment(c, d, b) ||
		(sgn(a.cross(b, c)) * sgn(a.cross(b, d)) < 0 &&
		sgn(c.cross(d, a)) * sgn(c.cross(d, b)) < 0);
}
pair<int, int> find_intersection(vector<pair<P, P>> v) {
	vector<array<long long, 3>> events;
	for (int i = 0; i < v.size(); i++) {
		if (v[i].second < v[i].first)
			swap(v[i].first, v[i].second);
		events.push_back({v[i].first.x, 0, i});
		events.push_back({v[i].second.x, 1, i});
	}
	sort(events.begin(), events.end());
	set<Seg> active;
	vector<set<Seg>::iterator> where(v.size());
	for (auto [x, type, i] : events) {
		Seg cur = {v[i].first, v[i].second, (int)i};
		auto hi = type ? next(where[i]) : active.lower_bound(cur);
		auto lo = type ? where[i] : hi;
		bool has_lo = lo != active.begin();
		bool has_hi = hi != active.end();
		if (has_lo) lo--;
		if (type) {
			if (has_lo && has_hi && intersect(*lo, *hi))
				return {lo->id, hi->id};
			active.erase(where[i]);
		} else {
			if (has_lo && intersect(*lo, cur)) return {lo->id, i};
			if (has_hi && intersect(*hi, cur)) return {hi->id, i};
			where[i] = active.insert(hi, cur);
		}
	}
	return {-1, -1};
}
