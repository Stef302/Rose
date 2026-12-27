import time
import math
ga = int("1234567890" * 200)
gb = int("9876543210" * 200)
d = time.perf_counter_ns()
g = math.gcd(ga, gb)
f = time.perf_counter_ns()
print(f"RESULT:{g}")
print(f"INTERNAL_NS:{f-d}")