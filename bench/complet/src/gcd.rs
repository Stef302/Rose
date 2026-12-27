use std::time::Instant;
fn gcd(mut a: u64, mut b: u64) -> u64 {
    while b != 0 {
        let t = b;
        b = a % b;
        a = t;
    }
    a
}
fn main() {
    let ga: Vec<u64> = (0..200).map(|i| (i % 10) as u64).collect();
    let gb: Vec<u64> = (0..200).map(|i| ((i * 7) % 10) as u64).collect();
    let d = Instant::now();
    // PGCD de deux grands entiers via Stein (binary gcd) sur chunks
    let mut a = 0u128;
    let mut b = 0u128;
    for &x in &ga { a = a * 10 + x as u128; }
    for &x in &gb { b = b * 10 + x as u128; }
    // Stein sur u128
    let mut x = a;
    let mut y = b;
    while y != 0 {
        if x & 1 == 0 && y & 1 == 0 {
            x >>= 1; y >>= 1;
        } else if x & 1 == 0 {
            x >>= 1;
        } else if y & 1 == 0 {
            y >>= 1;
        } else if x > y {
            x = (x - y) / 2;
        } else {
            y = (y - x) / 2;
        }
    }
    let g = x;
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{g}");
    println!("INTERNAL_NS:{ns}");
}