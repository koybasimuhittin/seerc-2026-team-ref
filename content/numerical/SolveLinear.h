/**
 * Author: Per Austrin, Simon Lindholm
 * Date: 2004-02-08
 * License: CC0
 * Description: Solves $A * x = b$. If there are multiple solutions, an arbitrary one is returned.
 *  Returns rank, or -1 if no solutions. Data in $A$ and $b$ is lost.
 *
 * \textbf{Tridiagonal} systems $a_i = b_i a_{i-1} + c_i a_{i+1} + d_i$ ($a_0$, $a_{n+1}$ known) in $O(n)$: we have
 * $a_i = p_i a_{i+1} + q_i$ with $p_0 = 0$, $q_0 = a_0$, $p_i = c_i / t$, $q_i = (d_i + b_i q_{i-1}) / t$ where
 * $t = 1 - b_i p_{i-1}$. Then compute $a_n, \dots, a_1$.
 * Time: O(n^2 m)
 * Status: tested on kattis:equationsolver, and bruteforce-tested mod 3 and 5 for n,m <= 3
 */
#pragma once

typedef vector<double> vd;
const double eps = 1e-12;

int solve_linear(vector<vd>& A, vd& b, vd& x) {
	int n = A.size(), m = x.size(), rank = 0, best_row, best_col;
	if (n) assert((int)A[0].size() == m);
	vector<int> col(m);
	iota(begin(col), end(col), 0);
	for (int i = 0; i < n; i++) {
		double v, best_val = 0;
		for (int r = i; r < n; r++)
			for (int c = i; c < m; c++)
				if ((v = fabs(A[r][c])) > best_val) {
					best_row = r; best_col = c; best_val = v;
				}
		if (best_val <= eps) {
			for (int j = i; j < n; j++)
				if (fabs(b[j]) > eps) return -1;
			break;
		}
		swap(A[i], A[best_row]); swap(b[i], b[best_row]);
		swap(col[i], col[best_col]);
		for (int j = 0; j < n; j++) swap(A[j][i], A[j][best_col]);
		best_val = 1 / A[i][i];
		for (int j = i + 1; j < n; j++) {
			double fac = A[j][i] * best_val;
			b[j] -= fac * b[i];
			for (int k = i + 1; k < m; k++) A[j][k] -= fac * A[i][k];
		}
		rank++;
	}
	x.assign(m, 0);
	for (int i = rank; i--;) {
		b[i] /= A[i][i]; x[col[i]] = b[i];
		for (int j = 0; j < i; j++) b[j] -= A[j][i] * b[i];
	}
	return rank; // (multiple solutions if rank < m)
}
