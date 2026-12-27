import time
N = 200
A = [[float((i*N+j) % 100) for j in range(N)] for i in range(N)]
B = [[float(((i*N+j)*7) % 100) for j in range(N)] for i in range(N)]
d = time.perf_counter_ns()
C = [[sum(A[i][k]*B[k][j] for k in range(N)) for j in range(N)] for i in range(N)]
f = time.perf_counter_ns()
s = sum(sum(row) for row in C)
print(f"RESULT:{s:.0f}")
print(f"INTERNAL_NS:{f-d}")