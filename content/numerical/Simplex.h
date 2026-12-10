/**
 * Author: Stanford
 * Source: Stanford Notebook
 * License: MIT
 * Description: Solves a general linear maximization problem: maximize $c^T x$ subject to $Ax \le b$, $x \ge 0$.
 * Returns -inf if there is no solution, inf if there are arbitrarily good solutions, or the maximum value of $c^T x$ otherwise.
 * The input vector is set to an optimal $x$ (or in the unbounded case, an arbitrary solution fulfilling the constraints).
 * Numerical stability is not guaranteed. For better performance, define variables such that $x = 0$ is viable.
 * Usage:
 * vector<vector<double>> A = {{1,-1}, {-1,1}, {-1,-2}};
 * vector<double> b = {1,1,-4}, c = {-1,-1}, x;
 * double val = LPSolver(A, b, c).solve(x);
 * Time: O(NM * \#pivots), where a pivot may be e.g. an edge relaxation. O(2^n) in the general case.
 * Status: stress-tested
 */
#pragma once

struct LPSolver {
	const double eps = 1e-8, inf = 1 / .0;
	int m, n;
	vector<int> N, B;
	vector<vector<double>> D;
	LPSolver(const vector<vector<double>>& A,
		const vector<double>& b, const vector<double>& c) :
		m(b.size()), n(c.size()), N(n + 1), B(m),
		D(m + 2, vector<double>(n + 2)) {
		for (int i = 0; i < m; i++) {
			for (int j = 0; j < n; j++) D[i][j] = A[i][j];
			B[i] = n + i; D[i][n] = -1; D[i][n + 1] = b[i];
		}
		for (int j = 0; j < n; j++) { N[j] = j; D[m][j] = -c[j]; }
		N[n] = -1; D[m + 1][n] = 1;
	}
	bool less_col(int row, int j, int s) {
		return s == -1 || make_pair(D[row][j], N[j]) <
			make_pair(D[row][s], N[s]);
	}
	void pivot(int r, int s) {
		double inv = 1 / D[r][s];
		for (int i = 0; i < m + 2; i++)
			if (i != r && abs(D[i][s]) > eps) {
				double inv2 = D[i][s] * inv;
				for (int j = 0; j < n + 2; j++)
					D[i][j] -= D[r][j] * inv2;
				D[i][s] = D[r][s] * inv2;
			}
		for (int j = 0; j < n + 2; j++) if (j != s) D[r][j] *= inv;
		for (int i = 0; i < m + 2; i++)
			if (i != r) D[i][s] *= -inv;
		D[r][s] = inv; swap(B[r], N[s]);
	}
	bool simplex(int phase) {
		int x = m + phase - 1;
		while (true) {
			int s = -1, r = -1;
			for (int j = 0; j < n + 1; j++)
				if (N[j] != -phase && less_col(x, j, s)) s = j;
			if (D[x][s] >= -eps) return true;
			for (int i = 0; i < m; i++) {
				if (D[i][s] <= eps) continue;
				if (r == -1 ||
					make_pair(D[i][n + 1] / D[i][s], B[i]) <
					make_pair(D[r][n + 1] / D[r][s], B[r])) r = i;
			}
			if (r == -1) return false;
			pivot(r, s);
		}
	}
	double solve(vector<double>& x) {
		int r = 0;
		for (int i = 1; i < m; i++)
			if (D[i][n + 1] < D[r][n + 1]) r = i;
		if (D[r][n + 1] < -eps) {
			pivot(r, n);
			if (!simplex(2) || D[m + 1][n + 1] < -eps) return -inf;
			for (int i = 0; i < m; i++)
				if (B[i] == -1) {
					int s = 0;
					for (int j = 1; j < n + 1; j++)
						if (less_col(i, j, s)) s = j;
					pivot(i, s);
				}
		}
		bool ok = simplex(1);
		x = vector<double>(n);
		for (int i = 0; i < m; i++)
			if (B[i] < n) x[B[i]] = D[i][n + 1];
		return ok ? D[m][n + 1] : inf;
	}
};
