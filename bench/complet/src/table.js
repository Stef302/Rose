const t0 = process.hrtime.bigint();
const n = 10000;
const m = new Map();
for (let i = 0; i < n; i++) m.set(i, BigInt(i) * BigInt(i));
let sum = 0n;
for (let i = 0; i < n; i++) sum += m.get(i);
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${sum}`);
console.log(`INTERNAL_NS:${ns}`);