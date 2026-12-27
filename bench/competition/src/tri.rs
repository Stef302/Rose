use std::time::Instant;
const MOD: i64 = 1000000007;
fn queens_rec(r: usize, n: usize, cols: &mut [bool], d1: &mut [bool], d2: &mut [bool]) -> i64 {
    if r == n { return 1; }
    let mut cpt = 0;
    for c in 0..n {
        if !cols[c] && !d1[r+c] && !d2[r-c+n-1] {
            cols[c] = true; d1[r+c] = true; d2[r-c+n-1] = true;
            cpt += queens_rec(r+1, n, cols, d1, d2);
            cols[c] = false; d1[r+c] = false; d2[r-c+n-1] = false;
        }
    }
    cpt
}
fn queens(n: usize) -> i64 {
    let mut cols = vec![false; n];
    let mut d1 = vec![false; 2*n];
    let mut d2 = vec![false; 2*n];
    queens_rec(0, n, &mut cols, &mut d1, &mut d2)
}
fn main() {
    let t0 = Instant::now();
    let mut result: i64 = 0;
    let mut a = Vec::with_capacity(100000);
    let mut x: i64 = 12345;
    for _ in 0..100000 {
        x = (x.wrapping_mul(1103515245).wrapping_add(12345)) & 0x7fff_ffff;
        a.push(x % MOD);
    }
    a.sort_unstable();
    for (i, v) in a.iter().enumerate() { result = (result + v * (i as i64 + 1)) % MOD; }
    let ns = t0.elapsed().as_nanos() as i64;
    println!("RESULT:{}\nINTERNAL_NS:{}", result, ns);
}
