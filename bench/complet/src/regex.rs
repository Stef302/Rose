use std::time::Instant;
fn main() {
    let n = 10_000usize;
    let mut lines: Vec<String> = Vec::with_capacity(n);
    for i in 0..n {
        lines.push(format!("key_{}={}", (i * 7919) % n, i * i));
    }
    let d = Instant::now();
    let mut matches = 0u64;
    for l in &lines {
        // regex simple : commence par "key_" et contient "="
        if l.starts_with("key_") && l.contains('=') {
            matches += 1;
        }
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{matches}");
    println!("INTERNAL_NS:{ns}");
}