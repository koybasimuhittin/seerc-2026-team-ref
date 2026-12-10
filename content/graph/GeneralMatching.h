/**
 * Author: Simon Lindholm
 * Date: 2016-12-09
 * License: CC0
 * Source: http://www.mimuw.edu.pl/~mucha/pub/mucha_sankowski_focs04.pdf
 * Description: Matching for general graphs.
 * Fails with probability $N / \text{MOD}$.
 * Time: O(N^3)
 * Status: not very well tested
 */
#pragma once

#include "../numerical/MatrixInverse-mod.h"

vector<pair<int, int>> general_matching(
	int N, vector<pair<int, int>>& edges) {
	vector<vector<long long>> mat(N, vector<long long>(N)), inv;
	for (pair<int, int> e : edges) {
		int a = e.first, b = e.second, r = rand() % MOD;
		mat[a][b] = r; mat[b][a] = (MOD - r) % MOD;
	}
	int r = mat_inv(inv = mat), M = 2 * N - r, fi, fj;
	assert(r % 2 == 0);
	if (M != N) do {
			mat.resize(M, vector<long long>(M));
			for (int i = 0; i < N; i++) {
				mat[i].resize(M);
				for (int j = N; j < M; j++) {
					int r = rand() % MOD;
					mat[i][j] = r; mat[j][i] = (MOD - r) % MOD;
				}
			}
		} while (mat_inv(inv = mat) != M);
	vector<int> alive(M, 1);
	vector<pair<int, int>> ret;
	for (int it = 0; it < M / 2; it++) {
		for (int i = 0; i < M; i++)
			if (alive[i])
				for (int j = i + 1; j < M; j++)
					if (inv[i][j] && mat[i][j]) {
						fi = i; fj = j;
						goto done;
					}
		assert(0);
done:
		if (fj < N) ret.emplace_back(fi, fj);
		alive[fi] = alive[fj] = 0;
		for (int sw = 0; sw < 2; sw++) {
			long long a = fpow(inv[fi][fj], MOD - 2);
			for (int i = 0; i < M; i++)
				if (alive[i] && inv[i][fj]) {
					long long b = inv[i][fj] * a % MOD;
					for (int j = 0; j < M; j++)
						inv[i][j] = (inv[i][j] - inv[fi][j] * b) % MOD;
				}
			swap(fi, fj);
		}
	}
	return ret;
}
