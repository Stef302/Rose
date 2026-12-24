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
    const sv = new Uint8Array(1000000+1).fill(1); sv[0]=0; sv[1]=0;
    for (let i = 2; i*i <= 1000000; i++) if (sv[i]) for (let j = i*i; j <= 1000000; j += i) sv[j] = 0;
    for (let i = 2; i <= 1000000; i++) s += sv[i];
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${s}`);
console.log(`INTERNAL_NS:${ns}`);
