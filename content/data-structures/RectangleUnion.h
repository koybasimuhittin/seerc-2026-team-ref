/**
 * Author: Muhittin Koybasi
 * Description: Area covered by at least one of the rectangles $\{x_1, y_1, x_2, y_2\}$ with $x_1 \le x_2$, $y_1 \le y_2$.
 * Needs $N \ge 2 \cdot$ the number of rectangles.
 * Time: O(K \log K) for $K$ rectangles
 * Status: stress-tested
 */
#pragma once

int cnt[4 * N];
long long covered[4 * N]; // covered length of the node
vector<long long> ys;

void update(int v, int tl, int tr, int l, int r, int x) {
	if (l > tr || r < tl) return;
	int tm = (tl + tr) / 2;
	if (l <= tl && tr <= r) cnt[v] += x;
	else {
		update(v * 2, tl, tm, l, r, x);
		update(v * 2 + 1, tm + 1, tr, l, r, x);
	}
	if (cnt[v]) covered[v] = ys[tr + 1] - ys[tl];
	else if (tl == tr) covered[v] = 0;
	else covered[v] = covered[v * 2] + covered[v * 2 + 1];
}
long long union_area(vector<array<long long, 4>> rects) {
	vector<array<long long, 4>> events;
	ys.clear();
	for (auto [x1, y1, x2, y2] : rects) {
		events.push_back({x1, 1, y1, y2});
		events.push_back({x2, -1, y1, y2});
		ys.push_back(y1); ys.push_back(y2);
	}
	sort(events.begin(), events.end());
	sort(ys.begin(), ys.end());
	ys.erase(unique(ys.begin(), ys.end()), ys.end());
	long long res = 0, last = 0;
	for (auto [x, type, y1, y2] : events) {
		res += covered[1] * (x - last); last = x;
		int l = lower_bound(ys.begin(), ys.end(), y1) - ys.begin();
		int r = lower_bound(ys.begin(), ys.end(), y2) - ys.begin();
		update(1, 0, (int)ys.size() - 2, l, r - 1, type);
	}
	return res;
}
