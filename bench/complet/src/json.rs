use std::time::Instant;
fn main() {
    let n = 10_000usize;
    let mut objs: Vec<String> = Vec::with_capacity(n);
    for i in 0..n {
        objs.push(format!("{{\"id\":{},\"name\":\"item_{}\",\"value\":{}}}", i, i, i * i));
    }
    let d = Instant::now();
    let mut pairs = 0u64;
    for o in &objs {
        pairs += o.matches('"').count() as u64;
    }
    let total_len: usize = objs.iter().map(|s| s.len()).sum();
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{pairs}");
    println!("INTERNAL_NS:{ns}");
}