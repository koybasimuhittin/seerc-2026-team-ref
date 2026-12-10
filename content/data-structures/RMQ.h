/**
 * Author: Muhittin Koybasi
 * Description: Sparse table. \texttt{get\_min(l, r)} returns the minimum of arr[l..r] (inclusive) in constant time.
 * Time: $O(N \log N + Q)$
 */
#pragma once

int sparse[N][20];

void build_sparse(int n) {
	for (int i = 0; i < n; i++) sparse[i][0] = arr[i];
	for (int j = 1; j < 20; j++)
		for (int i = 0; i + (1 << j) <= n; i++)
			sparse[i][j] = min(sparse[i][j - 1],
				sparse[i + (1 << (j - 1))][j - 1]);
}
int get_min(int l, int r) {
	int j = __lg(r - l + 1);
	return min(sparse[l][j], sparse[r - (1 << j) + 1][j]);
}
