const t0 = process.hrtime.bigint();
const n = 1000000;
const stack = new Array(n);
for (let i = 0; i < n; i++) stack[i] = i;
let sum = 0n;
while (stack.length > 0) {
    sum += BigInt(stack.pop());
}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${sum}`);
console.log(`INTERNAL_NS:${ns}`);