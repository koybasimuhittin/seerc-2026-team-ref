/**
 * Author: Muhittin Koybasi
 * Description: Largest set of elements $0..n-1$ that is independent in both matroids, for example a forest (DSU) with all colors different.
 * A matroid needs \texttt{clear()}, \texttt{add(x)} and \texttt{check(x)}: can $x$ be added to the current set?
 * Time: $O(R^2)$ clears and adds, $O(R^2 N)$ checks for an answer of size $R$, times $R$ adds
 * Status: stress-tested
 */
#pragma once

template<class A, class B>
vector<int> matroid_intersection(int n, A a, B b) {
	vector<bool> chosen(n);
	while (true) {
		vector<int> cur, rest, par(n, -2);
		for (int i = 0; i < n; i++)
			(chosen[i] ? cur : rest).push_back(i);
		vector<vector<int>> adj(n);
		vector<bool> is_end(n);
		queue<int> q;
		a.clear(); b.clear();
		for (int x : cur) { a.add(x); b.add(x); }
		for (int y : rest) {
			is_end[y] = b.check(y);
			if (!a.check(y)) continue;
			par[y] = -1; q.push(y);
		}
		for (int x : cur) { // x can be replaced with y
			a.clear(); b.clear();
			for (int z : cur)
				if (z != x) { a.add(z); b.add(z); }
			for (int y : rest) {
				if (a.check(y)) adj[x].push_back(y);
				if (b.check(y)) adj[y].push_back(x);
			}
		}
		int end = -1;
		while (!q.empty() && end == -1) {
			int x = q.front(); q.pop();
			if (is_end[x]) end = x;
			for (int y : adj[x])
				if (par[y] == -2) { par[y] = x; q.push(y); }
		}
		if (end == -1) return cur;
		for (; end != -1; end = par[end]) chosen[end].flip();
	}
}
