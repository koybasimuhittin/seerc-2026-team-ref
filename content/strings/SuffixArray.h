/**
 * Author: Muhittin Koybasi
 * Description: \texttt{suffix\_array[i]} is the start of the $i$'th smallest suffix,
 * \texttt{cls[i]} is the place of the suffix starting at $i$, \texttt{lcp[i]} is the longest common prefix
 * of the $i$'th and $(i-1)$'th suffixes. Real suffixes are at $1..|str|$, place 0 is the empty one.
 * \texttt{find\_pattern} returns the first suffix $\ge$ pat.
 * Usage: build_suffix_array(str);
 * count = find_pattern(pat + char('z' + 1)) - find_pattern(pat);
 * Time: O(N \log N), find\_pattern $O(|pat| \log N)$
 * Status: stress-tested
 */
#pragma once

string s;
int suffix_array[N], cls[N], new_cls[N], freq[N], lcp[N];

void build_suffix_array(string str) {
	s = str + char(1); // smaller than all letters
	int n = s.size(), class_count = 256, k = 0;
	vector<int> order(n);
	for (int i = 0; i < n; i++) { order[i] = i; cls[i] = s[i]; }
	while (true) {
		fill(freq, freq + class_count, 0);
		for (int i = 0; i < n; i++) freq[cls[i]]++;
		for (int i = 1; i < class_count; i++)
			freq[i] += freq[i - 1];
		for (int i = n - 1; i >= 0; i--)
			suffix_array[--freq[cls[order[i]]]] = order[i];
		new_cls[suffix_array[0]] = 0;
		for (int i = 1; i < n; i++) {
			int a = suffix_array[i - 1], b = suffix_array[i];
			new_cls[b] = new_cls[a] + (cls[a] != cls[b] ||
				cls[(a + k) % n] != cls[(b + k) % n]);
		}
		copy(new_cls, new_cls + n, cls);
		class_count = cls[suffix_array[n - 1]] + 1;
		if (class_count == n) break;
		k = k == 0 ? 1 : 2 * k;
		for (int i = 0; i < n; i++)
			order[i] = (suffix_array[i] - k + n) % n;
	}
	for (int i = 0, len = 0; i < n - 1; i++) {
		int j = suffix_array[cls[i] - 1];
		while (s[i + len] == s[j + len]) len++;
		lcp[cls[i]] = len;
		if (len > 0) len--;
	}
}
int find_pattern(string pat) {
	int low = 1, high = s.size();
	while (low < high) {
		int mid = (low + high) / 2;
		if (s.compare(suffix_array[mid], pat.size(), pat) < 0)
			low = mid + 1;
		else high = mid;
	}
	return low;
}
