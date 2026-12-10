/**
 * Author: Johan Sannemo
 * Date: 2016-12-15
 * License: CC0
 * Description: pi[x] computes the length of the longest prefix of s that ends at x,
 * other than s[0...x] itself (abacaba -> 0010123).
 * Can be used to find all occurrences of a string.
 * Time: O(n)
 * Status: Tested on kattis:stringmatching
 */
#pragma once

vector<int> pi(const string& s) {
	vector<int> p(s.size());
	for (int i = 1; i < s.size(); i++) {
		int len = p[i - 1];
		while (len && s[i] != s[len]) len = p[len - 1];
		p[i] = len + (s[i] == s[len]);
	}
	return p;
}

vector<int> match(const string& s, const string& pat) {
	vector<int> p = pi(pat + '\0' + s), res;
	for (int i = (int)p.size() - (int)s.size(); i < p.size();
		i++)
		if (p[i] == (int)pat.size())
			res.push_back(i - 2 * (int)pat.size());
	return res;
}
