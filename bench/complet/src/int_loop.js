const t0 = process.hrtime.bigint();
let total = 0n;
for (let a = 1n; a <= 10000000n; a++) {
    total += a * a;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${total}`);
console.log(`INTERNAL_NS:${ns}`);