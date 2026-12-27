const t0 = process.hrtime.bigint();
// Somme 1/k, k=2..500 en rationnels (BigInt natif, PGCD Euclide)
function gcd(a, b) {
    while (b !== 0n) {
        const t = b;
        b = a % b;
        a = t;
    }
    return a;
}
let num = 1n;
let den = 2n;
for (let k = 3n; k <= 500n; k++) {
    const n2 = num * k + den;
    const d2 = den * k;
    const g = gcd(n2, d2);
    num = n2 / g;
    den = d2 / g;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${num}/${den}`);
console.log(`INTERNAL_NS:${ns}`);