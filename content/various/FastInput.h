/**
 * Author: chilli
 * License: CC0
 * Source: Own work
 * Description: Read an integer from stdin. Usage requires your program to pipe in
 * input from file.
 * Usage: ./a.out < input.txt
 * Time: About 5x as fast as cin/scanf.
 * Status: tested on SPOJ INTEST, unit tested
 */
#pragma once

inline char gc() { // like getchar()
	static char buf[1 << 16];
	static size_t pos, len;
	if (pos >= len) {
		buf[0] = 0; pos = 0;
		len = fread(buf, 1, sizeof(buf), stdin);
	}
	return buf[pos++]; // returns 0 on EOF
}

int read_int() {
	int res, ch;
	while ((res = gc()) < 40);
	if (res == '-') return -read_int();
	while ((ch = gc()) >= 48) res = res * 10 + ch - 480;
	return res - 48;
}
