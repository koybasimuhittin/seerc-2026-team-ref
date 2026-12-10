/**
 * Author: Muhittin Koybasi
 * Description: \texttt{get\_sum(n)} $= \sum_{i \le n} \mu(i)$ for $n \le 10^{11}$: fill \texttt{pre} with the prefix sums first.
 * Works for any $f$ if the prefix sums of $f * 1$ are known ($f * 1$ is the sum of $f$ over the divisors).
 * \texttt{count\_primes(n)} is the number of primes $\le n$.
 * Usage: linear_sieve(); pre[i] = pre[i - 1] + mobius[i];
 * Time: O(n^{2/3}) for \texttt{get\_sum}, $O(n^{3/4})$ for \texttt{count\_primes}
 * Status: stress-tested
 */
#pragma once

#include "LinearSieve.h"

long long pre[LIM];
map<long long, long long> memo;

long long get_sum(long long n) {
	if (n < LIM) return pre[n];
	if (memo.count(n)) return memo[n];
	long long res = 1; // sum of f * 1; for phi it is n(n+1)/2
	for (long long l = 2, r; l <= n; l = r + 1) {
		r = n / (n / l);
		res -= (r - l + 1) * get_sum(n / l);
	}
	return memo[n] = res;
}
long long count_primes(long long n) {
	long long root = sqrtl(n);
	vector<long long> small(root + 2), large(root + 2);
	for (long long i = 1; i <= root; i++) {
		small[i] = i - 1; // primes <= i
		large[i] = n / i - 1; // primes <= n / i
	}
	for (long long p = 2; p <= root; p++) {
		if (small[p] == small[p - 1]) continue;
		long long cnt = small[p - 1], sq = p * p;
		for (long long i = 1; i <= root && i * sq <= n; i++)
			large[i] -= (i * p <= root ? large[i * p] :
				small[n / (i * p)]) - cnt;
		for (long long i = root; i >= sq; i--)
			small[i] -= small[i / p] - cnt;
	}
	return large[1];
}
