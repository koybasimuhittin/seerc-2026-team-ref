/**
 * Author: Unknown
 * Date: 2014-11-27
 * Source: somewhere on github
 * Description: Calculates determinant using modular arithmetics.
 * Modulos can also be removed to get a pure-integer version.
 * Time: $O(N^3)$
 * Status: bruteforce-tested for N <= 3, mod <= 7
 */
#pragma once

long long det(vector<vector<long long>>& a) {
	int n = a.size();
	long long ans = 1;
	for (int i = 0; i < n; i++) {
		for (int j = i + 1; j < n; j++) {
			while (a[j][i] != 0) { // gcd step
				long long t = a[i][i] / a[j][i];
				if (t)
					for (int k = i; k < n; k++)
						a[i][k] = (a[i][k] - a[j][k] * t) % MOD;
				swap(a[i], a[j]); ans *= -1;
			}
		}
		ans = ans * a[i][i] % MOD;
		if (!ans) return 0;
	}
	return (ans + MOD) % MOD;
}
