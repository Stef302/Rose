import time
t0 = time.perf_counter_ns()
total = 0
for a in range(1, 10000001):
    total += a * a
ns = time.perf_counter_ns() - t0
print(f"RESULT:{total}")
print(f"INTERNAL_NS:{ns}")