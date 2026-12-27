const t0 = process.hrtime.bigint();
const n = 10000;
const objs = new Array(n);
for (let i = 0; i < n; i++) {
    objs[i] = JSON.stringify({ id: i, name: `item_${i}`, value: i * i });
}
let pairs = 0;
for (let i = 0; i < n; i++) {
    pairs += (objs[i].match(/"/g) || []).length;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${pairs}`);
console.log(`INTERNAL_NS:${ns}`);