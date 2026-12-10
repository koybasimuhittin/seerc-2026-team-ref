/**
 * Author: Simon Lindholm
 * Description: Pre-computation of modular inverses. Assumes N $\le$ MOD and that MOD is a prime.
 */
#pragma once

long long inv[N];
inv[1] = 1;
for (int i = 2; i < N; i++)
	inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
