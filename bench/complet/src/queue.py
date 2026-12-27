import time
from collections import deque
n = 1_000_000
d = time.perf_counter_ns()
q = deque()
for i in range(n):
    q.append(i)
s = 0
while q:
    s += q.popleft()
f = time.perf_counter_ns()
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{f-d}")