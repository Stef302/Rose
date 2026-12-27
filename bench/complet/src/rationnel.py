import time
from fractions import Fraction
d = time.perf_counter_ns()
rat = Fraction(1, 2)
for k in range(3, 501):
    rat += Fraction(1, k)
f = time.perf_counter_ns()
print(f"RESULT:{rat.numerator}/{rat.denominator}")
print(f"INTERNAL_NS:{f-d}")