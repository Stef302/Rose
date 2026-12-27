import time
n = 1_000_000
d = time.perf_counter_ns()
max_len = 0
max_start = 0
for i in range(1, n + 1):
    x = i
    length = 0
    while x != 1:
        x = x // 2 if x % 2 == 0 else 3 * x + 1
        length += 1
    if length > max_len:
        max_len = length
        max_start = i
f = time.perf_counter_ns()
print(f"RESULT:{max_start}")
print(f"INTERNAL_NS:{f-d}")