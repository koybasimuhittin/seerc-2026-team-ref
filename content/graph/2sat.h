/**
 * Author: Emil Lenngren, Simon Lindholm
 * Date: 2011-11-29
 * License: CC0
 * Source: folklore
 * Description: Calculates a valid assignment to boolean variables a, b, c,... to a 2-SAT problem,
 * so that an expression of the type $(a||b)\&\&(!a||c)\&\&(d||!b)\&\&...$
 * becomes true, or reports that it is unsatisfiable.
 * Negated variables are represented by bit-inversions (\texttt{\tilde{}x}).
 * Usage:
 *  TwoSat ts(number of boolean variables);
 *  ts.either(0, \tilde3); // Var 0 is true or var 3 is false
 *  ts.set_value(2); // Var 2 is true
 *  ts.at_most_one({0,\tilde1,2}); // <= 1 of vars 0, \tilde1 and 2 are true
 *  ts.solve(); // Returns true iff it is solvable
 *  ts.values[0..N-1] holds the assigned values to the vars
 * Time: O(N+E), where N is the number of boolean variables, and E is the number of clauses.
 * Status: stress-tested
 */
#pragma once

struct TwoSat {
	int N;
	vector<vector<int>> adj;
	vector<int> values; // 0 = false, 1 = true
	TwoSat(int n = 0) : N(n), adj(2 * n) {}
	int add_var() { // (optional)
		adj.emplace_back(); adj.emplace_back();
		return N++;
	}
	void either(int a, int b) {
		a = max(2 * a, -1 - 2 * a);
		b = max(2 * b, -1 - 2 * b);
		adj[a].push_back(b ^ 1); adj[b].push_back(a ^ 1);
	}
	void set_value(int x) { either(x, x); }
	void at_most_one(const vector<int>& vars) { // (optional)
		if (vars.size() <= 1) return;
		int cur = ~vars[0];
		for (int i = 2; i < vars.size(); i++) {
			int next = add_var();
			either(cur, ~vars[i]); either(cur, next);
			either(~vars[i], next); cur = ~next;
		}
		either(cur, ~vars[1]);
	}
	vector<int> tin, comp, st;
	int time = 0;
	int dfs(int node) {
		int low = tin[node] = ++time, x;
		st.push_back(node);
		for (int to : adj[node])
			if (!comp[to]) low = min(low, tin[to] ?: dfs(to));
		if (low == tin[node]) do {
			x = st.back(); st.pop_back(); comp[x] = low;
			if (values[x >> 1] == -1) values[x >> 1] = x & 1;
		} while (x != node);
		return tin[node] = low;
	}
	bool solve() {
		values.assign(N, -1); tin.assign(2 * N, 0);
		comp = tin;
		for (int i = 0; i < 2 * N; i++) if (!comp[i]) dfs(i);
		for (int i = 0; i < N; i++)
			if (comp[2 * i] == comp[2 * i + 1]) return 0;
		return 1;
	}
};
