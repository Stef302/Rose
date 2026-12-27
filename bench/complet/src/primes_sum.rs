use std::time::Instant;
fn main() {
    let n = 1_000_000usize;
    let mut sieve = vec![false; n + 1];
    let d = Instant::now();
    let mut i = 2usize;
    while i * i <= n {
        if !sieve[i] {
            let mut j = i * i;
            while j <= n {
                sieve[j] = true;
                j += i;
            }
        }
        i += 1;
    }
    let sum: u64 = (2..=n).filter(|&k| !sieve[k]).map(|k| k as u64).sum();
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{sum}");
    println!("INTERNAL_NS:{ns}");
}