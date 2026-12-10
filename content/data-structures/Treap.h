/**
 * Author: someone on Codeforces
 * Date: 2017-03-14
 * Source: folklore
 * Description: A short self-balancing tree. It acts as a
 *  sequential container with log-time splits/joins, and
 *  is easy to augment with additional data.
 * Time: $O(\log N)$
 * Status: stress-tested
 */
#pragma once

struct Node {
	Node *l = 0, *r = 0;
	int val, prio, c = 1;
	Node(int val) : val(val), prio(rand()) {}
	void recalc();
};

int cnt(Node* n) { return n ? n->c : 0; }
void Node::recalc() { c = cnt(l) + cnt(r) + 1; }

template<class F> void each(Node* n, F f) {
	if (n) { each(n->l, f); f(n->val); each(n->r, f); }
}

pair<Node*, Node*> split(Node* n, int k) {
	if (!n) return {};
	if (cnt(n->l) >= k) { // "n->val >= k" for lower_bound(k)
		auto [L, R] = split(n->l, k);
		n->l = R; n->recalc(); return {L, n};
	} else {
		auto [L, R] = split(
			n->r, k - cnt(n->l) - 1); // and just "k"
		n->r = L; n->recalc(); return {n, R};
	}
}

Node* merge(Node* l, Node* r) {
	if (!l) return r;
	if (!r) return l;
	if (l->prio > r->prio) {
		l->r = merge(l->r, r); l->recalc();
		return l;
	} else {
		r->l = merge(l, r->l); r->recalc();
		return r;
	}
}

Node* insert(Node* t, Node* n, int pos) {
	auto [l, r] = split(t, pos);
	return merge(merge(l, n), r);
}

// Example application: move the range [l, r) to index k
void move(Node*& t, int l, int r, int k) {
	Node *a, *b, *c;
	tie(a, b) = split(t, l);
	tie(b, c) = split(b, r - l);
	if (k <= l) t = merge(insert(a, b, k), c);
	else t = merge(a, insert(c, b, k - r));
}
