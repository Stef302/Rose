const t0 = process.hrtime.bigint();
const n = 1000000;
let maxLen = 0;
let maxStart = 0;
for (let i = 1; i <= n; i++) {
    let x = BigInt(i);
    let len = 0;
    while (x !== 1n) {
        x = (x % 2n === 0n) ? x / 2n : 3n * x + 1n;
        len++;
    }
    if (len > maxLen) { maxLen = len; maxStart = i; }
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${maxStart}`);
console.log(`INTERNAL_NS:${ns}`);