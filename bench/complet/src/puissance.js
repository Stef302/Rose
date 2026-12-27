const t0 = process.hrtime.bigint();
// 2^50000 (BigInt natif Node)
const r = 1n << 50000n;
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${r}`);
console.log(`INTERNAL_NS:${ns}`);