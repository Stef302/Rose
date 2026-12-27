import time
import random
random.seed(12345)
n = 1_000_000
arr = [random.getrandbits(53) for _ in range(n)]
d = time.perf_counter_ns()
arr.sort()
f = time.perf_counter_ns()
s = sum(arr[::2])
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{f-d}")