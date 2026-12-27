import time
import re
n = 10_000
lines = [f"key_{(i * 7919) % n}={i*i}" for i in range(n)]
pat = re.compile(r"^key_[0-9]+=[0-9]+$")
d = time.perf_counter_ns()
matches = sum(1 for l in lines if pat.match(l))
f = time.perf_counter_ns()
print(f"RESULT:{matches}")
print(f"INTERNAL_NS:{f-d}")