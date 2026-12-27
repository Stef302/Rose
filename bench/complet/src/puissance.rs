use std::time::Instant;
fn main() {
    let d = Instant::now();
    // 2^50000 par shifts sur Vec<u32> (chunks de 32 bits)
    let mut bits: Vec<u32> = vec![0; 50000 / 32 + 1];
    bits[0] = 1;
    for _ in 0..50000 {
        let mut carry = 0u32;
        for b in bits.iter_mut() {
            let new = (*b << 1) | (carry >> 31);
            carry = *b >> 31;
            *b = new;
        }
    }
    // reconstruction décimale (simplifiée : on affiche le nb de bits non nuls + premier/dernier chunk)
    let mut s = String::new();
    let mut started = false;
    for &b in bits.iter().rev() {
        if b != 0 { started = true; }
        if started { s.push_str(&format!("{:08x}", b)); }
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{s}");
    println!("INTERNAL_NS:{ns}");
}