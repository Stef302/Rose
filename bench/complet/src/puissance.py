import time
d = time.perf_counter_ns()
r = 2 ** 50000
f = time.perf_counter_ns()
print(f"RESULT:{r}")
print(f"INTERNAL_NS:{f-d}")