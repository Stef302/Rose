const t0 = process.hrtime.bigint();
let s = 12345n;
const n = 100000;
const a = new Array(n), b = new Array(n);
for (let i = 0; i < n; i++) {
    s = (s * 6364136223846793005n + 1442695040888963407n) & 0xFFFFFFFFFFFFFFFFn;
    a[i] = Number(s >> 11n);
}
s = 54321n;
for (let i = 0; i < n; i++) {
    s = (s * 6364136223846793005n + 1442695040888963407n) & 0xFFFFFFFFFFFFFFFFn;
    b[i] = Number(s >> 11n);
}
const c = a.concat(b);
c.sort((x, y) => x - y);
const ns = Number(process.hrtime.bigint() - t0);
let sum = 0n;
for (let i = 0; i < c.length; i += 2) sum += BigInt(c[i]);
console.log(`RESULT:${sum}`);
console.log(`INTERNAL_NS:${ns}`);