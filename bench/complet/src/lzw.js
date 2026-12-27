const t0 = process.hrtime.bigint();
const n = 100000;
const motif = "abcdefghijklmnopqrstuvwxyz";
const text = new Array(n);
for (let i = 0; i < n; i++) text[i] = motif[i % 26];
let compressed = 0;
let current = text[0];
for (let i = 1; i < n; i++) {
    const next = text[i];
    const combined = current + next;
    if (combined.length <= 4) {
        current = combined;
    } else {
        compressed++;
        current = next;
    }
}
compressed++;
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${compressed}`);
console.log(`INTERNAL_NS:${ns}`);