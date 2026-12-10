/**
 * Author: Muhittin Koybasi
 * Description: 1-indexed x. \texttt{get} returns the sum of points with x' <= x, y' <= y.
 * Call \texttt{fake\_add} for every point that will be added, then \texttt{init}.
 * Time: $O(\log^2 N)$. (Use persistent segment trees for $O(\log N)$.)
 */
#pragma once

vector<int> ys[N], bit[N];

void fake_add(int x, int y) {
	for (; x < N; x += x & -x) ys[x].push_back(y);
}
void init() {
	for (int i = 1; i < N; i++) {
		sort(begin(ys[i]), end(ys[i]));
		bit[i].assign(ys[i].size() + 1, 0);
	}
}
int ind(int x, int y) { // number of points in ys[x] <= y
	return upper_bound(begin(ys[x]), end(ys[x]), y) -
		begin(ys[x]);
}
void add(int x, int y, int val) {
	for (; x < N; x += x & -x)
		for (int i = ind(x, y); i < bit[x].size(); i += i & -i)
			bit[x][i] += val;
}
int get(int x, int y) {
	int res = 0;
	for (; x > 0; x -= x & -x)
		for (int i = ind(x, y); i > 0; i -= i & -i)
			res += bit[x][i];
	return res;
}
