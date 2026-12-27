import time
n = 100_000
arr = [f"key_{(i * 7919) % n:08}" for i in range(n)]
d = time.perf_counter_ns()
arr.sort()
f = time.perf_counter_ns()
s = sum(len(x) for x in arr)
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{f-d}")