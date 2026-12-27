use std::time::Instant;
use std::fs;
fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 3 {
        eprintln!("usage: {} <in> <out>", args[0]);
        std::process::exit(2);
    }
    let d = Instant::now();
    let data = fs::read(&args[1]).expect("read");
    fs::write(&args[2], &data).expect("write");
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{}", data.len());
    println!("INTERNAL_NS:{ns}");
}