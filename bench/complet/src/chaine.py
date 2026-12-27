import time
n = 50_000
s = ""
d = time.perf_counter_ns()
for i in range(n):
    s += str(i)
f = time.perf_counter_ns()
print(f"RESULT:{len(s)}")
print(f"INTERNAL_NS:{f-d}")