import time
import random
random.seed(12345)
n = 1_000_000
arr = sorted(random.getrandbits(53) for _ in range(n))
d = time.perf_counter_ns()
found = 0
for q in range(1_000_000):
    target = (q * 2654435761) >> 12
    # recherche binaire manuelle
    lo, hi = 0, len(arr)
    while lo < hi:
        mid = (lo + hi) // 2
        if arr[mid] < target:
            lo = mid + 1
        else:
            hi = mid
    if lo < len(arr) and arr[lo] == target:
        found += 1
f = time.perf_counter_ns()
print(f"RESULT:{found}")
print(f"INTERNAL_NS:{f-d}")