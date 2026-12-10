/**
 * Author: Muhittin Koybasi
 * Description: 1-indexed. \texttt{add}: arr[i] += x. \texttt{get}: arr[1] + ... + arr[i].
 * \texttt{find\_first}: min i with get(i) >= sum (needs arr[i] >= 0), N if there is none.
 * Time: O(\log N)
 */
#pragma once

long long bit[N];

void add(int i, long long x) {
	for (; i < N; i += i & -i) bit[i] += x;
}
long long get(int i) {
	long long res = 0;
	for (; i > 0; i -= i & -i) res += bit[i];
	return res;
}
int find_first(long long sum) {
	int pos = 0;
	for (int pw = 1 << 20; pw > 0; pw /= 2) {
		if (pos + pw < N && bit[pos + pw] < sum) {
			pos += pw; sum -= bit[pos];
		}
	}
	return pos + 1;
}
