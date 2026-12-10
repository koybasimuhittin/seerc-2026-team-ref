/**
 * Author: Muhittin Koybasi
 * Description: Offline: each query gets the sum of \texttt{val} over the earlier updates with $x \le$ its $x$ and $y \le$ its $y$.
 * Put the events into \texttt{events} in order of time: updates have \texttt{id = -1}, queries have \texttt{id >= 0}.
 * For 3D points, sort by the first coordinate and use that as the time. $y$ is in $[1, N)$.
 * Usage: cdq(0, events.size());
 * Time: O(Q \log^2 Q)
 * Status: stress-tested
 */
#pragma once

#include "FenwickTree.h"

struct Event {
	int x, y;
	long long val;
	int id;
};
vector<Event> events;
long long ans[N];

void cdq(int l, int r) {
	if (r - l <= 1) return;
	int mid = (l + r) / 2, i = l;
	cdq(l, mid);
	cdq(mid, r); // now both halves are sorted by x
	for (int j = mid; j < r; j++) {
		Event& e = events[j];
		for (; i < mid && events[i].x <= e.x; i++)
			if (events[i].id < 0) add(events[i].y, events[i].val);
		if (e.id >= 0) ans[e.id] += get(e.y);
	}
	for (i--; i >= l; i--)
		if (events[i].id < 0) add(events[i].y, -events[i].val);
	inplace_merge(events.begin() + l, events.begin() + mid,
		events.begin() + r, [](const Event& a, const Event& b) {
			return a.x < b.x;
		});
}
