import time
n = 100_000
d = time.perf_counter_ns()
m = {}
for i in range(n):
    word = f"mot_{(i * 7919) % n:08}"
    m[word] = m.get(word, 0) + 1
count = len(m)
f = time.perf_counter_ns()
print(f"RESULT:{count}")
print(f"INTERNAL_NS:{f-d}")