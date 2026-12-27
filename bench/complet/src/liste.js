const t0 = process.hrtime.bigint();
const n = 200000;
const arr = new Array(n);
for (let i = 0; i < n; i++) arr[i] = i + 1;
let sum = 0n;
for (let i = 0; i < n; i++) sum += BigInt(arr[i]);
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${sum}`);
console.log(`INTERNAL_NS:${ns}`);