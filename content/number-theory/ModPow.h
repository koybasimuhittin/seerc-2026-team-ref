/**
 * Author: Muhittin Koybasi
 * Description: $a^b$ mod $m$, and the inverse of $a$ (prime $m$ only). Needs $m < 3 \cdot 10^9$, use ModMulLL for larger ones.
 * Time: O(\log b)
 */
#pragma once

long long fpow(long long a, long long b, long long m = MOD) {
	if (b == 0) return 1;
	long long x = fpow(a, b / 2, m);
	x = x * x % m;
	return b & 1 ? x * a % m : x;
}
long long inverse(long long a, long long m = MOD) {
	return fpow(a, m - 2, m);
}
