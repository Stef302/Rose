use std::time::Instant;
fn main() {
    let d = Instant::now();
    // 5000! par produit itératif (bigint via u128 par chunks de 9 chiffres)
    let mut digits: Vec<u32> = vec![1];
    for n in 2..=5000u64 {
        let mut carry: u64 = 0;
        for dgt in digits.iter_mut() {
            let cur = *dgt as u64 * n + carry;
            *dgt = (cur % 1_000_000_000) as u32;
            carry = cur / 1_000_000_000;
        }
        while carry > 0 {
            digits.push((carry % 1_000_000_000) as u32);
            carry /= 1_000_000_000;
        }
    }
    // reconstruction de la chaîne (dernier chunk en tête)
    let mut s = String::new();
    s.push_str(&digits[digits.len()-1].to_string());
    for &dgt in digits[..digits.len()-1].iter().rev() {
        s.push_str(&format!("{:09}", dgt));
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{s}");
    println!("INTERNAL_NS:{ns}");
}