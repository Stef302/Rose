import time
n = 10_000
d = time.perf_counter_ns()
m = {}
for i in range(n):
    m[i] = i * i
s = sum(m[i] for i in range(n))
f = time.perf_counter_ns()
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{f-d}")