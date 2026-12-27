use std::time::Instant;
fn main() {
    let n = 100_000usize;
    let motif = b"abcdefghijklmnopqrstuvwxyz";
    let text: Vec<u8> = (0..n).map(|i| motif[i % 26]).collect();
    let d = Instant::now();
    let mut compressed = 0u64;
    let mut current = String::new();
    current.push(text[0] as char);
    for i in 1..n {
        let next = (text[i] as char).to_string();
        let combined = format!("{}{}", current, next);
        if combined.len() <= 4 {
            current = combined;
        } else {
            compressed += 1;
            current = next;
        }
    }
    compressed += 1;
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{compressed}");
    println!("INTERNAL_NS:{ns}");
}