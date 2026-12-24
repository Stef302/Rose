import time
MOD = 1000000007
t0 = time.perf_counter_ns()
s = 0
n = 12
c = [False]*n; d1 = [False]*(2*n-1); d2 = [False]*(2*n-1)
def rec(r):
    global s
    if r == n: s += 1; return
    for i in range(n):
        if not c[i] and not d1[r+i] and not d2[r-i+n-1]:
            c[i]=d1[r+i]=d2[r-i+n-1]=True
            rec(r+1)
            c[i]=d1[r+i]=d2[r-i+n-1]=False
rec(0)
ns = time.perf_counter_ns() - t0
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{ns}")
