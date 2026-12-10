/**
 * Author: someone on Codeforces
 * Date: 2017-03-14
 * Source: folklore
 * Description: Implicit treap: an array with log-time splits and joins.
 *  Can cut, move and reverse ranges, and get their sums.
 * Usage: for (int x : arr) t = merge(t, new Node(x));
 * Time: $O(\log N)$
 * Status: stress-tested
 */
#pragma once

struct Node {
	Node *l = 0, *r = 0;
	int val, prio, c = 1;
	long long sum; bool rev = false;
	Node(int val) : val(val), prio(rand()), sum(val) {}
	void push(); void recalc();
};

int cnt(Node* n) { return n ? n->c : 0; }
long long get_sum(Node* n) { return n ? n->sum : 0; }
void Node::recalc() {
	c = cnt(l) + cnt(r) + 1;
	sum = get_sum(l) + get_sum(r) + val;
}
void Node::push() {
	if (!rev) return;
	swap(l, r); rev = false;
	if (l) l->rev ^= 1;
	if (r) r->rev ^= 1;
}

template<class F> void each(Node* n, F f) {
	if (!n) return;
	n->push();
	each(n->l, f); f(n->val); each(n->r, f);
}

pair<Node*, Node*> split(Node* n, int k) {
	if (!n) return {};
	n->push();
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
		l->push(); l->r = merge(l->r, r); l->recalc();
		return l;
	} else {
		r->push(); r->l = merge(l, r->l); r->recalc();
		return r;
	}
}

Node* insert(Node* t, Node* n, int pos) {
	auto [l, r] = split(t, pos);
	return merge(merge(l, n), r);
}

// Move the range [l, r) to index k
void move(Node*& t, int l, int r, int k) {
	Node *a, *b, *c;
	tie(a, b) = split(t, l);
	tie(b, c) = split(b, r - l);
	if (k <= l) t = merge(insert(a, b, k), c);
	else t = merge(a, insert(c, b, k - r));
}

void reverse_range(Node*& t, int l, int r) { // [l, r)
	auto [ab, c] = split(t, r);
	auto [a, b] = split(ab, l);
	if (b) b->rev ^= 1;
	t = merge(merge(a, b), c);
}

long long range_sum(Node*& t, int l, int r) { // [l, r)
	auto [ab, c] = split(t, r);
	auto [a, b] = split(ab, l);
	long long res = get_sum(b);
	t = merge(merge(a, b), c);
	return res;
}
