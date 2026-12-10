/**
 * Author: Muhittin Koybasi
 * Description: Computes an expression with + - * / and parentheses. Remove the spaces first.
 * Usage: s = "2*(3-1)"; pos = 0; expr();
 * Time: O(N)
 * Status: stress-tested
 */
#pragma once

string s;
int pos;
long long expr();

long long factor() {
	if (s[pos] == '-') {
		pos++;
		return -factor();
	}
	long long res = 0;
	if (s[pos] == '(') {
		pos++; res = expr();
		pos++; // ')'
		return res;
	}
	while (isdigit(s[pos])) res = res * 10 + s[pos++] - '0';
	return res;
}
long long term() {
	long long res = factor();
	while (s[pos] == '*' || s[pos] == '/') {
		if (s[pos++] == '*') res *= factor();
		else res /= factor();
	}
	return res;
}
long long expr() {
	long long res = term();
	while (s[pos] == '+' || s[pos] == '-') {
		if (s[pos++] == '+') res += term();
		else res -= term();
	}
	return res;
}
