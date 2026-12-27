import time
n = 100_000
motif = "abcdefghijklmnopqrstuvwxyz"
text = [motif[i % 26] for i in range(n)]
d = time.perf_counter_ns()
compressed = 0
current = text[0]
for i in range(1, n):
    nxt = text[i]
    combined = current + nxt
    if len(combined) <= 4:
        current = combined
    else:
        compressed += 1
        current = nxt
compressed += 1
f = time.perf_counter_ns()
print(f"RESULT:{compressed}")
print(f"INTERNAL_NS:{f-d}")