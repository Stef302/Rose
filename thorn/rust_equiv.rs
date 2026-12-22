// thorn/rust_equiv.rs — équivalent Rust du banc de vérification de certificats.
// Licence MIT (dépôt Rose). Compile sans crate externe : rustc -O rust_equiv.rs.
// Charge comparable à thorn/bench_certificats.rose :
//   200 itérations × (rationnel exact + linéaire symbolique exact) = 400 opérations.
// Dépendance : std uniquement. Sans GMP, sans crate num-bigint.
// Les nombres sont ici des entiers machine i128 (équivalent du certificat rationnel
// et linéaire de Rose pour cette charge limitée) ; le grand entier BigInt de Rose
// n'est pas équivalent ici et est signalé "non équivalent" dans le TSV.

use std::collections::HashMap;
use std::ops::Add;

#[derive(Copy, Clone, Debug, PartialEq, Eq)]
struct Rat { p: i128, q: i128 }

fn gcd(mut a: i128, mut b: i128) -> i128 {
    if a < 0 { a = -a; }
    if b < 0 { b = -b; }
    while b != 0 {
        let r = a % b;
        a = b;
        b = r;
    }
    a
}

fn rat(p: i128, q: i128) -> Rat {
    assert!(q != 0, "dénominateur zéro");
    let mut p = p;
    let mut q = q;
    if q < 0 { p = -p; q = -q; }
    let g = gcd(p, q);
    if g == 0 { return Rat { p: 0, q: 1 }; }
    Rat { p: p / g, q: q / g }
}

impl Add for Rat {
    type Output = Rat;
    fn add(self, other: Rat) -> Rat {
        let num = self.p * other.q + other.p * self.q;
        let den = self.q * other.q;
        rat(num, den)
    }
}

fn check_rationnel(ops: &[Rat], claimed: Rat) -> bool {
    let mut s = rat(0, 1);
    for op in ops {
        s = s + *op;
    }
    s == claimed
}

fn normalize(terms: &[(String, i128, i128)]) -> HashMap<String, Rat> {
    let mut coeffs: HashMap<String, Rat> = HashMap::new();
    for (var, p, q) in terms {
        let key = if var.is_empty() { "__const__".to_string() } else { var.clone() };
        let c = rat(*p, *q);
        let cur = *coeffs.get(&key).unwrap_or(&rat(0, 1));
        coeffs.insert(key, cur + c);
    }
    coeffs
}

fn norm_egal(av: &[(String, i128, i128)], ap: &[(String, i128, i128)]) -> bool {
    let m1 = normalize(av);
    let m2 = normalize(ap);
    let mut keys: Vec<String> = Vec::new();
    for k in m1.keys() { keys.push(k.clone()); }
    for k in m2.keys() { if !keys.contains(k) { keys.push(k.clone()); } }
    for k in keys {
        let c1 = *m1.get(&k).unwrap_or(&rat(0, 1));
        let c2 = *m2.get(&k).unwrap_or(&rat(0, 1));
        if c1 != c2 { return false; }
    }
    true
}

fn main() {
    let ops = vec![rat(1, 3), rat(1, 3), rat(1, 3)];
    let claim = rat(1, 1);

    let av = vec![
        ("x".to_string(), 3, 1),
        ("y".to_string(), 2, 1),
        ("x".to_string(), -1, 1),
    ];
    let ap = vec![
        ("x".to_string(), 2, 1),
        ("y".to_string(), 2, 1),
    ];

    let n = 200;
    let mut r: i64 = 0;
    let mut e: i64 = 0;
    let mut operations: i64 = 0;
    for _ in 0..n {
        let ok_rat = check_rationnel(&ops, claim);
        let ok_sym = norm_egal(&av, &ap);
        operations += 2;
        if ok_rat { r += 1; } else { e += 1; }
        if ok_sym { r += 1; } else { e += 1; }
    }
    println!("OPERATIONS={}", operations);
    println!("REUSSIS={}", r);
    println!("ECHOUES={}", e);
    println!("RESULTAT: {}", if e == 0 { "OK" } else { "ECHEC" });
}
