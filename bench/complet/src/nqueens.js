const t0 = process.hrtime.bigint();
const N = 12;
const FULL = (1n << BigInt(N)) - 1n;
function countSolutions(row, cols, d1, d2) {
    if (row === N) return 1;
    let total = 0;
    let avail = ~(cols | d1 | d2) & FULL;
    while (avail !== 0n) {
        const p = avail & (-avail);
        avail ^= p;
        total += countSolutions(row + 1, cols | p, ((d1 | p) << 1n) & FULL, (d2 | p) >> 1n);
    }
    return total;
}
const r = countSolutions(0, 0n, 0n, 0n);
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${r}`);
console.log(`INTERNAL_NS:${ns}`);