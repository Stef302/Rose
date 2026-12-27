const fs = require("fs");
const t0 = process.hrtime.bigint();
const data = fs.readFileSync(process.argv[2]);
fs.writeFileSync(process.argv[3], data);
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${data.length}`);
console.log(`INTERNAL_NS:${ns}`);