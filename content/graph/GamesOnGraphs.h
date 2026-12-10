/**
 * Author: Muhittin Koybasi
 * Description: Two players move a token along the edges of a directed graph that can have cycles; who cannot move loses.
 * For the player to move, \texttt{state[v]} is 1: win, 2: lose, 0: draw.
 * Time: O(V + E)
 * Status: stress-tested
 */
#pragma once

vector<int> solve_game(vector<vector<int>>& adj) {
	int n = adj.size();
	vector<vector<int>> rev_adj(n);
	vector<int> moves_left(n), state(n);
	queue<int> q;
	for (int u = 0; u < n; u++) {
		for (int v : adj[u]) rev_adj[v].push_back(u);
		moves_left[u] = adj[u].size();
		if (moves_left[u] == 0) { state[u] = 2; q.push(u); }
	}
	while (!q.empty()) {
		int v = q.front(); q.pop();
		for (int u : rev_adj[v]) {
			if (state[u]) continue;
			moves_left[u]--;
			if (state[v] == 2) state[u] = 1;
			else if (moves_left[u] == 0) state[u] = 2;
			if (state[u]) q.push(u);
		}
	}
	return state;
}
