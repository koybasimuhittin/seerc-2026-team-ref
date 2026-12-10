/**
 * Author: Muhittin Koybasi
 * Description: Smallest prime factor, $\phi$ and $\mu$ of all the numbers below \texttt{LIM}.
 * Another multiplicative function can be computed in the same way.
 *
 * $\phi(n) = n \prod_{p|n} (1 - 1/p)$, \quad $\sum_{d|n} \phi(d) = n$.
 * Time: LIM=1e7 $\approx$ 0.15s
 * Status: stress-tested
 */
#pragma once

const int LIM = 1e7;
int32_t spf[LIM], phi[LIM], mobius[LIM];
vector<int> primes;

void linear_sieve() {
	phi[1] = mobius[1] = 1;
	for (int i = 2; i < LIM; i++) {
		if (!spf[i]) {
			spf[i] = i; phi[i] = i - 1; mobius[i] = -1;
			primes.push_back(i);
		}
		for (long long p : primes) {
			if (p > spf[i] || i * p >= LIM) break;
			spf[i * p] = p;
			if (p == spf[i]) {
				phi[i * p] = phi[i] * p; mobius[i * p] = 0;
			} else {
				phi[i * p] = phi[i] * (p - 1);
				mobius[i * p] = -mobius[i];
			}
		}
	}
}
