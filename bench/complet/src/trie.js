const t0 = process.hrtime.bigint();
const n = 100000;
const m = new Map();
for (let i = 0; i < n; i++) {
    const word = `mot_${String((i * 7919) % n).padStart(8, "0")}`;
    m.set(word, (m.get(word) || 0) + 1);
}
const count = m.size;
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${count}`);
console.log(`INTERNAL_NS:${ns}`);