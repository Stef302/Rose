const t0 = process.hrtime.bigint();
const n = 10000;
const lines = new Array(n);
for (let i = 0; i < n; i++) lines[i] = `key_${(i * 7919) % n}=${i * i}`;
const re = /^key_[0-9]+=[0-9]+$/;
let matches = 0;
for (let i = 0; i < n; i++) {
    if (re.test(lines[i])) matches++;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${matches}`);
console.log(`INTERNAL_NS:${ns}`);