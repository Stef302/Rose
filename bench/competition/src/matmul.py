import time
MOD = 1000000007
t0 = time.perf_counter_ns()
s = 0
n = 120
B = [[(i*j) % 89 for j in range(n)] for i in range(n)]
A = [[(i+k) % 97 for k in range(n)] for i in range(n)]
for i in range(n):
    for j in range(n):
        v = sum(A[i][k]*B[k][j] for k in range(n))
        s = (s + v) % MOD
ns = time.perf_counter_ns() - t0
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{ns}")
