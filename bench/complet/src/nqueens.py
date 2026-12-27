import time
N = 12
def count_solutions(row, cols, d1, d2):
    if row == N:
        return 1
    total = 0
    avail = ~(cols | d1 | d2) & ((1 << N) - 1)
    while avail:
        p = avail & (-avail)
        avail ^= p
        total += count_solutions(row + 1, cols | p, ((d1 | p) << 1) & ((1 << N) - 1), (d2 | p) >> 1)
    return total
d = time.perf_counter_ns()
r = count_solutions(0, 0, 0, 0)
f = time.perf_counter_ns()
print(f"RESULT:{r}")
print(f"INTERNAL_NS:{f-d}")