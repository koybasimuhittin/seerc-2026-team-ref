/**
 * Author: Unknown
 * Date: 2002-09-15
 * Source: predates tinyKACTL
 * Description: Finds two integers $x$ and $y$, such that $ax+by=\gcd(a,b)$. If
 * you just need gcd, use the built in \texttt{\_\_gcd} instead.
 * If $a$ and $b$ are coprime, then $x$ is the inverse of $a \pmod{b}$.
 */
#pragma once

long long euclid(
	long long a, long long b, long long& x, long long& y) {
	if (!b) { x = 1; y = 0; return a; }
	long long g = euclid(b, a % b, y, x);
	y -= a / b * x; return g;
}
