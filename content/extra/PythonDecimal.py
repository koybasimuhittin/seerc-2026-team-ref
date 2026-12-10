"""
 * Author: Sienne Staigas
 * Description: Real numbers with many digits, and fast big integers.
"""
from decimal import *
getcontext().prec = 50 # all digits, not only after the point
getcontext().rounding = ROUND_HALF_UP # default: ties to even
x = Decimal("0.1") # from a string or int, never a float
x = Decimal(2) / 3 # works with Decimal and int, not float
y = x.sqrt() # also exp(), ln(), log10(), x ** y
PI = Decimal("3.1415926535897932384626433832795028841971"
	"693993751058209749445923") # no pi, sin or cos inside
print(f"{x:.10f}") # rounded, 10 places. str(x): maybe 1E-8
z = x.quantize(Decimal("0.01"), ROUND_FLOOR) # 2 places
# also ROUND_CEILING, ROUND_DOWN (towards 0). int(x) cuts
# compare: abs(a - b) < Decimal("1e-40"), not a == b
# Decimal(-7) // 2 == -3 and % 3 == -1, like C++
# integers with 10^6 digits: fast * and print with
# setcontext(Context(prec=2 * 10**6, Emax=MAX_EMAX))
