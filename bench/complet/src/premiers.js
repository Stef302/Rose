const t0 = process.hrtime.bigint();
function isPrime(n) {
    if (n < 2n) return false;
    if (n === 2n) return true;
    if (n % 2n === 0n) return false;
    for (let j = 3n; j * j <= n; j += 2n) {
        if (n % j === 0n) return false;
    }
    return true;
}
let count = 0n;
for (let k = 2n; k < 10000000n; k++) {
    if (isPrime(k)) count++;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${count}`);
console.log(`INTERNAL_NS:${ns}`);