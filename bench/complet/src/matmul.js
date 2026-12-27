const t0 = process.hrtime.bigint();
const N = 200;
const A = new Array(N), B = new Array(N), C = new Array(N);
for (let i = 0; i < N; i++) {
    A[i] = new Array(N); B[i] = new Array(N); C[i] = new Array(N);
    for (let j = 0; j < N; j++) {
        A[i][j] = (i*N+j) % 100;
        B[i][j] = ((i*N+j)*7) % 100;
        C[i][j] = 0;
    }
}
for (let i = 0; i < N; i++)
    for (let j = 0; j < N; j++) {
        let s = 0;
        for (let k = 0; k < N; k++) s += A[i][k] * B[k][j];
        C[i][j] = s;
    }
const ns = Number(process.hrtime.bigint() - t0);
let sum = 0;
for (let i = 0; i < N; i++) for (let j = 0; j < N; j++) sum += C[i][j];
console.log(`RESULT:${sum}`);
console.log(`INTERNAL_NS:${ns}`);