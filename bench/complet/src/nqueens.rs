use std::time::Instant;
const N: u32 = 12;
fn count_solutions(row: u32, cols: u64, d1: u64, d2: u64) -> u32 {
    if row == N { return 1; }
    let mut total = 0;
    let mut avail = !(cols | d1 | d2) & ((1u64 << N) - 1);
    while avail != 0 {
        let p = avail & avail.wrapping_neg();
        avail ^= p;
        total += count_solutions(row + 1, cols | p, ((d1 | p) << 1) & ((1u64 << N) - 1), (d2 | p) >> 1);
    }
    total
}
fn main() {
    let d = Instant::now();
    let r = count_solutions(0, 0, 0, 0);
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{r}");
    println!("INTERNAL_NS:{ns}");
}