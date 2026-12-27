import time
MOD = 1000000007
t0 = time.perf_counter_ns()
s = 0
h = 0
for i in range(1000000): h = (h*31 + (i % 26) + 97) % MOD
s = h
ns = time.perf_counter_ns() - t0
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{ns}")
