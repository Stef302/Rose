import time
n = 200_000
d = time.perf_counter_ns()
arr = list(range(1, n + 1))
s = sum(arr)
f = time.perf_counter_ns()
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{f-d}")