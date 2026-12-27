const t0 = process.hrtime.bigint();
// PGCD de deux grands entiers (BigInt natif Node)
const ga = "1234567890".repeat(200);
const gb = "9876543210".repeat(200);
let a = BigInt(ga);
let b = BigInt(gb);
// Euclide
while (b !== 0n) {
    const t = b;
    b = a % b;
    a = t;
}
const g = a;
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${g}`);
console.log(`INTERNAL_NS:${ns}`);