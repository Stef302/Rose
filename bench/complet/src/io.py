import sys
import time
in_path, out_path = sys.argv[1], sys.argv[2]
d = time.perf_counter_ns()
with open(in_path, "rb") as f:
    data = f.read()
with open(out_path, "wb") as f:
    f.write(data)
f = time.perf_counter_ns()
print(f"RESULT:{len(data)}")
print(f"INTERNAL_NS:{f-d}")