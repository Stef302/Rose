import time
n = 1_000_000
d = time.perf_counter_ns()
stack = []
for i in range(n):
    stack.append(i)
s = 0
while stack:
    s += stack.pop()
f = time.perf_counter_ns()
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{f-d}")