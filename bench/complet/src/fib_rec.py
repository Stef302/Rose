import time
def fib(n):
    return n if n < 2 else fib(n-1) + fib(n-2)
d = time.perf_counter_ns()
r = fib(35)
f = time.perf_counter_ns()
print(f"RESULT:{r}")
print(f"INTERNAL_NS:{f-d}")