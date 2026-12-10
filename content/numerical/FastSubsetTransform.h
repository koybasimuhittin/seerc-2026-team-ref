/**
 * Author: Lucian Bicsi
 * Date: 2015-06-25
 * License: GNU Free Documentation License 1.2
 * Source: csacademy
 * Description: Transform to a basis with fast convolutions of the form
 * $\displaystyle c[z] = \sum\nolimits_{z = x \oplus y} a[x] \cdot b[y]$,
 * where $\oplus$ is one of AND, OR, XOR. The size of $a$ must be a power of two.
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

void FST(vector<int>& a, bool inv) {
	for (int n = a.size(), step = 1; step < n; step *= 2) {
		for (int i = 0; i < n; i += 2 * step)
			for (int j = i; j < i + step; j++) {
				int &u = a[j], &v = a[j + step];
				tie(u, v) = inv ? make_pair(v - u, u) :
													make_pair(v, u + v); // AND
				// OR: inv ? make_pair(v, u - v) : make_pair(u + v, u);
				// XOR: make_pair(u + v, u - v);
			}
	}
	// if (inv) for (int& x : a) x /= a.size(); // XOR only
}
vector<int> conv(vector<int> a, vector<int> b) {
	FST(a, 0); FST(b, 0);
	for (int i = 0; i < a.size(); i++) a[i] *= b[i];
	FST(a, 1); return a;
}
