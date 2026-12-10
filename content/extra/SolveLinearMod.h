/**
 * Author: Berk Sel
 * Description: Solves $Ax = b$ mod prime MOD ($A$ is $n \times m$). Returns -1 if there is no solution,
 * else the rank, and then $x$ is one solution (free variables are 0).
 * Time: O(n m \min(n, m) + \min(n, m) \log MOD)
 * Status: stress-tested
 */
#pragma once

#include "../number-theory/ModPow.h"

int solve_mod(vector<vector<long long>> A,
	vector<long long> b, vector<long long>& x) {
	int n = A.size(), m = x.size(), r = 0;
	vector<int> col;
	for (int i = 0; i < n; i++) {
		A[i].push_back(b[i]);
		for (auto& a : A[i]) a = (a % MOD + MOD) % MOD;
	}
	for (int c = 0; c < m && r < n; c++) {
		int p = r;
		while (p < n && A[p][c] == 0) p++;
		if (p == n) continue;
		swap(A[p], A[r]);
		long long v = inverse(A[r][c]);
		for (auto& a : A[r]) a = a * v % MOD;
		for (int i = 0; i < n; i++) {
			long long t = A[i][c];
			if (i == r || !t) continue;
			for (int k = c; k <= m; k++)
				A[i][k] = (A[i][k] - t * A[r][k] % MOD + MOD) % MOD;
		}
		col.push_back(c); r++;
	}
	for (int i = r; i < n; i++) if (A[i][m]) return -1;
	fill(x.begin(), x.end(), 0);
	for (int i = 0; i < r; i++) x[col[i]] = A[i][m];
	return r;
}
