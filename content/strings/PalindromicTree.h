/**
 * Author: Muhittin Koybasi
 * Description: Each node from 2 on is a different palindromic substring; 0 is the empty string, 1 is a helper of length $-1$.
 * \texttt{last} is the longest palindromic suffix. \texttt{suffix\_link[v]} is the longest palindrome that is a proper suffix of $v$.
 * Needs $N \ge |s| + 2$. Call \texttt{count\_occurrences()} at the end to get how many times each palindrome appears.
 * Usage: for (char c : str) add_char(c);
 * Time: O(26 N)
 * Status: stress-tested
 */
#pragma once

int32_t nxt[N][26];
int len[N] = {0, -1}, suffix_link[N] = {1}, cnt[N];
int last = 0, node_count = 2;
string s;

int get_link(int node) {
	int i = (int)s.size() - 1;
	while (i - len[node] - 1 < 0 || s[i - len[node] - 1] != s[i])
		node = suffix_link[node];
	return node;
}
void add_char(char ch) {
	s += ch;
	int c = ch - 'a', node = get_link(last);
	if (!nxt[node][c]) {
		int cur = node_count++;
		len[cur] = len[node] + 2;
		if (node != 1)
			suffix_link[cur] = nxt[get_link(suffix_link[node])][c];
		nxt[node][c] = cur;
	}
	last = nxt[node][c]; cnt[last]++;
}
void count_occurrences() {
	for (int node = node_count - 1; node >= 2; node--)
		cnt[suffix_link[node]] += cnt[node];
}
