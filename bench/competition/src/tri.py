import time
MOD = 1000000007
t0 = time.perf_counter_ns()
s = 0
a = []
x = 12345
for _ in range(100000):
    x = (x * 1103515245 + 12345) & 0x7fffffff
    a.append(x % MOD)
a.sort()
for i, v in enumerate(a): s = (s + v*(i+1)) % MOD
ns = time.perf_counter_ns() - t0
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{ns}")
