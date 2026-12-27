const t0 = process.hrtime.bigint();
const n = 50000;
let s = "";
for (let i = 0; i < n; i++) {
    s += i.toString();
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${s.length}`);
console.log(`INTERNAL_NS:${ns}`);