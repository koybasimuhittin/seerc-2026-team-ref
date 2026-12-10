/**
 * Author: Muhittin Koybasi
 * Description: Point set, rectangle sum (or min/max) on a grid, 0-indexed, both corners included.
 * Change \texttt{combine} and \texttt{NEUTRAL} together. $N$ is the longest side, memory is $4N^2$.
 * Usage: seg[x + N][y + N] = grid[x][y]; for all cells, then build();
 * Time: O(\log^2 N) per operation, O(N^2) for build
 * Status: stress-tested
 */
#pragma once

const long long NEUTRAL = 0; // min: LLONG_MAX, max: LLONG_MIN
long long seg[2 * N][2 * N];

long long combine(long long a, long long b) {
	return a + b; // or min(a, b), max(a, b)
}

void pull(int i, int j) {
	if (j < N) seg[i][j] = combine(seg[i][2 * j], seg[i][2 * j + 1]);
	else if (i < N)
		seg[i][j] = combine(seg[2 * i][j], seg[2 * i + 1][j]);
}

void build() {
	for (int i = 2 * N - 1; i > 0; i--)
		for (int j = 2 * N - 1; j > 0; j--) pull(i, j);
}

void update(int x, int y, long long val) {
	seg[x + N][y + N] = val;
	for (int i = x + N; i > 0; i /= 2)
		for (int j = y + N; j > 0; j /= 2) pull(i, j);
}

long long get_row(int i, int l, int r) {
	long long res = NEUTRAL;
	for (l += N, r += N + 1; l < r; l /= 2, r /= 2) {
		if (l % 2 == 1) res = combine(res, seg[i][l++]);
		if (r % 2 == 1) res = combine(res, seg[i][--r]);
	}
	return res;
}

long long get(int x1, int y1, int x2, int y2) {
	long long res = NEUTRAL;
	for (x1 += N, x2 += N + 1; x1 < x2; x1 /= 2, x2 /= 2) {
		if (x1 % 2 == 1) res = combine(res, get_row(x1++, y1, y2));
		if (x2 % 2 == 1) res = combine(res, get_row(--x2, y1, y2));
	}
	return res;
}
