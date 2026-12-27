const t0 = process.hrtime.bigint();
// LCG déterministe (même graine que C/Rust/Python)
let s = 12345n;
const n = 1000000;
const arr = new Array(n);
for (let i = 0; i < n; i++) {
    s = (s * 6364136223846793005n + 1442695040888963407n) & 0xFFFFFFFFFFFFFFFFn;
    arr[i] = Number(s >> 11n);
}
arr.sort((a, b) => a - b);
const ns = Number(process.hrtime.bigint() - t0);
let sum = 0n;
for (let i = 0; i < n; i += 2) sum += BigInt(arr[i]);
console.log(`RESULT:${sum}`);
console.log(`INTERNAL_NS:${ns}`);