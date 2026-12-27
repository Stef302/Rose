use std::time::Instant;
fn main() {
    let d = Instant::now();
    // Somme 1/k, k=2..500 en rationnels (numérateur/dénominateur via PGCD)
    fn gcd(a: u128, b: u128) -> u128 {
        let (mut x, mut y) = (a, b);
        while y != 0 {
            let t = y;
            y = x % y;
            x = t;
        }
        x
    }
    let mut num: u128 = 1;
    let mut den: u128 = 2;
    for k in 3..=500u128 {
        // num/den + 1/k = (num*k + den) / (den*k)
        let n2 = num * k + den;
        let d2 = den * k;
        let g = gcd(n2, d2);
        num = n2 / g;
        den = d2 / g;
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{num}/{den}");
    println!("INTERNAL_NS:{ns}");
}