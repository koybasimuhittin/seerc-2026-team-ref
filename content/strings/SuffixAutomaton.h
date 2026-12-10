/**
 * Author: Muhittin Koybasi
 * Description: Smallest automaton of all substrings of $s$; the root is 1 and 0 means no edge.
 * Node $v$ holds the substrings with lengths in (\texttt{len[suffix\_link[v]]}, \texttt{len[v]}],
 * which appear at the same \texttt{occ[v]} places (call \texttt{count\_occurrences} first).
 * The number of different substrings is $\sum_{v \ge 2}$ \texttt{len[v] - len[suffix\_link[v]]}.
 * Usage: for (char ch : s) add_char(ch);
 * Time: O(26N)
 * Status: stress-tested
 */
#pragma once

int32_t nxt[2 * N][26];
int suffix_link[2 * N], len[2 * N], occ[2 * N];
int last = 1, node_count = 1;

void add_char(char ch) {
	int c = ch - 'a', cur = ++node_count, p = last;
	len[cur] = len[last] + 1; occ[cur] = 1;
	last = cur;
	while (p && !nxt[p][c]) {
		nxt[p][c] = cur; p = suffix_link[p];
	}
	int q = nxt[p][c];
	if (p == 0) suffix_link[cur] = 1;
	else if (len[q] == len[p] + 1) suffix_link[cur] = q;
	else {
		int clone = ++node_count;
		copy(nxt[q], nxt[q] + 26, nxt[clone]);
		len[clone] = len[p] + 1;
		suffix_link[clone] = suffix_link[q];
		suffix_link[q] = suffix_link[cur] = clone;
		while (p && nxt[p][c] == q) {
			nxt[p][c] = clone; p = suffix_link[p];
		}
	}
}
void count_occurrences() {
	vector<int> order(node_count);
	iota(order.begin(), order.end(), 1);
	sort(order.begin(), order.end(),
		[&](int a, int b) { return len[a] > len[b]; });
	for (int v : order) occ[suffix_link[v]] += occ[v];
}
