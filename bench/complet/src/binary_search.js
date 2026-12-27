const t0 = process.hrtime.bigint();
// LCG déterministe
let s = 12345n;
const n = 1000000;
const arr = new Array(n);
for (let i = 0; i < n; i++) {
    s = (s * 6364136223846793005n + 1442695040888963407n) & 0xFFFFFFFFFFFFFFFFn;
    arr[i] = Number(s >> 11n);
}
arr.sort((a, b) => a - b);
let found = 0;
for (let q = 0; q < 1000000; q++) {
    const target = Number((BigInt(q) * 2654435761n) >> 12n);
    // recherche binaire
    let lo = 0, hi = n;
    while (lo < hi) {
        const mid = (lo + hi) >> 1;
        if (arr[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    if (lo < n && arr[lo] === target) found++;
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${found}`);
console.log(`INTERNAL_NS:${ns}`);