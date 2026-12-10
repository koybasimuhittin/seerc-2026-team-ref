/**
 * Author: Muhittin Koybasi
 * Description: Main--Lorentz: finds all the substrings of the form $xx$. \texttt{\{l, r, k\}} in \texttt{reps} means that
 * one of length $2k$ starts at each position $l..r$. Every $xx$ is found exactly once. $s$ must not contain \#.
 * Usage: find_reps(s);
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

#include "Zfunc.h"

vector<array<int, 3>> reps;

void find_reps(const string& s, int start = 0) {
	int n = s.size(), m = n / 2;
	if (n < 2) return;
	string a = s.substr(0, m), b = s.substr(m);
	find_reps(a, start); find_reps(b, start + m);
	string ra(a.rbegin(), a.rend()), rb(b.rbegin(), b.rend());
	vector<int> z1 = Z(ra), z2 = Z(b + '#' + a);
	vector<int> z3 = Z(ra + '#' + rb), z4 = Z(b);
	z1.push_back(0); z4.push_back(0);
	for (int i = 0; i < n; i++) {
		bool left = i < m;
		int k = left ? m - i : i - m + 1;
		int k1 = left ? z1[k] : z3[n - i + m];
		int k2 = left ? z2[n - m + 1 + i] : z4[k];
		int lo = max<int>(1, k - k2), hi = min(k - left, k1);
		if (lo > hi) continue;
		int pos = start + (left ? i : i - k + 1);
		reps.push_back({pos - hi, pos - lo, k});
	}
}
