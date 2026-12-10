/**
 * Author: Muhittin Koybasi
 * Description: Factorials, inverse factorials and $\binom{n}{k}$ modulo a prime, for $n < N \le$ MOD.
 * Time: O(N) once, O(1) per query
 * Status: stress-tested
 */
#pragma once

#include "../number-theory/ModPow.h"

long long fact[N], inv_fact[N];

void build_factorials() {
	fact[0] = 1;
	for (int i = 1; i < N; i++) fact[i] = fact[i - 1] * i % MOD;
	inv_fact[N - 1] = inverse(fact[N - 1]);
	for (int i = N - 2; i >= 0; i--)
		inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
}
long long combination(int n, int k) {
	if (k < 0 || k > n) return 0;
	return fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD;
}
