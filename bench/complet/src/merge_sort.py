import time
import random
random.seed(12345)
n = 100_000
a = [random.getrandbits(53) for _ in range(n)]
random.seed(54321)
b = [random.getrandbits(53) for _ in range(n)]
c = a + b
d = time.perf_counter_ns()
c.sort()
f = time.perf_counter_ns()
s = sum(c[::2])
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{f-d}")