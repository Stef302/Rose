import time
import json
n = 10_000
objs = [json.dumps({"id": i, "name": f"item_{i}", "value": i*i}) for i in range(n)]
d = time.perf_counter_ns()
pairs = sum(o.count('"') for o in objs)
total_len = sum(len(o) for o in objs)
f = time.perf_counter_ns()
print(f"RESULT:{pairs}")
print(f"INTERNAL_NS:{f-d}")