/**
 * Author: Muhittin Koybasi
 * Description: Smallest $g$ such that $g^0, g^1, \dots, g^{p-2}$ are all different modulo the prime $p$.
 * \texttt{discrete\_root} finds all $x$ with $x^k \equiv a \pmod p$, for $a \ge 0$ and $p < 3 \cdot 10^9$.
 * Time: $O(\sqrt p)$ for both, plus the answers
 * Status: stress-tested
 */
#pragma once

#include "ModPow.h"
#include "ModLog.h"

long long primitive_root(long long p) {
	vector<long long> exps;
	long long rest = p - 1;
	for (long long i = 2; i * i <= rest; i++) {
		if (rest % i == 0) exps.push_back((p - 1) / i);
		while (rest % i == 0) rest /= i;
	}
	if (rest > 1) exps.push_back((p - 1) / rest);
	for (long long g = 1;; g++) {
		bool ok = true;
		for (long long e : exps)
			if (fpow(g, e, p) == 1) ok = false;
		if (ok) return g;
	}
}
vector<long long> discrete_root(
	long long k, long long a, long long p) {
	if (a % p == 0) return {0};
	long long g = primitive_root(p);
	long long y = mod_log(fpow(g, k, p), a % p, p);
	if (y == -1) return {};
	long long step = (p - 1) / __gcd(k, p - 1);
	vector<long long> res;
	for (long long i = y % step; i < p - 1; i += step)
		res.push_back(fpow(g, i, p));
	return res;
}
