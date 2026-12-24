import time
MOD = 1000000007
t0 = time.perf_counter_ns()
s = 0
a, b = 0, 1
for _ in range(10000000):
    s = (s + a) % MOD
    a, b = b, (a + b) % MOD
ns = time.perf_counter_ns() - t0
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{ns}")
