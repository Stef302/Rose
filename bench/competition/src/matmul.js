const MOD = 1000000007;
function queens(n) {
  const cols = new Array(n).fill(false), d1 = new Array(2*n).fill(false), d2 = new Array(2*n).fill(false);
  function rec(r) {
    if (r === n) return 1;
    let cpt = 0;
    for (let c = 0; c < n; c++) if (!cols[c] && !d1[r+c] && !d2[r-c+n-1]) {
      cols[c]=d1[r+c]=d2[r-c+n-1]=true;
      cpt += rec(r+1);
      cols[c]=d1[r+c]=d2[r-c+n-1]=false;
    }
    return cpt;
  }
  return rec(0);
}
const t0 = process.hrtime.bigint();
let s = 0;
    const n = 120;
    const B = Array.from({length:n}, (_, i) => Array.from({length:n}, (_, j) => (i*j)%89));
    for (let i = 0; i < n; i++) for (let j = 0; j < n; j++) {
        let v = 0; for (let k = 0; k < n; k++) v += ((i+k)%97)*B[k][j];
        s = (s + v) % MOD;
    }
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${s}`);
console.log(`INTERNAL_NS:${ns}`);
