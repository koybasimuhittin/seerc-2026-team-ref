/**
 * Author: Simon Lindholm
 * Description: Self-explanatory methods for string hashing.
 * \texttt{get\_hash(h, l, r)} is the hash of s[l..r-1].
 * Usage: vector<H> h = build_hash(s); get_hash(h, l, r);
 */
#pragma once

// Arithmetic mod 2^64-1. 2x slower than mod 2^64 and more
// code, but works on evil test data (e.g. Thue-Morse, where
// ABBA... and BAAB... of length 2^10 hash the same mod 2^64).
// "typedef ull H;" instead if you think test data is random,
// or work mod 10^9+7 if the Birthday paradox is not a problem.
typedef uint64_t ull;
struct H {
	ull x;
	H(ull x = 0) : x(x) {}
	H operator+(H o) { return x + o.x + (x + o.x < x); }
	H operator-(H o) { return *this + ~o.x; }
	H operator*(H o) {
		auto m = (__uint128_t)x * o.x;
		return H((ull)m) + (ull)(m >> 64);
	}
	ull get() const { return x + !~x; }
	bool operator==(H o) const { return get() == o.get(); }
	bool operator<(H o) const { return get() < o.get(); }
};
const H BASE = (long long)1e11 + 3; // (order ~ 3e9; random ok)
H power[N];

vector<H> build_hash(string& s) {
	vector<H> h(s.size() + 1);
	power[0] = 1;
	for (int i = 0; i < s.size(); i++) {
		h[i + 1] = h[i] * BASE + s[i];
		power[i + 1] = power[i] * BASE;
	}
	return h;
}
H get_hash(vector<H>& h, int l, int r) {
	return h[r] - h[l] * power[r - l];
}

vector<H> get_hashes(string& s, int length) {
	vector<H> h = build_hash(s), res;
	for (int i = 0; i + length <= s.size(); i++)
		res.push_back(get_hash(h, i, i + length));
	return res;
}
