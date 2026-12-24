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
    const a = new Array(100000); let x = 12345;
    for (let i = 0; i < 100000; i++) { x = (Math.imul(x, 1103515245) + 12345) & 0x7fffffff; a[i] = x % MOD; }
    a.sort((p,q)=>p-q);
    for (let i = 0; i < 100000; i++) s = (s + a[i]*(i+1)) % MOD;
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${s}`);
console.log(`INTERNAL_NS:${ns}`);
