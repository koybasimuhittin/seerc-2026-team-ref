/**
 * Author: Ulf Lundstrom
 * Date: 2009-04-17
 * License: CC0
 * Source: Numeriska algoritmer med matlab, Gerd Eriksson, NADA, KTH
 * Description: Finds the argument minimizing the function $f$ in the interval $[a,b]$
 * assuming $f$ is unimodal on the interval, i.e. has only one local minimum and no local
 * maximum. The maximum error in the result is $eps$. Works equally well for maximization
 * with a small change in the code. See TernarySearch.h in the Various chapter for a
 * discrete version.
 *
 * \textbf{Two variables} (e.g. geometric median): if $f(x, y)$ is convex, put one search inside the other.
 * Otherwise try hill climbing (not exact): from the best point so far try the 8 neighbours at distance \texttt{step},
 * about 100 times, then halve \texttt{step} (from 1e9 to 1e-9).
 * Usage:
	double func(double x) { return 4+x+.3*x*x; }
	double xmin = gss(-1000,1000,func);
 * Time: O(\log((b-a) / \epsilon))
 * Status: tested
 */
#pragma once

template<class F>
double gss(double lo, double hi, F f) {
	double r = (sqrt(5) - 1) / 2, eps = 1e-7;
	double x1 = hi - r * (hi - lo), x2 = lo + r * (hi - lo);
	double y1 = f(x1), y2 = f(x2);
	while (hi - lo > eps)
		if (y1 < y2) { //change to > to find maximum
			hi = x2; x2 = x1; y2 = y1; x1 = hi - r * (hi - lo);
			y1 = f(x1);
		} else {
			lo = x1; x1 = x2; y1 = y2; x2 = lo + r * (hi - lo);
			y2 = f(x2);
		}
	return lo;
}
