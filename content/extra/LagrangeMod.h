/**
 * Author: Berk Sel
 * Description: Given $y_i = f(i)$ for $i = 0 \dots k$, where $f$ is a polynomial of degree at most $k$, returns $f(x)$
 * mod prime MOD, for any $x$. E.g. $\sum_{i=1}^x i^m$ has degree $m+1$.
 * Time: O(k + \log MOD)
 * Status: stress-tested
 */
#pragma once

#include "../number-theory/ModPow.h"

long long lagrange(vector<long long> y, long long x) {
	int k = y.size() - 1;
	x = (x % MOD + MOD) % MOD;
	vector<long long> pre(k + 2, 1), suf(k + 2, 1);
	for (int i = 0; i <= k; i++)
		pre[i + 1] = pre[i] * ((x - i + MOD) % MOD) % MOD;
	for (int i = k; i >= 0; i--)
		suf[i] = suf[i + 1] * ((x - i + MOD) % MOD) % MOD;
	long long res = 0, f = 1; // f = k!
	for (int i = 1; i <= k; i++) f = f * i % MOD;
	vector<long long> inv(k + 1); // inv[i] = 1/i!
	inv[k] = inverse(f);
	for (int i = k; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
	for (int i = 0; i <= k; i++) {
		long long t = y[i] % MOD * pre[i] % MOD * suf[i + 1] %
			MOD * inv[i] % MOD * inv[k - i] % MOD;
		res = ((k - i) & 1 ? res - t + MOD : res + t) % MOD;
	}
	return res;
}
