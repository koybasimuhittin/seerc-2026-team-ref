/**
 * Author: Muhittin Koybasi
 * Description: Prime sieve for generating all primes smaller than N.
 * Time: N=10^7 $\approx$ 0.1 s.
 */
#pragma once

vector<bool> is_prime(N, true);
vector<int> primes;

void sieve() {
	is_prime[0] = is_prime[1] = false;
	for (int i = 2; i < N; i++) {
		if (!is_prime[i]) continue;
		primes.push_back(i);
		for (int j = i * i; j < N; j += i) is_prime[j] = false;
	}
}
