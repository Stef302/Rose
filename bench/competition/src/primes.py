import time
MOD = 1000000007
t0 = time.perf_counter_ns()
s = 0
sv = bytearray([1])*(1000000+1)
sv[0:2] = b"\x00\x00"
for i in range(2, int(1000000**0.5)+1):
    if sv[i]: sv[i*i::i] = bytearray(len(sv[i*i::i]))
s = sum(sv)
ns = time.perf_counter_ns() - t0
print(f"RESULT:{s}")
print(f"INTERNAL_NS:{ns}")
