/**
 * Author: Muhittin Koybasi
 * Description: Duval's algorithm. Splits $s$ into strings $w_1 \ge w_2 \ge \dots$ that are each strictly smaller than all their
 * rotations. Returns where each one starts. The last one starts at the smallest suffix of $s$.
 * Time: O(N)
 * Status: stress-tested
 */
#pragma once

vector<int> lyndon(const string& s) {
	vector<int> res;
	int n = s.size(), i = 0;
	while (i < n) {
		int j = i + 1, k = i;
		while (j < n && s[k] <= s[j]) {
			if (s[k] < s[j]) k = i;
			else k++;
			j++;
		}
		while (i <= k) { res.push_back(i); i += j - k; }
	}
	return res;
}
