import time
MOD = 1000000007
t0 = time.perf_counter_ns()
s = 0
for i in range(1, 10000000+1): s = (s + i*i) % MOD
ns = time.perf_counter_ns() - t0
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{ns}")
