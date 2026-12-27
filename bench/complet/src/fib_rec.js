const t0 = process.hrtime.bigint();
function fib(n) {
    if (n < 2n) return n;
    return fib(n - 1n) + fib(n - 2n);
}
const r = fib(35n);
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${r}`);
console.log(`INTERNAL_NS:${ns}`);