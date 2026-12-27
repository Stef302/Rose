const t0 = process.hrtime.bigint();
// 5000! par produit itératif (BigInt natif Node)
let r = 1n;
for (let n = 2n; n <= 5000n; n++) {
    r *= n;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${r}`);
console.log(`INTERNAL_NS:${ns}`);