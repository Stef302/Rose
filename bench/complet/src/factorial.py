import time
import math
d = time.perf_counter_ns()
r = math.factorial(5000)
f = time.perf_counter_ns()
print(f"RESULT:{r}")
print(f"INTERNAL_NS:{f-d}")