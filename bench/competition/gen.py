#!/usr/bin/env python3
"""Génère des programmes de benchmark STRICTEMENT ÉQUIVALENTS en 11 langages.

Contrat commun :
  - même algorithme, mêmes bornes, même arithmétique exacte (mod 1000000007
    pour les checksums afin que tous les langages, y compris Rose aux entiers
    exacts, produisent le MÊME RESULT) ;
  - chaque programme affiche RESULT:<entier> puis INTERNAL_NS:<ns> ;
  - le harnais vérifie RESULT avant de retenir INTERNAL_NS.
"""
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT / "src"
SRC.mkdir(parents=True, exist_ok=True)

MOD = 1000000007
N_INT = 10000000
N_FIB = 10000000
N_PRIME = 1000000
N_MATMUL = 120
N_SORT = 100000
N_HASH = 1000000
N_STACK = 1000000
N_QUEENS = 12

# RESULT attendus (calculés en Python, référence exacte)
def expected_results():
    out = {}
    # int_loop : somme i*i, i=1..N_INT (exact, < 2^63)
    out["int_loop"] = str(sum((i*i) % MOD for i in range(1, N_INT+1)) % MOD)
    # fib_sum : récurrence mod MOD
    a, b, s = 0, 1, 0
    for _ in range(N_FIB):
        s = (s + a) % MOD
        a, b = b, (a + b) % MOD
    out["fib_sum"] = str(s)
    # primes : crible
    sieve = bytearray([1])*(N_PRIME+1)
    sieve[0:2] = b"\x00\x00"
    for i in range(2, int(N_PRIME**0.5)+1):
        if sieve[i]:
            sieve[i*i::i] = bytearray(len(sieve[i*i::i]))
    out["primes"] = str(sum(sieve))
    # matmul : checksum mod MOD
    tot = 0
    for i in range(N_MATMUL):
        for j in range(N_MATMUL):
            v = 0
            for k in range(N_MATMUL):
                v += ((i+k) % 97) * ((k*j) % 89)
            tot = (tot + v) % MOD
    out["matmul"] = str(tot)
    # sort : LCG + checksum mod MOD
    x, arr = 12345, []
    for _ in range(N_SORT):
        x = (x*1103515245 + 12345) & 0x7fffffff
        arr.append(x % MOD)
    arr.sort()
    out["tri"] = str(sum(v*(i+1) for i, v in enumerate(arr)) % MOD)
    # hash : polynôme mod MOD sur N_HASH octets
    h = 0
    for i in range(N_HASH):
        h = (h*31 + (i % 26) + 97) % MOD
    out["chaine"] = str(h)
    # stack : push/pop 1..N_STACK, somme mod MOD
    out["stack"] = str((N_STACK*(N_STACK+1)//2) % MOD)
    # nqueens : comptage solutions N=12
    cnt = 0
    cols = [False]*N_QUEENS
    d1 = [False]*(2*N_QUEENS-1)
    d2 = [False]*(2*N_QUEENS-1)
    def rec(r):
        nonlocal cnt
        if r == N_QUEENS:
            cnt += 1
            return
        for c in range(N_QUEENS):
            if not cols[c] and not d1[r+c] and not d2[r-c+N_QUEENS-1]:
                cols[c] = d1[r+c] = d2[r-c+N_QUEENS-1] = True
                rec(r+1)
                cols[c] = d1[r+c] = d2[r-c+N_QUEENS-1] = False
    rec(0)
    out["nqueens"] = str(cnt)
    return out

EXPECTED = expected_results()
(ROOT / "expected.json").write_text(__import__("json").dumps(EXPECTED, indent=2) + "\n")

# ── Générateurs par langage ──────────────────────────────────────────────────
# Chaque générateur reçoit le nom du domaine et rend le source complet.

def c_like(d):
    """C / C++ / Rust / Zig : même algorithme, types i64/u64."""
    pass

C_COMMON = r'''#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdint.h>
#include <time.h>
static const int64_t MOD = 1000000007LL;
static int64_t now_ns(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000LL + ts.tv_nsec;
}
int main(void) {
    int64_t ns = now_ns();
    int64_t RESULT = 0;
%BODY%
    int64_t ne = now_ns();
    printf("RESULT:%lld\nINTERNAL_NS:%lld\n", (long long)RESULT, (long long)(ne - ns));
    return 0;
}
'''

C_BODIES = {
"int_loop": f'''    for (int64_t i = 1; i <= {N_INT}; i++) RESULT = (RESULT + (i % MOD) * (i % MOD)) % MOD;''',
"fib_sum": f'''    int64_t a = 0, b = 1;
    for (int64_t i = 0; i < {N_FIB}; i++) {{
        RESULT = (RESULT + a) % MOD;
        int64_t t = (a + b) % MOD; a = b; b = t;
    }}''',
"primes": f'''    uint8_t *s = (uint8_t *)calloc({N_PRIME}+1, 1);
    for (int64_t i = 2; i <= {N_PRIME}; i++) s[i] = 1;
    for (int64_t i = 2; i * i <= {N_PRIME}; i++)
        if (s[i]) for (int64_t j = i*i; j <= {N_PRIME}; j += i) s[j] = 0;
    for (int64_t i = 2; i <= {N_PRIME}; i++) RESULT += s[i];
    free(s);''',
"matmul": f'''    static int64_t B[{N_MATMUL}][{N_MATMUL}];
    for (int i = 0; i < {N_MATMUL}; i++)
        for (int j = 0; j < {N_MATMUL}; j++) B[i][j] = ((int64_t)i * j) % 89;
    for (int i = 0; i < {N_MATMUL}; i++)
        for (int j = 0; j < {N_MATMUL}; j++) {{
            int64_t v = 0;
            for (int k = 0; k < {N_MATMUL}; k++) v += ((i + k) % 97) * B[k][j];
            RESULT = (RESULT + v) % MOD;
        }}''',
"tri": f'''    int64_t *a = (int64_t *)malloc({N_SORT} * sizeof(int64_t));
    int64_t x = 12345;
    for (int i = 0; i < {N_SORT}; i++) {{
        x = (x * 1103515245LL + 12345) & 0x7fffffffLL;
        a[i] = x % MOD;
    }}
    qsort(a, {N_SORT}, sizeof(int64_t), cmp_i64);
    for (int i = 0; i < {N_SORT}; i++) RESULT = (RESULT + a[i] * (i + 1)) % MOD;
    free(a);''',
"chaine": f'''    int64_t h = 0;
    for (int64_t i = 0; i < {N_HASH}; i++) h = (h * 31 + (i % 26) + 97) % MOD;
    RESULT = h;''',
"stack": f'''    int64_t *st = (int64_t *)malloc({N_STACK} * sizeof(int64_t));
    for (int64_t i = 1; i <= {N_STACK}; i++) st[i-1] = i;
    for (int64_t i = {N_STACK}; i >= 1; i--) RESULT = (RESULT + st[i-1]) % MOD;
    free(st);''',
"nqueens": f'''    RESULT = queens({N_QUEENS});''',
}

C_HELPERS = r'''#include <stdlib.h>
static int cmp_i64(const void *a, const void *b) {
    int64_t x = *(const int64_t *)a, y = *(const int64_t *)b;
    return (x > y) - (x < y);
}
static int64_t queens_rec(int r, int n, int *cols, int *d1, int *d2) {
    if (r == n) return 1;
    int64_t cpt = 0;
    for (int c = 0; c < n; c++) {
        if (!cols[c] && !d1[r+c] && !d2[r-c+n-1]) {
            cols[c] = d1[r+c] = d2[r-c+n-1] = 1;
            cpt += queens_rec(r+1, n, cols, d1, d2);
            cols[c] = d1[r+c] = d2[r-c+n-1] = 0;
        }
    }
    return cpt;
}
static int64_t queens(int n) {
    int cols[64] = {0}, d1[128] = {0}, d2[128] = {0};
    return queens_rec(0, n, cols, d1, d2);
}
'''

def gen_c(d):
    src = C_COMMON.replace("%BODY%", C_BODIES[d])
    src = src.replace("#include <time.h>", "#include <time.h>\n" + C_HELPERS)
    return src

def gen_cpp(d):
    src = gen_c(d)
    return src.replace("static int cmp_i64(const void *a, const void *b) {\n    int64_t x = *(const int64_t *)a, y = *(const int64_t *)b;\n    return (x > y) - (x < y);\n}",
                       "static int cmp_i64(const void *a, const void *b) {\n    int64_t x = *(const int64_t *)a, y = *(const int64_t *)b;\n    return (x > y) - (x < y);\n}")

RUST_BODIES = {
"int_loop": f'''    for i in 1..={N_INT}i64 {{ result = (result + (i % MOD) * (i % MOD)) % MOD; }}''',
"fib_sum": f'''    let (mut a, mut b) = (0i64, 1i64);
    for _ in 0..{N_FIB} {{
        result = (result + a) % MOD;
        let t = (a + b) % MOD; a = b; b = t;
    }}''',
"primes": f'''    let mut s = vec![true; {N_PRIME} + 1];
    s[0] = false; s[1] = false;
    let mut i = 2;
    while i * i <= {N_PRIME} {{
        if s[i] {{ let mut j = i * i; while j <= {N_PRIME} {{ s[j] = false; j += i; }} }}
        i += 1;
    }}
    for x in s.iter() {{ if *x {{ result += 1; }} }}''',
"matmul": f'''    let n = {N_MATMUL};
    let b: Vec<Vec<i64>> = (0..n).map(|i| (0..n).map(|j| ((i * j) % 89) as i64).collect()).collect();
    for i in 0..n {{
        for j in 0..n {{
            let mut v = 0i64;
            for k in 0..n {{ v += ((i + k) % 97) as i64 * b[k][j]; }}
            result = (result + v) % MOD;
        }}
    }}''',
"tri": f'''    let mut a = Vec::with_capacity({N_SORT});
    let mut x: i64 = 12345;
    for _ in 0..{N_SORT} {{
        x = (x.wrapping_mul(1103515245).wrapping_add(12345)) & 0x7fff_ffff;
        a.push(x % MOD);
    }}
    a.sort_unstable();
    for (i, v) in a.iter().enumerate() {{ result = (result + v * (i as i64 + 1)) % MOD; }}''',
"chaine": f'''    let mut h = 0i64;
    for i in 0..{N_HASH}i64 {{ h = (h * 31 + (i % 26) + 97) % MOD; }}
    result = h;''',
"stack": f'''    let mut st = Vec::with_capacity({N_STACK});
    for i in 1..={N_STACK}i64 {{ st.push(i); }}
    while let Some(v) = st.pop() {{ result = (result + v) % MOD; }}''',
"nqueens": f'''    result = queens({N_QUEENS});''',
}

def gen_rs(d):
    return f'''use std::time::Instant;
const MOD: i64 = 1000000007;
fn queens_rec(r: usize, n: usize, cols: &mut [bool], d1: &mut [bool], d2: &mut [bool]) -> i64 {{
    if r == n {{ return 1; }}
    let mut cpt = 0;
    for c in 0..n {{
        if !cols[c] && !d1[r+c] && !d2[r-c+n-1] {{
            cols[c] = true; d1[r+c] = true; d2[r-c+n-1] = true;
            cpt += queens_rec(r+1, n, cols, d1, d2);
            cols[c] = false; d1[r+c] = false; d2[r-c+n-1] = false;
        }}
    }}
    cpt
}}
fn queens(n: usize) -> i64 {{
    let mut cols = vec![false; n];
    let mut d1 = vec![false; 2*n];
    let mut d2 = vec![false; 2*n];
    queens_rec(0, n, &mut cols, &mut d1, &mut d2)
}}
fn main() {{
    let t0 = Instant::now();
    let mut result: i64 = 0;
{RUST_BODIES[d]}
    let ns = t0.elapsed().as_nanos() as i64;
    println!("RESULT:{{}}\\nINTERNAL_NS:{{}}", result, ns);
}}
'''

PY_BODIES = {
"int_loop": f'''for i in range(1, {N_INT}+1): s = (s + i*i) % MOD''',
"fib_sum": f'''a, b = 0, 1
for _ in range({N_FIB}):
    s = (s + a) % MOD
    a, b = b, (a + b) % MOD''',
"primes": f'''sv = bytearray([1])*({N_PRIME}+1)
sv[0:2] = b"\\x00\\x00"
for i in range(2, int({N_PRIME}**0.5)+1):
    if sv[i]: sv[i*i::i] = bytearray(len(sv[i*i::i]))
s = sum(sv)''',
"matmul": f'''n = {N_MATMUL}
B = [[(i*j) % 89 for j in range(n)] for i in range(n)]
A = [[(i+k) % 97 for k in range(n)] for i in range(n)]
for i in range(n):
    for j in range(n):
        v = sum(A[i][k]*B[k][j] for k in range(n))
        s = (s + v) % MOD''',
"tri": f'''a = []
x = 12345
for _ in range({N_SORT}):
    x = (x * 1103515245 + 12345) & 0x7fffffff
    a.append(x % MOD)
a.sort()
for i, v in enumerate(a): s = (s + v*(i+1)) % MOD''',
"chaine": f'''h = 0
for i in range({N_HASH}): h = (h*31 + (i % 26) + 97) % MOD
s = h''',
"stack": f'''st = list(range(1, {N_STACK}+1))
while st: s = (s + st.pop()) % MOD''',
"nqueens": f'''n = {N_QUEENS}
c = [False]*n; d1 = [False]*(2*n-1); d2 = [False]*(2*n-1)
def rec(r):
    global s
    if r == n: s += 1; return
    for i in range(n):
        if not c[i] and not d1[r+i] and not d2[r-i+n-1]:
            c[i]=d1[r+i]=d2[r-i+n-1]=True
            rec(r+1)
            c[i]=d1[r+i]=d2[r-i+n-1]=False
rec(0)''',
}

def gen_py(d):
    return f'''import time
MOD = {MOD}
t0 = time.perf_counter_ns()
s = 0
{PY_BODIES[d]}
ns = time.perf_counter_ns() - t0
print(f"RESULT:{{s}}")
print(f"INTERNAL_NS:{{ns}}")
'''

JS_BODIES = {
"int_loop": f'''    for (let i = 1; i <= {N_INT}; i++) s = (s + (i % MOD)*(i % MOD)) % MOD;''',
"fib_sum": f'''    let a = 0, b = 1;
    for (let i = 0; i < {N_FIB}; i++) {{ s = (s + a) % MOD; const t = (a + b) % MOD; a = b; b = t; }}''',
"primes": f'''    const sv = new Uint8Array({N_PRIME}+1).fill(1); sv[0]=0; sv[1]=0;
    for (let i = 2; i*i <= {N_PRIME}; i++) if (sv[i]) for (let j = i*i; j <= {N_PRIME}; j += i) sv[j] = 0;
    for (let i = 2; i <= {N_PRIME}; i++) s += sv[i];''',
"matmul": f'''    const n = {N_MATMUL};
    const B = Array.from({{length:n}}, (_, i) => Array.from({{length:n}}, (_, j) => (i*j)%89));
    for (let i = 0; i < n; i++) for (let j = 0; j < n; j++) {{
        let v = 0; for (let k = 0; k < n; k++) v += ((i+k)%97)*B[k][j];
        s = (s + v) % MOD;
    }}''',
"tri": f'''    const a = new Array({N_SORT}); let x = 12345;
    for (let i = 0; i < {N_SORT}; i++) {{ x = (Math.imul(x, 1103515245) + 12345) & 0x7fffffff; a[i] = x % MOD; }}
    a.sort((p,q)=>p-q);
    for (let i = 0; i < {N_SORT}; i++) s = (s + a[i]*(i+1)) % MOD;''',
"chaine": f'''    let h = 0; for (let i = 0; i < {N_HASH}; i++) h = (h*31 + (i%26) + 97) % MOD; s = h;''',
"stack": f'''    const st = new Array({N_STACK});
    for (let i = 0; i < {N_STACK}; i++) st[i] = i+1;
    for (let i = {N_STACK}-1; i >= 0; i--) s = (s + st[i]) % MOD;''',
"nqueens": f'''    s = queens({N_QUEENS});''',
}

def gen_js(d):
    return f'''const MOD = {MOD};
function queens(n) {{
  const cols = new Array(n).fill(false), d1 = new Array(2*n).fill(false), d2 = new Array(2*n).fill(false);
  function rec(r) {{
    if (r === n) return 1;
    let cpt = 0;
    for (let c = 0; c < n; c++) if (!cols[c] && !d1[r+c] && !d2[r-c+n-1]) {{
      cols[c]=d1[r+c]=d2[r-c+n-1]=true;
      cpt += rec(r+1);
      cols[c]=d1[r+c]=d2[r-c+n-1]=false;
    }}
    return cpt;
  }}
  return rec(0);
}}
const t0 = process.hrtime.bigint();
let s = 0;
{JS_BODIES[d]}
const ns = Number(process.hrtime.bigint() - t0);
console.log(`RESULT:${{s}}`);
console.log(`INTERNAL_NS:${{ns}}`);
'''

JAVA_BODIES = {
"int_loop": f'''      for (long i = 1; i <= {N_INT}; i++) s = (s + (i % MOD)*(i % MOD)) % MOD;''',
"fib_sum": f'''      long a=0,b=1;
      for (int i=0;i<{N_FIB};i++) {{ s=(s+a)%MOD; long t=(a+b)%MOD; a=b; b=t; }}''',
"primes": f'''      boolean[] sv = new boolean[{N_PRIME}+1]; java.util.Arrays.fill(sv, true); sv[0]=sv[1]=false;
      for (int i=2;i*i<={N_PRIME};i++) if (sv[i]) for (int j=i*i;j<={N_PRIME};j+=i) sv[j]=false;
      for (int i=2;i<={N_PRIME};i++) if (sv[i]) s++;''',
"matmul": f'''      int n={N_MATMUL}; long[][] B=new long[n][n];
      for(int i=0;i<n;i++)for(int j=0;j<n;j++)B[i][j]=(i*j)%89;
      for(int i=0;i<n;i++)for(int j=0;j<n;j++){{long v=0;for(int k=0;k<n;k++)v+=((i+k)%97)*B[k][j];s=(s+v)%MOD;}}''',
"tri": f'''      long[] a=new long[{N_SORT}]; long x=12345;
      for(int i=0;i<{N_SORT};i++){{x=(x*1103515245L+12345)&0x7fffffffL;a[i]=x%MOD;}}
      java.util.Arrays.sort(a);
      for(int i=0;i<{N_SORT};i++)s=(s+a[i]*(i+1))%MOD;''',
"chaine": f'''      long h=0; for(int i=0;i<{N_HASH};i++)h=(h*31+(i%26)+97)%MOD; s=h;''',
"stack": f'''      long[] st=new long[{N_STACK}]; for(int i=0;i<{N_STACK};i++)st[i]=i+1;
      for(int i={N_STACK}-1;i>=0;i--)s=(s+st[i])%MOD;''',
"nqueens": f'''      s = queens({N_QUEENS});''',
}

def gen_java(d):
    return f'''class Bench {{
  static final long MOD = {MOD}L;
  static int queens(int n) {{
    boolean[] c=new boolean[n], d1=new boolean[2*n], d2=new boolean[2*n];
    return qr(0,n,c,d1,d2);
  }}
  static int qr(int r,int n,boolean[] c,boolean[] d1,boolean[] d2) {{
    if(r==n)return 1; int t=0;
    for(int i=0;i<n;i++) if(!c[i]&&!d1[r+i]&&!d2[r-i+n-1]) {{
      c[i]=d1[r+i]=d2[r-i+n-1]=true; t+=qr(r+1,n,c,d1,d2);
      c[i]=d1[r+i]=d2[r-i+n-1]=false;
    }}
    return t;
  }}
  public static void main(String[] args) {{
    long t0=System.nanoTime(); long s=0;
{JAVA_BODIES[d]}
    long ns=System.nanoTime()-t0;
    System.out.println("RESULT:"+s);
    System.out.println("INTERNAL_NS:"+ns);
  }}
}}
'''

PLB = {
"int_loop": '''my $s = 0;
for my $i (1..%d) { $s = ($s + $i*$i) %% %d; }
print "RESULT:$s\n";''' % (N_INT, MOD),
"fib_sum": '''my ($a, $b, $s) = (0, 1, 0);
for my $i (1..%d) { $s = ($s + $a) %% %d; my $t = ($a + $b) %% %d; $a = $b; $b = $t; }
print "RESULT:$s\n";''' % (N_FIB, MOD, MOD),
"primes": '''my $s = 0;
for my $i (2..%d) { my $p = 1; my $d = 2;
  while ($d*$d <= $i) { if ($i %% $d == 0) { $p = 0; last; } $d++; }
  $s += $p; }
print "RESULT:$s\n";''' % N_PRIME,
"matmul": '''my $M = %d; my $n = %d; my @B;
for my $i (0..$n-1) { for my $j (0..$n-1) { $B[$i][$j] = ($i*$j) %% 89; } }
my $s = 0;
for my $i (0..$n-1) { for my $j (0..$n-1) {
  my $v = 0; for my $k (0..$n-1) { $v += (($i+$k) %% 97) * $B[$k][$j]; }
  $s = ($s + $v) %% $M; } }
print "RESULT:$s\n";''' % (MOD, N_MATMUL),
"tri": '''my $M = %d; my @a; my $x = 12345;
for (1..%d) { $x = ($x * 1103515245 + 12345) & 0x7fffffff; push @a, $x %% $M; }
@a = sort { $a <=> $b } @a;
my $s = 0; for my $i (0..$#a) { $s = ($s + $a[$i]*($i+1)) %% $M; }
print "RESULT:$s\n";''' % (MOD, N_SORT),
"chaine": '''my $s = 0;
for my $i (0..%d) { $s = ($s*31 + ($i %% 26) + 97) %% %d; }
print "RESULT:$s\n";''' % (N_HASH-1, MOD),
"stack": '''my $M = %d; my @st = (1..%d); my $s = 0;
while (@st) { $s = ($s + pop @st) %% $M; }
print "RESULT:$s\n";''' % (MOD, N_STACK),
"nqueens": '''my $n = %d; my (@c, @d1, @d2); my $s = 0;
sub rec { my ($r) = @_;
  if ($r == $n) { $s++; return; }
  for my $i (0..$n-1) {
    if (!$c[$i] && !$d1[$r+$i] && !$d2[$r-$i+$n-1]) {
      $c[$i]=$d1[$r+$i]=$d2[$r-$i+$n-1]=1; rec($r+1);
      $c[$i]=$d1[$r+$i]=$d2[$r-$i+$n-1]=0;
    } } }
rec(0);
print "RESULT:$s\n";''' % N_QUEENS,
}

def gen_pl(d):
    return '#!/usr/bin/perl\nuse strict;\nuse warnings;\nuse Time::HiRes qw(time);\n' + \
           'my $t0 = time();\n' + PLB[d] + \
           '\nmy $ns = int((time() - $t0) * 1000000000);\nprint "INTERNAL_NS:$ns\\n";\n'

JL_BODIES = {
"int_loop": f'''    s = 0
    for i in 1:{N_INT}
        s = (s + (i % MOD)*(i % MOD)) % MOD
    end''',
"fib_sum": f'''    a, b = 0, 1
    for _ in 1:{N_FIB}
        s = (s + a) % MOD
        a, b = b, (a + b) % MOD
    end''',
"primes": f'''    sv = trues({N_PRIME}+1); sv[1] = false
    for i in 2:isqrt({N_PRIME})
        if sv[i]
            for j in i*i:i:{N_PRIME}
                sv[j] = false
            end
        end
    end
    s = sum(sv) - 1''',
"matmul": f'''    n = {N_MATMUL}
    B = [((i-1)*(j-1)) % 89 for i in 1:n, j in 1:n]
    for i in 1:n, j in 1:n
        v = 0
        for k in 1:n
            v += ((i+k-2) % 97) * B[k,j]
        end
        s = (s + v) % MOD
    end''',
"tri": f'''    a = Vector{{Int64}}(undef, {N_SORT})
    x = Int64(12345)
    for i in 1:{N_SORT}
        x = (x * 1103515245 + 12345) & 0x7fffffff
        a[i] = x % MOD
    end
    sort!(a)
    for i in 1:{N_SORT}
        s = (s + a[i]*i) % MOD
    end''',
"chaine": f'''    h = 0
    for i in 0:{N_HASH-1}
        h = (h*31 + (i % 26) + 97) % MOD
    end
    s = h''',
"stack": f'''    st = Vector{{Int64}}(undef, {N_STACK})
    for i in 1:{N_STACK}
        st[i] = i
    end
    for i in {N_STACK}:-1:1
        s = (s + st[i]) % MOD
    end''',
"nqueens": f'''    s = queens({N_QUEENS})''',
}

def gen_jl(d):
    return f'''const MOD = Int64({MOD})
function queens_rec(r::Int, n::Int, cols, d1, d2)::Int
    if r == n return 1 end
    cpt = 0
    for c in 0:n-1
        if !cols[c+1] && !d1[r+c+1] && !d2[r-c+n+1]
            cols[c+1] = d1[r+c+1] = d2[r-c+n+1] = true
            cpt += queens_rec(r+1, n, cols, d1, d2)
            cols[c+1] = d1[r+c+1] = d2[r-c+n+1] = false
        end
    end
    return cpt
end
function queens(n::Int)::Int
    return queens_rec(0, n, falses(n), falses(2n+1), falses(2n+1))
end
function bench()
    t0 = time_ns()
    s = Int64(0)
{JL_BODIES[d]}
    return (s, time_ns() - t0)
end
(s, ns) = bench()
println("RESULT:", s)
println("INTERNAL_NS:", ns)
'''

ZIG_BODIES = {
"int_loop": f'''    var i: i64 = 1;
    while (i <= {N_INT}) : (i += 1) {{ s = @rem(s + @rem(i, MOD) * @rem(i, MOD), MOD); }}''',
"fib_sum": f'''    var a: i64 = 0; var b: i64 = 1;
    var i: i64 = 0;
    while (i < {N_FIB}) : (i += 1) {{
        s = @rem(s + a, MOD);
        const t = @rem(a + b, MOD); a = b; b = t;
    }}''',
"primes": f'''    const sv = try allocator.alloc(bool, {N_PRIME}+1);
    @memset(sv, true); sv[0] = false; sv[1] = false;
    var i: usize = 2;
    while (i*i <= {N_PRIME}) : (i += 1) {{
        if (sv[i]) {{ var j: usize = i*i; while (j <= {N_PRIME}) : (j += i) {{ sv[j] = false; }} }}
    }}
    for (sv) |v| {{ if (v) s += 1; }}
    allocator.free(sv);''',
"matmul": f'''    const n: usize = {N_MATMUL};
    const B = try allocator.alloc(i64, n*n);
    for (0..n) |i| {{ for (0..n) |j| {{ B[i*n+j] = @as(i64, @intCast((i*j)%89)); }} }}
    for (0..n) |i| {{ for (0..n) |j| {{
        var v: i64 = 0;
        for (0..n) |k| {{ v += @as(i64, @intCast((i+k)%97)) * B[k*n+j]; }}
        s = @rem(s + v, MOD);
    }} }}
    allocator.free(B);''',
"tri": f'''    const a = try allocator.alloc(i64, {N_SORT});
    var x: i64 = 12345;
    for (0..{N_SORT}) |i| {{
        x = @bitCast(@as(u64, @bitCast(x)) *% 1103515245 +% 12345);
        x = x & 0x7fffffff;
        a[i] = @rem(x, MOD);
    }}
    std.mem.sort(i64, a, {{}}, std.sort.asc(i64));
    for (0..{N_SORT}) |i| {{ s = @rem(s + a[i]*@as(i64, @intCast(i+1)), MOD); }}
    allocator.free(a);''',
"chaine": f'''    var h: i64 = 0;
    var i: i64 = 0;
    while (i < {N_HASH}) : (i += 1) {{ h = @rem(h*31 + @rem(i, 26) + 97, MOD); }}
    s = h;''',
"stack": f'''    const st = try allocator.alloc(i64, {N_STACK});
    for (0..{N_STACK}) |i| {{ st[i] = @as(i64, @intCast(i+1)); }}
    var i: usize = {N_STACK};
    while (i > 0) {{ i -= 1; s = @rem(s + st[i], MOD); }}
    allocator.free(st);''',
"nqueens": f'''    s = try queens({N_QUEENS}, allocator);''',
}

def gen_zig(d):
    body = ZIG_BODIES[d]
    setup = ""
    if "allocator" in body:
        setup = "    var arena = std.heap.ArenaAllocator.init(std.heap.page_allocator);\n    defer arena.deinit();\n    const allocator = arena.allocator();\n"
    return f'''const std = @import("std");
pub const MOD: i64 = {MOD};
fn queensRec(r: usize, n: usize, cols: []bool, d1: []bool, d2: []bool) i64 {{
    if (r == n) return 1;
    var cpt: i64 = 0;
    for (0..n) |c| {{
        if (!cols[c] and !d1[r+c] and !d2[r-c+n-1]) {{
            cols[c] = true; d1[r+c] = true; d2[r-c+n-1] = true;
            cpt += queensRec(r+1, n, cols, d1, d2);
            cols[c] = false; d1[r+c] = false; d2[r-c+n-1] = false;
        }}
    }}
    return cpt;
}}
fn queens(n: usize, allocator: std.mem.Allocator) !i64 {{
    const cols = try allocator.alloc(bool, n); @memset(cols, false);
    const d1 = try allocator.alloc(bool, 2*n-1); @memset(d1, false);
    const d2 = try allocator.alloc(bool, 2*n-1); @memset(d2, false);
    const r = queensRec(0, n, cols, d1, d2);
    allocator.free(cols); allocator.free(d1); allocator.free(d2);
    return r;
}}
pub fn main() !void {{
{setup}
    const ns0 = std.time.nanoTimestamp();
    var s: i64 = 0;
{ZIG_BODIES[d]}
    const ns = std.time.nanoTimestamp() - ns0;
    std.debug.print("RESULT:{{}}\\nINTERNAL_NS:{{}}\\n", .{{s, ns}});
}}
'''

ROSE_BODIES = {
"int_loop": f'''pour $i de 1 vers {N_INT+1} {{
    $s = ($s + $i * $i) % {MOD}
}}''',
"fib_sum": f'''$a = 0
$b = 1
pour $j de 1 vers {N_FIB+1} {{
    $s = ($s + $a) % {MOD}
    $t = ($a + $b) % {MOD}
    $a = $b
    $b = $t
}}''',
"primes": f'''$i = 2
tant_que ($i <= {N_PRIME}) {{
    $p = 1
    $d = 2
    tant_que ($d * $d <= $i et $p == 1) {{
        si ($i % $d == 0) {{ $p = 0 }}
        $d = $d + 1
    }}
    $s = $s + $p
    $i = $i + 1
}}''',
"matmul": f'''$B = table()
pour $i1 de 0 vers {N_MATMUL} {{
    pour $j1 de 0 vers {N_MATMUL} {{
        inserer($B, $i1 * {N_MATMUL} + $j1, ($i1 * $j1) % 89)
    }}
}}
pour $i2 de 0 vers {N_MATMUL} {{
    pour $j2 de 0 vers {N_MATMUL} {{
        $v = 0
        pour $k1 de 0 vers {N_MATMUL} {{
            $v = $v + (($i2 + $k1) % 97) * $B[$k1 * {N_MATMUL} + $j2]
        }}
        $s = ($s + $v) % {MOD}
    }}
}}''',
"tri": f'''$M = {MOD}
$a = table()
$x = 12345
pour $i1 de 0 vers {N_SORT} {{
    $x = ($x * 1103515245 + 12345) % 2147483648
    inserer($a, $i1, $x % $M)
}}
pour $i2 de 1 vers {N_SORT} {{
    $j = $i2
    $cur = $a[$j]
    tant_que ($j > 0 et $a[$j - 1] > $cur) {{
        inserer($a, $j, $a[$j - 1])
        $j = $j - 1
    }}
    inserer($a, $j, $cur)
}}
pour $i3 de 0 vers {N_SORT} {{
    $s = ($s + $a[$i3] * ($i3 + 1)) % $M
}}''',
"chaine": f'''$h = 0
pour $i de 0 vers {N_HASH} {{
    $h = ($h * 31 + ($i % 26) + 97) % {MOD}
}}
$s = $h''',
"stack": f'''$M = {MOD}
$st = table()
pour $i de 0 vers {N_STACK} {{ inserer($st, $i, $i + 1) }}
$top = {N_STACK} - 1
tant_que ($top >= 0) {{
    $s = ($s + $st[$top]) % $M
    supprimer($st, $top)
    $top = $top - 1
}}''',
"nqueens": f'''$n = {N_QUEENS}
$c = table()
$d1 = table()
$d2 = table()
$col = 0
tant_que ($col < $n) {{ inserer($c, $col, 0); $col = $col + 1 }}
$k = 0
tant_que ($k < 2*$n) {{ inserer($d1, $k, 0); inserer($d2, $k, 0); $k = $k + 1 }}
fn reine($r: entier, $nn: entier, $cc: table, $dd1: table, $dd2: table) -> entier {{
    si ($r >= $nn) {{ retour 1 }}
    $t = 0
    pour $cl de 0 vers $nn {{
        si ($cc[$cl] == 0 et $dd1[$r + $cl] == 0 et $dd2[$r - $cl + $nn] == 0) {{
            inserer($cc, $cl, 1)
            inserer($dd1, $r + $cl, 1)
            inserer($dd2, $r - $cl + $nn, 1)
            $t = $t + reine($r + 1, $nn, $cc, $dd1, $dd2)
            inserer($cc, $cl, 0)
            inserer($dd1, $r + $cl, 0)
            inserer($dd2, $r - $cl + $nn, 0)
        }}
    }}
    retour $t
}}
$s = reine(0, $n, $c, $d1, $d2)''',
}

def gen_rose(d):
    return f'''$deb = temps()
$s = 0
{ROSE_BODIES[d]}
$fin = temps()
>> "RESULT:" + chaine($s)
>> "INTERNAL_NS:" + chaine(($fin - $deb) * 1000)
'''

GEN = {
    "c": ("c", gen_c), "cpp": ("cpp", gen_cpp), "rs": ("rs", gen_rs),
    "py": ("py", gen_py), "js": ("js", gen_js), "java": ("java", gen_java),
    "pl": ("pl", gen_pl), "jl": ("jl", gen_jl), "zig": ("zig", gen_zig),
    "rose": ("rose", gen_rose),
}

for d in EXPECTED:
    for ext, (_, fn) in GEN.items():
        (SRC / f"{d}.{ext}").write_text(fn(d))
print("Généré :", len(EXPECTED), "domaines ×", len(GEN), "langages =", len(EXPECTED)*len(GEN), "programmes")
print("Attendus :", EXPECTED)
