use std::time::Instant;
fn main() {
    let n = 50_000usize;
    let mut s = String::new();
    let d = Instant::now();
    for i in 0..n {
        s.push_str(&i.to_string());
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{}", s.len());
    println!("INTERNAL_NS:{ns}");
}