const t0 = process.hrtime.bigint();
let a = 0n, b = 1n;
const MOD = 1000000007n;
for (let i = 0; i < 10000000; i++) {
    const t = (a + b) % MOD;
    a = b;
    b = t;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${a}`);
console.log(`INTERNAL_NS:${ns}`);