use std::time::Instant;
fn main() {
    let n = 1_000_000u64;
    let d = Instant::now();
    let mut max_len = 0u64;
    let mut max_start = 0u64;
    for i in 1..=n {
        let mut x = i;
        let mut len = 0u64;
        while x != 1 {
            x = if x % 2 == 0 { x / 2 } else { 3 * x + 1 };
            len += 1;
        }
        if len > max_len { max_len = len; max_start = i; }
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{max_start}");
    println!("INTERNAL_NS:{ns}");
}