import time
def is_prime(n):
    if n < 2: return False
    if n == 2: return True
    if n % 2 == 0: return False
    j = 3
    while j*j <= n:
        if n % j == 0: return False
        j += 2
    return True
d = time.perf_counter_ns()
s = sum(k for k in range(2, 1_000_000) if is_prime(k))
f = time.perf_counter_ns()
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{f-d}")