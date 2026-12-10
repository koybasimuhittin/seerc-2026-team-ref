/**
 * Author: Muhittin Koybasi
 * Description: Finds many patterns in one text. $N$ must be larger than the total length of the patterns.
 * \texttt{insert\_trie} returns the node of the pattern; after \texttt{count\_matches(t)},
 * \texttt{visits[node]} is how many times it appears in $t$.
 * \texttt{out[v]} is the next pattern ending at the same place as $v$ (a shorter one), 0 if none.
 * A state $v$ ends with some pattern iff \texttt{is\_end[v] || out[v]} (useful for DP).
 * Time: O(26N) to build, $O(|t| + N)$ per text
 * Status: stress-tested
 */
#pragma once

int32_t trie[N][26];
int fail[N], out[N], visits[N], trie_size;
bool is_end[N];
vector<int> order; // bfs order

int insert_trie(string s) {
	int node = 0;
	for (char ch : s) {
		int c = ch - 'a';
		if (!trie[node][c]) trie[node][c] = ++trie_size;
		node = trie[node][c];
	}
	is_end[node] = true; return node;
}
void build_automaton() { // after all inserts
	order = {0};
	for (int i = 0; i < order.size(); i++) {
		int node = order[i];
		for (int c = 0; c < 26; c++) {
			int child = trie[node][c];
			int to = node ? trie[fail[node]][c] : 0;
			if (child) {
				fail[child] = to;
				out[child] = is_end[to] ? to : out[to];
				order.push_back(child);
			} else trie[node][c] = to;
		}
	}
}
void count_matches(string t) {
	fill(visits, visits + trie_size + 1, 0);
	int node = 0;
	for (char ch : t) {
		node = trie[node][ch - 'a']; visits[node]++;
		// matches here: for (v = node; v; v = out[v])
		//   if (is_end[v]) ...
	}
	for (int i = order.size() - 1; i > 0; i--)
		visits[fail[order[i]]] += visits[order[i]];
}
