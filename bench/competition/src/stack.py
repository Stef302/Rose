import time
MOD = 1000000007
t0 = time.perf_counter_ns()
s = 0
st = list(range(1, 1000000+1))
while st: s = (s + st.pop()) % MOD
ns = time.perf_counter_ns() - t0
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{ns}")
