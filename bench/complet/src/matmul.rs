use std::time::Instant;
const N: usize = 200;
fn main() {
    let mut a = vec![0.0f64; N*N];
    let mut b = vec![0.0f64; N*N];
    for i in 0..N*N {
        a[i] = (i % 100) as f64;
        b[i] = ((i*7) % 100) as f64;
    }
    let mut c = vec![0.0f64; N*N];
    let d = Instant::now();
    for i in 0..N {
        for j in 0..N {
            let mut s = 0.0f64;
            for k in 0..N {
                s += a[i*N+k] * b[k*N+j];
            }
            c[i*N+j] = s;
        }
    }
    let ns = d.elapsed().as_nanos();
    let sum: f64 = c.iter().sum();
    println!("RESULT:{:.0}", sum);
    println!("INTERNAL_NS:{ns}");
}