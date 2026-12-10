/**
 * Author: Muhittin Koybasi
 * Description: Basis of the numbers under xor, $0 \le x < 2^M$.
 * To query a range $[l, r]$, insert \texttt{arr[i]} with \texttt{idx = i} for all $i \le r$, then pass $l$.
 * Without ranges leave \texttt{idx} and \texttt{l} out.
 * There are $2^{rank}$ different subset xors, each of them made by $2^{n-rank}$ subsets.
 * Time: O(M) per operation
 * Status: stress-tested
 */
#pragma once

const int BITS = 60;
long long basis[BITS];
int pos[BITS], basis_rank;

void insert_into_basis(long long x, int idx = 0) {
	for (int i = BITS - 1; i >= 0; i--) {
		if ((x & (1LL << i)) == 0) continue;
		if (basis[i] == 0) {
			basis[i] = x; pos[i] = idx; basis_rank++;
			return;
		}
		if (pos[i] < idx) { swap(basis[i], x); swap(pos[i], idx); }
		x ^= basis[i];
	}
}
long long get_max(int l = 0) { // maximum subset xor
	long long res = 0;
	for (int i = BITS - 1; i >= 0; i--)
		if (pos[i] >= l) res = max(res, res ^ basis[i]);
	return res;
}
bool can_make(long long x, int l = 0) { // is x a subset xor?
	for (int i = BITS - 1; i >= 0; i--)
		if (x & (1LL << i) && pos[i] >= l) x ^= basis[i];
	return x == 0;
}
