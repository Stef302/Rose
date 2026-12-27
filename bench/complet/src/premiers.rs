use std::time::Instant;
fn main() {
    let n = 10_000_000usize;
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
    let count = sieve.iter().skip(2).filter(|&&x| !x).count();
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{count}");
    println!("INTERNAL_NS:{ns}");
}