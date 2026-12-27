const t0 = process.hrtime.bigint();
const n = 1000000;
// File via shift (coûteux en JS, mais déterministe)
const q = new Array(n);
for (let i = 0; i < n; i++) q[i] = i;
let sum = 0n;
let head = 0;
while (head < q.length) {
    sum += BigInt(q[head]);
    head++;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${sum}`);
console.log(`INTERNAL_NS:${ns}`);