/**
 * Author: Simon Lindholm
 * Date: 2019-12-28
 * License: CC0
 * Source: https://github.com/hoke-t/tamu-kactl/blob/master/content/data-structures/MoQueries.h
 * Description: Answer interval queries $[l, r)$ offline by finding an approximate TSP through the queries,
 * and moving from one query to the next by adding/removing points at the ends.
 *
 * \textbf{Paths in a tree:} write each node twice, when the DFS enters ($in_v$) and leaves it ($out_v$). Let $in_a \le in_b$.
 * If $a$ is an ancestor of $b$, use $[in_a, in_b + 1)$, else $[out_a, in_b + 1)$ and also add the LCA. A node seen twice is not on the path.
 * Time: O(N \sqrt Q)
 * Status: stress-tested
 */
#pragma once

void add(int ind, int end) { ... } // add a[ind] (end = 0 or 1)
void del(int ind, int end) { ... } // remove a[ind]
int calc() { ... } // compute current answer

vector<int> mo(vector<pair<int, int>> queries) {
	int L = 0, R = 0, block = 350; // ~N/sqrt(Q)
	vector<int> order(queries.size()), res = order;
#define K(q) make_pair(q.first / block, \
	q.second ^ -(q.first / block & 1))
	iota(begin(order), end(order), 0);
	sort(begin(order), end(order), [&](int a, int b) {
		return K(queries[a]) < K(queries[b]); });
	for (int qi : order) {
		pair<int, int> q = queries[qi];
		while (L > q.first) add(--L, 0);
		while (R < q.second) add(R++, 1);
		while (L < q.first) del(L++, 0);
		while (R > q.second) del(--R, 1);
		res[qi] = calc();
	}
	return res;
}
