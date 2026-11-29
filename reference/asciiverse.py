#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
 ╔═══════════════════════════════════════════════════════════════════════════╗
 ║  A S C I I V E R S E   —   moteur 3D ASCII truecolor temps réel            ║
 ║  z-buffer · Blinn-Phong · Braille subpixel wireframe · bloom · morphing    ║
 ║  100% stdlib.  Python 3.8+.  Lance-le dans un VRAI terminal (pas un IDE).  ║
 ╚═══════════════════════════════════════════════════════════════════════════╝
"""

import sys, os, math, time, random, shutil, atexit
from itertools import islice

TAU = math.pi * 2.0
INF = float('inf')

# ─────────────────────────── trig rapide (table) ───────────────────────────
_SIN = [math.sin(i * TAU / 2048.0) for i in range(2048)]
_K = 2048.0 / TAU
def fsin(x): return _SIN[int(x * _K) & 2047]
def fcos(x): return _SIN[(int(x * _K) + 512) & 2047]

# ─────────────────────────── maths vectorielles ────────────────────────────
def nrm(x, y, z):
    l = math.sqrt(x * x + y * y + z * z)
    return (x / l, y / l, z / l) if l > 1e-12 else (0.0, 1.0, 0.0)

def rot(ax, ay, az):
    """Matrice 3x3 (tuple de 9) = Rz·Ry·Rx."""
    cx, sx = math.cos(ax), math.sin(ax)
    cy, sy = math.cos(ay), math.sin(ay)
    cz, sz = math.cos(az), math.sin(az)
    return (cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx,
            sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx,
            -sy,     cy * sx,                 cy * cx)

def mmul(A, B):
    return tuple(A[r * 3] * B[c] + A[r * 3 + 1] * B[3 + c] + A[r * 3 + 2] * B[6 + c]
                 for r in range(3) for c in range(3))

def hsv(h, s, v):
    h = (h % 1.0) * 6.0
    i = int(h); f = h - i
    p, q, t = v * (1 - s), v * (1 - f * s), v * (1 - (1 - f) * s)
    r, g, b = ((v, t, p), (q, v, p), (p, v, t), (p, q, v), (t, p, v), (v, p, q))[i % 6]
    return (r * 255.0, g * 255.0, b * 255.0)

def pack(r, g, b):
    if r > 255: r = 255.0
    if g > 255: g = 255.0
    if b > 255: b = 255.0
    if r < 0: r = 0.0
    if g < 0: g = 0.0
    if b < 0: b = 0.0
    return ((int(r) & 0xFC) << 16) | ((int(g) & 0xFC) << 8) | (int(b) & 0xFC)

# ─────────────────────── bruit de valeur 3D (planète) ──────────────────────
_r = random.Random(1337)
_P = list(range(256)); _r.shuffle(_P); _P += _P
def _h(x, y, z): return _P[(_P[(_P[x & 255] + y) & 255] + z) & 255] * (1.0 / 255.0)
def vnoise(x, y, z):
    xi, yi, zi = int(math.floor(x)), int(math.floor(y)), int(math.floor(z))
    xf, yf, zf = x - xi, y - yi, z - zi
    u = xf * xf * (3 - 2 * xf); v = yf * yf * (3 - 2 * yf); w = zf * zf * (3 - 2 * zf)
    c000, c100 = _h(xi, yi, zi), _h(xi + 1, yi, zi)
    c010, c110 = _h(xi, yi + 1, zi), _h(xi + 1, yi + 1, zi)
    c001, c101 = _h(xi, yi, zi + 1), _h(xi + 1, yi, zi + 1)
    c011, c111 = _h(xi, yi + 1, zi + 1), _h(xi + 1, yi + 1, zi + 1)
    x00 = c000 + (c100 - c000) * u; x10 = c010 + (c110 - c010) * u
    x01 = c001 + (c101 - c001) * u; x11 = c011 + (c111 - c011) * u
    y0 = x00 + (x10 - x00) * v; y1 = x01 + (x11 - x01) * v
    return y0 + (y1 - y0) * w
def fbm(x, y, z, oct=4):
    s = 0.0; a = 0.5; f = 1.0
    for _ in range(oct):
        s += a * vnoise(x * f, y * f, z * f); f *= 2.03; a *= 0.5
    return s

# ───────────────────────── échantillonnage de surfaces ─────────────────────
def build_surface(fn, nu, nv, colfn, seed=1, jitter=0.5):
    """Nuage de points (px,py,pz, nx,ny,nz, r,g,b, rnd) — normales par différences finies."""
    rng = random.Random(seed); out = []; e = 1e-4
    for i in range(nu):
        u0 = (i + 0.5) / nu
        for j in range(nv):
            v0 = (j + 0.5) / nv
            u = u0 + (rng.random() - 0.5) * jitter / nu
            v = v0 + (rng.random() - 0.5) * jitter / nv
            p = fn(u, v); pu = fn(u + e, v); pv = fn(u, v + e)
            ax, ay, az = pu[0] - p[0], pu[1] - p[1], pu[2] - p[2]
            bx, by, bz = pv[0] - p[0], pv[1] - p[1], pv[2] - p[2]
            nx, ny, nz = ay * bz - az * by, az * bx - ax * bz, ax * by - ay * bx
            l = math.sqrt(nx * nx + ny * ny + nz * nz)
            if l < 1e-9: nx, ny, nz, l = 0.0, 1.0, 0.0, 1.0
            nx /= l; ny /= l; nz /= l
            c = colfn(u, v, p)
            out.append((p[0], p[1], p[2], nx, ny, nz, c[0], c[1], c[2], rng.random()))
    return out

def build_tube(path, radius, nv, colfn, seed=3, closed=True):
    """Tube balayé le long d'une polyligne 3D (repère de référence stable)."""
    rng = random.Random(seed); out = []; n = len(path)
    ref = (0.0, 0.0, 1.0)
    for i in range(n):
        p = path[i]
        q = path[(i + 1) % n] if (closed or i < n - 1) else path[i]
        o = path[i - 1] if i > 0 else path[0]
        tx, ty, tz = q[0] - o[0], q[1] - o[1], q[2] - o[2]
        tx, ty, tz = nrm(tx, ty, tz)
        nx, ny, nz = nrm(ty * ref[2] - tz * ref[1], tz * ref[0] - tx * ref[2], tx * ref[1] - ty * ref[0])
        bx, by, bz = ty * nz - tz * ny, tz * nx - tx * nz, tx * ny - ty * nx
        for j in range(nv):
            a = TAU * (j + rng.random() * 0.6) / nv
            ca, sa = math.cos(a), math.sin(a)
            dx, dy, dz = nx * ca + bx * sa, ny * ca + by * sa, nz * ca + bz * sa
            c = colfn(i / n, j / nv)
            out.append((p[0] + dx * radius, p[1] + dy * radius, p[2] + dz * radius,
                        dx, dy, dz, c[0], c[1], c[2], rng.random()))
    return out

def build_mesh(verts, faces, total, colfn, seed=5):
    """Solide facetté : échantillonnage barycentrique uniforme par face."""
    rng = random.Random(seed); out = []
    areas = []; acc = 0.0
    for f in faces:
        a, b, c = verts[f[0]], verts[f[1]], verts[f[2]]
        ux, uy, uz = b[0] - a[0], b[1] - a[1], b[2] - a[2]
        vx, vy, vz = c[0] - a[0], c[1] - a[1], c[2] - a[2]
        cx, cy, cz = uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx
        ar = 0.5 * math.sqrt(cx * cx + cy * cy + cz * cz)
        acc += ar; areas.append((ar, nrm(cx, cy, cz)))
    for k, f in enumerate(faces):
        ar, n = areas[k]
        cnt = max(6, int(total * ar / acc))
        a, b, c = verts[f[0]], verts[f[1]], verts[f[2]]
        col = colfn(k, n)
        for _ in range(cnt):
            r1, r2 = rng.random(), rng.random()
            if r1 + r2 > 1: r1, r2 = 1 - r1, 1 - r2
            r3 = 1 - r1 - r2
            out.append((a[0] * r3 + b[0] * r1 + c[0] * r2,
                        a[1] * r3 + b[1] * r1 + c[1] * r2,
                        a[2] * r3 + b[2] * r1 + c[2] * r2,
                        n[0], n[1], n[2], col[0], col[1], col[2], rng.random()))
    return out

def edges_of(verts):
    dmin = min(math.dist(verts[i], verts[j]) for i in range(len(verts)) for j in range(i + 1, len(verts)))
    return [(i, j) for i in range(len(verts)) for j in range(i + 1, len(verts))
            if math.dist(verts[i], verts[j]) < dmin * 1.05]

def circle(radius, n, plane='xz', off=0.0):
    pts = []
    for i in range(n + 1):
        a = TAU * i / n; c, s = math.cos(a) * radius, math.sin(a) * radius
        pts.append((c, off, s) if plane == 'xz' else ((c, s, off) if plane == 'xy' else (off, c, s)))
    return pts

# ─────────────────────────────── géométries ────────────────────────────────
class Shape:
    __slots__ = ('cloud', 'wires', 'emissive', 'twosided', 'ramp')
    def __init__(self, cloud, wires=(), emissive=False, twosided=False, ramp=None):
        self.cloud = cloud; self.wires = wires
        self.emissive = emissive; self.twosided = twosided; self.ramp = ramp

def shuffle(cloud, seed=9):
    random.Random(seed).shuffle(cloud); return cloud

def make_torus(nu=170, nv=84, R=1.0, r=0.42, ordered=False):
    fn = lambda u, v: ((R + r * math.cos(TAU * v)) * math.cos(TAU * u),
                       (R + r * math.cos(TAU * v)) * math.sin(TAU * u),
                       r * math.sin(TAU * v))
    col = lambda u, v, p: hsv(u + 0.08 * math.sin(TAU * v), 0.78, 1.0)
    c = build_surface(fn, nu, nv, col, seed=2)
    wires = []
    for k in range(18):
        u = k / 18.0
        poly = [fn(u, j / 28.0) for j in range(29)]
        wires.append((pack(*hsv(u, 0.55, 0.85)), poly))
    for k in range(6):
        v = k / 6.0
        wires.append((pack(70, 130, 160), [fn(i / 90.0, v) for i in range(91)]))
    return Shape(c if ordered else shuffle(c), wires, twosided=False)

def make_sphere(nu=170, nv=84, R=1.25, ordered=False, palette='planet'):
    fn = lambda u, v: (R * math.sin(math.pi * v) * math.cos(TAU * u),
                       R * math.cos(math.pi * v),
                       R * math.sin(math.pi * v) * math.sin(TAU * u))
    if palette == 'planet':
        def col(u, v, p):
            h = fbm(p[0] * 1.9 + 4, p[1] * 1.9, p[2] * 1.9, 4)
            lat = abs(p[1]) / R
            if lat > 0.86 - 0.10 * h: return (238, 244, 252)
            if h < 0.46: return (12 + 40 * h, 40 + 90 * h, 105 + 130 * h)
            if h < 0.50: return (196, 178, 118)
            if h < 0.60: return (36 + 60 * h, 110 + 90 * h, 44)
            return (110 + 90 * h, 100 + 70 * h, 78 + 50 * h)
    else:
        col = lambda u, v, p: hsv(0.55 + 0.25 * v, 0.6, 1.0)
    c = build_surface(fn, nu, nv, col, seed=4)
    return Shape(c if ordered else shuffle(c))

def make_clouds(nu=120, nv=60, R=1.30):
    fn = lambda u, v: (R * math.sin(math.pi * v) * math.cos(TAU * u),
                       R * math.cos(math.pi * v),
                       R * math.sin(math.pi * v) * math.sin(TAU * u))
    pts = build_surface(fn, nu, nv, lambda u, v, p: (255, 255, 255), seed=8)
    pts = [p for p in pts if fbm(p[0] * 2.6 + 11, p[1] * 2.6, p[2] * 2.6, 3) > 0.53]
    return Shape(shuffle(pts), emissive=False)

def make_rings(n=5200):
    rng = random.Random(21); out = []
    for _ in range(n):
        r = 1.62 + 1.28 * rng.random()
        if 2.24 < r < 2.34: continue                       # division de Cassini
        a = TAU * rng.random()
        b = 0.55 + 0.45 * fsin(r * 26.0)
        tint = 0.72 + 0.28 * rng.random()
        out.append((r * math.cos(a), rng.gauss(0, 0.012), r * math.sin(a),
                    0.0, 1.0, 0.0,
                    225 * b * tint, 196 * b * tint, 150 * b * tint, rng.random()))
    return Shape(shuffle(out), emissive=True, ramp=' .:+*')

def make_cube(nu=170, nv=84, s=0.95, ordered=False):
    ax = [(1, 0, 0), (-1, 0, 0), (0, 1, 0), (0, -1, 0), (0, 0, 1), (0, 0, -1)]
    ud = [(0, 1, 0), (0, 1, 0), (1, 0, 0), (1, 0, 0), (1, 0, 0), (1, 0, 0)]
    vd = [(0, 0, 1), (0, 0, -1), (0, 0, 1), (0, 0, -1), (0, 1, 0), (0, -1, 0)]
    pal = [(230, 32, 42), (140, 224, 38), (40, 200, 255), (255, 170, 30), (200, 70, 255), (245, 245, 245)]
    def fn(u, v):
        f = min(5, int(u * 6)); uu = u * 6 - f
        A, U, V = ax[f], ud[f], vd[f]
        a, b = (2 * uu - 1) * s, (2 * v - 1) * s
        return (A[0] * s + U[0] * a + V[0] * b, A[1] * s + U[1] * a + V[1] * b, A[2] * s + U[2] * a + V[2] * b)
    col = lambda u, v, p: pal[min(5, int(u * 6))]
    c = build_surface(fn, nu, nv, col, seed=6, jitter=0.0)
    V = [(x * s, y * s, z * s) for x in (-1, 1) for y in (-1, 1) for z in (-1, 1)]
    wires = [(pack(210, 245, 255), [V[i], V[j]]) for i, j in edges_of(V)]
    return Shape(c if ordered else shuffle(c), wires)

def make_knot(nu=170, nv=84, ordered=False, P=2, Q=3, sc=0.44, tube=0.17):
    def curve(u):
        t = TAU * u; r = 2 + math.cos(Q * t)
        return (sc * r * math.cos(P * t), sc * r * math.sin(P * t), sc * math.sin(Q * t) * 1.15)
    def fn(u, v):
        p = curve(u); q = curve(u + 1e-3); o = curve(u - 1e-3)
        tx, ty, tz = nrm(q[0] - o[0], q[1] - o[1], q[2] - o[2])
        nx, ny, nz = nrm(ty * 1 - tz * 0, tz * 0 - tx * 1, 0)
        bx, by, bz = ty * nz - tz * ny, tz * nx - tx * nz, tx * ny - ty * nx
        a = TAU * v; ca, sa = math.cos(a), math.sin(a)
        return (p[0] + tube * (nx * ca + bx * sa), p[1] + tube * (ny * ca + by * sa), p[2] + tube * (nz * ca + bz * sa))
    col = lambda u, v, p: hsv(u * 2.0, 0.85, 1.0)
    c = build_surface(fn, nu, nv, col, seed=12)
    wires = [(pack(255, 255, 255), [curve(i / 240.0) for i in range(241)])]
    return Shape(c if ordered else shuffle(c), wires)

def make_heart(nu=170, nv=84, ordered=False):
    def prof(v):
        t = math.pi * v
        x = 16 * math.sin(t) ** 3
        y = 13 * math.cos(t) - 5 * math.cos(2 * t) - 2 * math.cos(3 * t) - math.cos(4 * t)
        return (x / 14.0, y / 14.0 + 0.42)
    def fn(u, v):
        X, Y = prof(v); a = TAU * u
        return (X * math.cos(a), Y, X * math.sin(a))
    def col(u, v, p):
        d = 0.55 + 0.45 * (1 - v)
        return (235 * d + 20, 22 + 40 * (1 - v), 58 + 60 * (1 - v))
    c = build_surface(fn, nu, nv, col, seed=13)
    wires = [(pack(255, 120, 160), [fn(k / 10.0, i / 60.0) for i in range(61)]) for k in range(10)]
    return Shape(c if ordered else shuffle(c), wires)

def make_mobius(nu=170, nv=84, ordered=False):
    def fn(u, v):
        a = TAU * u; w = (v - 0.5) * 0.95
        return ((1.15 + w * math.cos(a / 2)) * math.cos(a),
                (1.15 + w * math.cos(a / 2)) * math.sin(a), w * math.sin(a / 2))
    c = build_surface(fn, nu, nv, lambda u, v, p: hsv(u + 0.5, 0.8, 1.0), seed=17)
    wires = [(pack(160, 255, 220), [fn(i / 160.0, 0.0) for i in range(161)]),
             (pack(160, 255, 220), [fn(i / 160.0, 1.0) for i in range(161)])]
    return Shape(c if ordered else shuffle(c), wires, twosided=True)

def make_dna():
    rng = random.Random(31); pts = []; wires = []
    back = [[], []]
    N = 220
    for i in range(N + 1):
        u = i / N; a = TAU * 2.6 * u; y = (u - 0.5) * 3.5
        for s in range(2):
            aa = a + s * math.pi
            back[s].append((0.62 * math.cos(aa), y, 0.62 * math.sin(aa)))
    for s in range(2):
        col = (lambda u, v: (60, 220, 255)) if s == 0 else (lambda u, v: (255, 90, 190))
        pts += build_tube(back[s], 0.115, 12, col, seed=32 + s, closed=False)
        wires.append((pack(200, 245, 255) if s == 0 else pack(255, 180, 230), back[s]))
    pairs = [((230, 60, 60), (140, 224, 38)), ((60, 150, 255), (255, 205, 40))]
    for k in range(30):
        u = (k + 0.5) / 30; a = TAU * 2.6 * u; y = (u - 0.5) * 3.5
        p0 = (0.62 * math.cos(a), y, 0.62 * math.sin(a))
        p1 = (0.62 * math.cos(a + math.pi), y, 0.62 * math.sin(a + math.pi))
        c0, c1 = pairs[k % 2]
        for j in range(26):
            f = j / 25.0
            c = c0 if f < 0.5 else c1
            x = p0[0] + (p1[0] - p0[0]) * f; z = p0[2] + (p1[2] - p0[2]) * f
            for t in range(5):
                ang = TAU * t / 5
                ny, nz = math.cos(ang), math.sin(ang)
                pts.append((x, y + ny * 0.055, z + nz * 0.055, 0.0, ny, nz, c[0], c[1], c[2], rng.random()))
        wires.append((pack(120, 130, 150), [p0, p1]))
    return Shape(shuffle(pts), wires)

def make_galaxy(nbins=14, per=430):
    rng = random.Random(77); clouds = []; speeds = []; radii = []
    for b in range(nbins):
        r = 0.20 + 3.25 * (b + 0.5) / nbins
        radii.append(r); speeds.append(2.05 / (0.55 + r))
        out = []
        for _ in range(per):
            arm = rng.randrange(2)
            th = arm * math.pi + r * 1.22 + rng.gauss(0, 0.20 + 0.16 / (0.4 + r))
            rr = r + rng.gauss(0, 0.10)
            y = rng.gauss(0, 0.085 + 0.10 * math.exp(-r))
            f = min(1.0, rr / 3.3)
            if rng.random() < 0.05:   c = (255, 95, 165)
            elif f < 0.28:            c = (255, 240 - 90 * f, 205 - 260 * f)
            elif f < 0.65:            c = (255 - 120 * f, 190 - 60 * f, 120 + 190 * f)
            else:                     c = (150 - 40 * f, 120 + 20 * f, 255)
            k = 0.55 + 0.45 * rng.random()
            out.append((rr * math.cos(th), y, rr * math.sin(th), 0.0, 1.0, 0.0,
                        c[0] * k, c[1] * k, c[2] * k, rng.random()))
        clouds.append(Shape(shuffle(out), emissive=True, ramp=' .:+*o'))
    core = []
    for _ in range(900):
        x, y, z = rng.gauss(0, 0.20), rng.gauss(0, 0.11), rng.gauss(0, 0.20)
        d = math.sqrt(x * x + y * y + z * z)
        k = max(0.15, 1.0 - d * 1.7)
        core.append((x, y, z, 0, 1, 0, 255 * k, 236 * k, 178 * k, rng.random()))
    clouds.append(Shape(shuffle(core), emissive=True, ramp=' .:+*oO@'))
    return clouds, speeds

def make_crystal():
    phi = (1 + 5 ** 0.5) / 2
    iv = []
    for a in (-1, 1):
        for b in (-phi, phi):
            iv += [(0, a, b), (a, b, 0), (b, 0, a)]
    iv = [nrm(*v) for v in iv]; iv = [(v[0] * 1.55, v[1] * 1.55, v[2] * 1.55) for v in iv]
    iw = [(pack(60, 235, 255), [iv[i], iv[j]]) for i, j in edges_of(iv)]
    sparks = [(v[0], v[1], v[2], *nrm(*v), 190, 255, 255, 0.5) for v in iv]
    ico = Shape(sparks, iw, emissive=True, ramp=' .+*oO')
    ov = [(1.0, 0, 0), (-1.0, 0, 0), (0, 1.0, 0), (0, -1.0, 0), (0, 0, 1.0), (0, 0, -1.0)]
    of = [(0, 2, 4), (2, 1, 4), (1, 3, 4), (3, 0, 4), (2, 0, 5), (1, 2, 5), (3, 1, 5), (0, 3, 5)]
    octa = Shape(shuffle(build_mesh(ov, of, 5200, lambda k, n: hsv(0.83 + 0.03 * k, 0.75, 1.0))),
                 [(pack(255, 130, 240), [ov[i], ov[j]]) for i, j in edges_of(ov)])
    cv = [(x * 0.52, y * 0.52, z * 0.52) for x in (-1, 1) for y in (-1, 1) for z in (-1, 1)]
    cube = Shape([], [(pack(140, 224, 38), [cv[i], cv[j]]) for i, j in edges_of(cv)])
    return ico, octa, cube

def make_morph_set():
    N = (150, 52)
    return [make_torus(*N, ordered=True), make_sphere(*N, ordered=True),
            make_heart(*N, ordered=True), make_knot(*N, ordered=True),
            make_cube(*N, ordered=True), make_mobius(*N, ordered=True)]

def lerp_cloud(a, b, f):
    g = 1.0 - f; out = []
    for pa, pb in zip(a, b):
        out.append((pa[0] * g + pb[0] * f, pa[1] * g + pb[1] * f, pa[2] * g + pb[2] * f,
                    pa[3] * g + pb[3] * f, pa[4] * g + pb[4] * f, pa[5] * g + pb[5] * f,
                    pa[6] * g + pb[6] * f, pa[7] * g + pb[7] * f, pa[8] * g + pb[8] * f, pa[9]))
    return out

# ──────────────────────────────── terminal ─────────────────────────────────
class Screen:
    def __init__(self, mode=None):
        ct = os.environ.get('COLORTERM', '').lower(); tm = os.environ.get('TERM', '')
        self.mode = mode if mode is not None else (24 if ('truecolor' in ct or '24bit' in ct)
                                                   else (256 if '256' in tm else 16))
        self.cache = {}; self.pch = None; self.pco = None; self.force = True
        self.sync = os.environ.get('ASCIIVERSE_SYNC', '1') == '1'
    def begin(self):
        w = sys.stdout.write
        w('\x1b[?1049h\x1b[?25l\x1b[?7l\x1b[2J\x1b[H'); sys.stdout.flush()
    def end(self):
        sys.stdout.write('\x1b[0m\x1b[?7h\x1b[?25h\x1b[?1049l'); sys.stdout.flush()
    def esc(self, c):
        e = self.cache.get(c)
        if e is not None: return e
        r, g, b = (c >> 16) & 255, (c >> 8) & 255, c & 255
        if self.mode == 24:
            e = '\x1b[38;2;%d;%d;%dm' % (r, g, b)
        elif self.mode == 256:
            if abs(r - g) < 10 and abs(g - b) < 10:
                e = '\x1b[38;5;%dm' % (232 + min(23, max(0, ((r + g + b) // 3 - 8) // 10)))
            else:
                e = '\x1b[38;5;%dm' % (16 + 36 * (r * 5 // 256) + 6 * (g * 5 // 256) + (b * 5 // 256))
        elif self.mode == 16:
            mx = max(r, g, b)
            i = (1 if r > mx * 0.55 else 0) + (2 if g > mx * 0.55 else 0) + (4 if b > mx * 0.55 else 0)
            e = '\x1b[%dm' % ((90 if mx > 150 else 30) + i)
        else:
            e = ''
        self.cache[c] = e
        return e
    def present(self, ch, co, W, H):
        n = W * H
        if self.force or self.pch is None or len(self.pch) != n:
            self.pch = ['\0'] * n; self.pco = [-1] * n; self.force = False
            sys.stdout.write('\x1b[2J')
        pch, pco = self.pch, self.pco
        out = []; ap = out.append; esc = self.esc
        if self.sync: ap('\x1b[?2026h')
        for y in range(H):
            base = y * W; x = 0
            while x < W:
                i = base + x
                if ch[i] == pch[i] and co[i] == pco[i]:
                    x += 1; continue
                ap('\x1b[%d;%dH' % (y + 1, x + 1))
                last = -1; gap = 0
                while x < W:
                    i = base + x; c = ch[i]; k = co[i]
                    if c == pch[i] and k == pco[i]:
                        gap += 1
                        if gap >= 6: break
                    else:
                        gap = 0
                    if k != last: ap(esc(k)); last = k
                    ap(c); pch[i] = c; pco[i] = k; x += 1
        ap('\x1b[0m')
        if self.sync: ap('\x1b[?2026l')
        sys.stdout.write(''.join(out)); sys.stdout.flush()

class Keyboard:
    def __init__(self):
        self.nt = os.name == 'nt'; self.old = None
        if self.nt:
            import msvcrt; self.m = msvcrt
        else:
            import termios, tty, select
            self.tio, self.sel = termios, select
            self.fd = sys.stdin.fileno(); self.old = termios.tcgetattr(self.fd)
            tty.setcbreak(self.fd)
    def keys(self):
        res = []
        if self.nt:
            while self.m.kbhit():
                c = self.m.getwch()
                if c in ('\x00', '\xe0'):
                    res.append({'H': 'UP', 'P': 'DOWN', 'K': 'LEFT', 'M': 'RIGHT'}.get(self.m.getwch(), ''))
                else: res.append(c)
        else:
            while self.sel.select([sys.stdin], [], [], 0)[0]:
                d = os.read(self.fd, 64).decode('utf-8', 'ignore'); i = 0
                while i < len(d):
                    if d[i] == '\x1b' and i + 2 < len(d) and d[i + 1] in '[O':
                        res.append({'A': 'UP', 'B': 'DOWN', 'C': 'RIGHT', 'D': 'LEFT'}.get(d[i + 2], '')); i += 3
                    else:
                        res.append(d[i]); i += 1
        return [k for k in res if k]
    def restore(self):
        if not self.nt and self.old is not None:
            self.tio.tcsetattr(self.fd, self.tio.TCSADRAIN, self.old)

# ─────────────────────────────── framebuffer ───────────────────────────────
DOT = ((0x01, 0x02, 0x04, 0x40), (0x08, 0x10, 0x20, 0x80))

class FB:
    def __init__(self, w, h):
        self.w = w; self.h = h; self.n = w * h
        self.sw = w * 2; self.sh = h * 4
        self.vig = [1.0] * self.n
        self.clear()
    def clear(self):
        n = self.n
        self.z = [INF] * n; self.ch = [' '] * n; self.co = [0] * n
        self.bz = [INF] * (self.sw * self.sh)
        self.bits = [0] * n; self.bcol = [0] * n; self.bzc = [INF] * n

# ──────────────────────────────── moteur ───────────────────────────────────
RAMPS = [" .:-=+*#%@",
         " .'`^\",:;Il!i><~+_-?][}{1)(|/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$",
         " .:-=+*░▒▓█",
         " .oO0@"]

FONT = {
 'A': ('010','101','111','101','101'), 'B': ('110','101','110','101','110'),
 'C': ('011','100','100','100','011'), 'D': ('110','101','101','101','110'),
 'E': ('111','100','110','100','111'), 'F': ('111','100','110','100','100'),
 'G': ('011','100','101','101','011'), 'H': ('101','101','111','101','101'),
 'I': ('111','010','010','010','111'), 'J': ('001','001','001','101','010'),
 'K': ('101','101','110','101','101'), 'L': ('100','100','100','100','111'),
 'M': ('101','111','111','101','101'), 'N': ('110','101','101','101','101'),
 'O': ('010','101','101','101','010'), 'P': ('110','101','110','100','100'),
 'Q': ('010','101','101','111','011'), 'R': ('110','101','110','101','101'),
 'S': ('011','100','010','001','110'), 'T': ('111','010','010','010','010'),
 'U': ('101','101','101','101','111'), 'V': ('101','101','101','101','010'),
 'W': ('101','101','111','111','101'), 'X': ('101','101','010','101','101'),
 'Y': ('101','101','010','010','010'), 'Z': ('111','001','010','100','111'),
 '0': ('111','101','101','101','111'), '1': ('010','110','010','010','111'),
 '2': ('111','001','111','100','111'), '3': ('111','001','111','001','111'),
 '4': ('101','101','111','001','001'), '5': ('111','100','111','001','111'),
 '6': ('111','100','111','101','111'), '7': ('111','001','010','010','010'),
 '8': ('111','101','111','101','111'), '9': ('111','101','111','001','111'),
 ' ': ('000','000','000','000','000'), '-': ('000','000','111','000','000')}

class Inst:
    __slots__ = ('shape', 'anim', 'stride')
    def __init__(self, shape, anim, stride=1):
        self.shape = shape; self.anim = anim; self.stride = stride

class Warp:
    """Scène hyperespace : traînées Braille + anneaux de tunnel."""
    def __init__(self, n=800):
        self.rng = random.Random(5)
        self.st = [[self.rng.uniform(-7, 7), self.rng.uniform(-5, 5), self.rng.uniform(0.6, 42), self.rng.random()]
                   for _ in range(n)]
    def draw(self, e, t, dt):
        rng = self.rng; sp = 17.0 + 9.0 * fsin(t * 0.35)
        M = e.cam; m0, m1, m2, m3, m4, m5, m6, m7, m8 = M
        cx2, cy4, f = e.cx * 2, e.cy * 4, e.focal
        for s in self.st:
            z0 = s[2]; s[2] -= sp * dt * (0.55 + s[3])
            if s[2] < 0.45:
                s[2] = 42.0; s[0] = rng.uniform(-7, 7); s[1] = rng.uniform(-5, 5); continue
            z1 = s[2]; x, y = s[0], s[1]
            a = (m0 * x + m1 * y + m2 * z0, m3 * x + m4 * y + m5 * z0, m6 * x + m7 * y + m8 * z0)
            b = (m0 * x + m1 * y + m2 * z1, m3 * x + m4 * y + m5 * z1, m6 * x + m7 * y + m8 * z1)
            if a[2] < 0.4 or b[2] < 0.4: continue
            ia, ib = f / a[2], f / b[2]
            k = min(1.0, 3.0 / z1)
            col = pack(90 + 165 * k, 150 + 105 * k, 255)
            e.line((cx2 + a[0] * ia * 4, cy4 - a[1] * ia * 4, a[2]),
                   (cx2 + b[0] * ib * 4, cy4 - b[1] * ib * 4, b[2]), col)
        for k in range(11):
            z = 3.0 + k * 3.6 - (t * sp) % 3.6
            if z < 0.6: continue
            fade = max(0.0, 1.0 - z / 40.0)
            col = pack(*(hsv(0.55 + 0.12 * fsin(t * 0.4 + k), 0.85, fade)))
            e.poly3(circle(3.1 + 0.35 * fsin(t + k), 72, 'xy', z), col)

class Engine:
    def __init__(self, screen, args):
        self.s = screen
        self.W = self.H = 0; self.fb = None
        self.t = 0.0; self.paused = False
        self.uy = 0.0; self.up = 0.0; self.zoom = 1.0
        self.wire = 1; self.bloom = True; self.scan = True; self.neb = True
        self.hud = True; self.auto = not args.no_auto; self.autoT = 15.0; self.timer = 0.0
        self.ri = args.ramp; self.ex = 0.0; self.si = args.scene; self.q = 1
        self.fps = 60.0; self.cost = 0.016; self.msg = ''; self.msgT = 0.0
        self.banner = 3.2; self.shots = 0
        self.L1 = nrm(-0.45, 0.62, -0.65); self.L2 = nrm(0.75, -0.25, -0.35)
        self.HV = nrm(self.L1[0], self.L1[1], self.L1[2] - 1.0)
        self.bright = []
        rng = random.Random(3)
        self.stars = [[rng.uniform(-16, 16), rng.uniform(-10, 10), rng.uniform(8, 60), rng.random() * TAU]
                      for _ in range(340)]
        self.build()

    # ── construction du monde ──
    def build(self):
        S = {}
        S['torus'] = make_torus(); S['planet'] = make_sphere(); S['clouds'] = make_clouds()
        S['rings'] = make_rings(); S['moon'] = make_sphere(60, 30, 0.30, palette='x')
        S['cube'] = make_cube(); S['knot'] = make_knot(); S['heart'] = make_heart()
        S['dna'] = make_dna(); S['mob'] = make_mobius()
        gal, gsp = make_galaxy(); ico, octa, cw = make_crystal()
        morph = make_morph_set(); self.morph = morph; self.mi = 0; self.mt = 0.0; self.mcloud = morph[0].cloud
        small_t = make_torus(70, 34); small_h = make_heart(70, 34); small_k = make_knot(80, 26)
        scenes = []
        A = lambda ax, ay, az, s=1.0: (lambda t: (ax * t, ay * t, az * t, s, (0, 0, 0)))
        scenes.append(dict(name='DONUT', desc='tore paramétrique · Blinn-Phong · fil Braille',
                           dist=4.6, pitch=0.50, yaw=0.30, inst=[Inst(S['torus'], A(0.62, 0.90, 0.21))]))
        scenes.append(dict(name='PLANETE', desc='bruit de valeur 3D · anneaux · lune en orbite',
                           dist=6.6, pitch=0.30, yaw=0.10, inst=[
            Inst(S['planet'], lambda t: (0.32, 0.22 * t, 0, 1.0, (0, 0, 0))),
            Inst(S['clouds'], lambda t: (0.32, 0.28 * t, 0, 1.0, (0, 0, 0))),
            Inst(S['rings'],  lambda t: (0.32, 0.09 * t, 0, 1.0, (0, 0, 0))),
            Inst(S['moon'],   lambda t: (0.1, 0.5 * t, 0, 1.0,
                  (3.6 * math.cos(0.55 * t), 0.4 * math.sin(0.55 * t), 3.6 * math.sin(0.55 * t))))]))
        scenes.append(dict(name='ADN', desc='double hélice · 30 paires de bases · tubes balayés',
                           dist=5.2, pitch=0.12, yaw=0.55, inst=[Inst(S['dna'], A(0.0, 0.75, 0.05))]))
        scenes.append(dict(name='NOEUD', desc='nœud torique (2,3) · repère de Frenet',
                           dist=4.8, pitch=0.45, yaw=0.40, inst=[Inst(S['knot'], A(0.55, 0.72, 0.3))]))
        scenes.append(dict(name='COEUR', desc='surface de révolution · systole/diastole',
                           dist=4.3, pitch=0.18, yaw=0.45, inst=[Inst(S['heart'], lambda t: (
                               0.12 * fsin(t * 0.7), 0.85 * t, 0.06 * fsin(t * 0.4),
                               1.0 + 0.11 * self.beat(t), (0, 0.05 * fsin(t * 1.3), 0)))]))
        gi = [Inst(gal[i], (lambda sp: (lambda t: (0.0, sp * t, 0.0, 1.0, (0, 0, 0))))(gsp[i]))
              for i in range(len(gsp))]
        gi.append(Inst(gal[-1], A(0, 0.35, 0)))
        scenes.append(dict(name='GALAXIE', desc='rotation différentielle · 14 couronnes · 6000 étoiles',
                           dist=6.8, pitch=0.62, yaw=0.06, inst=gi))
        self.warp = Warp()
        scenes.append(dict(name='HYPERSPACE', desc='traînées Braille subpixel · tunnel de lumière',
                           dist=1.0, pitch=0.0, yaw=0.0, inst=[], custom=self.warp.draw))
        scenes.append(dict(name='CRISTAL', desc='icosaèdre · octaèdre · cube imbriqués',
                           dist=5.0, pitch=0.35, yaw=0.25, inst=[
            Inst(ico,  A(0.30, 0.55, 0.15)),
            Inst(octa, A(-0.75, -0.95, 0.40), 1),
            Inst(cw,   A(1.15, 0.85, -0.6))]))
        scenes.append(dict(name='MORPHING', desc='interpolation de 7800 sommets · 6 géométries',
                           dist=4.8, pitch=0.35, yaw=0.35, inst=[
            Inst(Shape(self.mcloud, [], twosided=True), A(0.45, 0.65, 0.2))]))
        self.morph_inst = scenes[-1]['inst'][0]
        orb = lambda r, w, ph, sp: (lambda t: (sp * t, sp * 1.3 * t, 0.2 * t, 0.52,
              (r * math.cos(w * t + ph), 0.55 * fsin(w * 1.7 * t + ph), r * math.sin(w * t + ph))))
        scenes.append(dict(name='CHAOS', desc='5 corps en orbite · scène finale',
                           dist=7.4, pitch=0.28, yaw=0.12, inst=[
            Inst(small_t, orb(2.4, 0.45, 0.0, 1.2), 1),
            Inst(S['cube'], orb(2.4, 0.45, 2.1, 0.9), 2),
            Inst(small_k, orb(2.4, 0.45, 4.2, 1.4), 1),
            Inst(small_h, orb(1.2, -0.7, 1.0, 1.1), 1),
            Inst(ico, A(0.2, -0.3, 0.1), 1)]))
        self.scenes = scenes

    @staticmethod
    def beat(t):
        p = (t * 1.15) % 1.0
        return math.exp(-((p - 0.10) / 0.055) ** 2) + 0.62 * math.exp(-((p - 0.30) / 0.070) ** 2)

    # ── resize ──
    def resize(self, w, h):
        self.W, self.H = w, h; self.fb = FB(w, h)
        self.cx = w * 0.5; self.cy = h * 0.5; self.focal = h * 1.05
        self.s.force = True; self.vignette()
    def vignette(self):
        W, H, cx, cy = self.W, self.H, self.cx, self.cy; v = self.fb.vig
        for y in range(H):
            dy = (y - cy) / (H * 0.5)
            for x in range(W):
                dx = (x - cx) / (W * 0.5)
                d = math.sqrt(dx * dx * 0.85 + dy * dy)
                f = 1.0 - 0.32 * min(1.0, max(0.0, (d - 0.55) / 0.75))
                if self.scan and (y & 1): f *= 0.76
                v[y * W + x] = f

    # ── primitives ──
    def line(self, p0, p1, col):
        fb = self.fb; SW, SH = fb.sw, fb.sh; W = fb.w
        bz, bits, bcol, bzc = fb.bz, fb.bits, fb.bcol, fb.bzc
        x0, y0, z0 = p0; x1, y1, z1 = p1
        if (x0 < 0 and x1 < 0) or (y0 < 0 and y1 < 0) or (x0 >= SW and x1 >= SW) or (y0 >= SH and y1 >= SH):
            return
        dx, dy = x1 - x0, y1 - y0
        n = int(max(abs(dx), abs(dy)))
        if n < 1: n = 1
        if n > 1200: return
        sx, sy, sz = dx / n, dy / n, (z1 - z0) / n
        x, y, z = x0, y0, z0
        for _ in range(n + 1):
            ix = int(x); iy = int(y)
            if 0 <= ix < SW and 0 <= iy < SH:
                si = iy * SW + ix
                if z < bz[si]:
                    bz[si] = z; ci = (iy >> 2) * W + (ix >> 1)
                    bits[ci] |= DOT[ix & 1][iy & 3]
                    if z < bzc[ci]: bzc[ci] = z; bcol[ci] = col
            x += sx; y += sy; z += sz

    def poly3(self, pts, col):
        m0, m1, m2, m3, m4, m5, m6, m7, m8 = self.cam
        cx2, cy4, f = self.cx * 2, self.cy * 4, self.focal
        prev = None
        for (px, py, pz) in pts:
            x = m0 * px + m1 * py + m2 * pz
            y = m3 * px + m4 * py + m5 * pz
            z = m6 * px + m7 * py + m8 * pz
            if z < 0.4: prev = None; continue
            iz = f / z
            cur = (cx2 + x * iz * 4, cy4 - y * iz * 4, z)
            if prev is not None: self.line(prev, cur, col)
            prev = cur

    def wires(self, shape, M, sc, ox, oy, oz):
        m0, m1, m2, m3, m4, m5, m6, m7, m8 = M
        cx2, cy4, f = self.cx * 2, self.cy * 4, self.focal
        for col, poly in shape.wires:
            prev = None
            for (px, py, pz) in poly:
                x = (m0 * px + m1 * py + m2 * pz) * sc + ox
                y = (m3 * px + m4 * py + m5 * pz) * sc + oy
                z = (m6 * px + m7 * py + m8 * pz) * sc + oz + self.dist
                if z < 0.4: prev = None; continue
                iz = f / z
                cur = (cx2 + x * iz * 4, cy4 - y * iz * 4, z)
                if prev is not None: self.line(prev, cur, col)
                prev = cur

    # ── rasteriseur de nuage de points (cœur du moteur) ──
    def cloud(self, cl, M, sc, ox, oy, oz, stride, emissive, twosided, ramp):
        fb = self.fb; W, H = fb.w, fb.h
        zb, ch, co, vig = fb.z, fb.ch, fb.co, fb.vig
        m0, m1, m2, m3, m4, m5, m6, m7, m8 = M
        cx, cy, f, dist = self.cx, self.cy, self.focal, self.dist
        lx, ly, lz = self.L1; fx, fy, fz = self.L2; hx, hy, hz = self.HV
        rmax = len(ramp) - 1; ex = self.ex; bright = self.bright
        for px, py, pz, nx, ny, nz, cr, cg, cb, rnd in islice(cl, 0, None, stride):
            if ex:
                k = ex * (0.45 + rnd * 1.7)
                px += nx * k; py += ny * k; pz += nz * k
            x = (m0 * px + m1 * py + m2 * pz) * sc + ox
            y = (m3 * px + m4 * py + m5 * pz) * sc + oy
            z = (m6 * px + m7 * py + m8 * pz) * sc + oz + dist
            if z < 0.4: continue
            iz = f / z
            sx = cx + x * iz * 2.0; sy = cy - y * iz
            if sx < 0 or sy < 0: continue
            ix = int(sx); iy = int(sy)
            if ix >= W or iy >= H: continue
            idx = iy * W + ix
            if z >= zb[idx]: continue
            zb[idx] = z
            if emissive:
                r, g, b = cr, cg, cb
                lum = (r * 0.3 + g * 0.59 + b * 0.11) * 0.00392
            else:
                ax = m0 * nx + m1 * ny + m2 * nz
                ay = m3 * nx + m4 * ny + m5 * nz
                az = m6 * nx + m7 * ny + m8 * nz
                if twosided and az > 0: ax = -ax; ay = -ay; az = -az
                d = ax * lx + ay * ly + az * lz
                if d < 0.0: d = 0.0
                fl = ax * fx + ay * fy + az * fz
                if fl < 0.0: fl = 0.0
                sp = ax * hx + ay * hy + az * hz
                if sp > 0.0: sp *= sp; sp *= sp; sp *= sp
                else: sp = 0.0
                base = 0.14 + d * 0.92; fl *= 0.40
                rim = 1.0 + az
                if rim < 0.0: rim = 0.0
                rim *= rim
                r = cr * (base + fl * 0.30) + sp * 215 + rim * 26
                g = cg * (base * 0.97 + fl * 0.58) + sp * 208 + rim * 42
                b = cb * (base * 0.90 + fl * 1.00) + sp * 196 + rim * 62
                lum = base + sp * 0.85 + rim * 0.14
            v = vig[idx]
            if r > 255: r = 255.0
            if g > 255: g = 255.0
            if b > 255: b = 255.0
            co[idx] = ((int(r * v) & 0xFC) << 16) | ((int(g * v) & 0xFC) << 8) | (int(b * v) & 0xFC)
            li = int(lum * rmax)
            if li < 0: li = 0
            elif li > rmax: li = rmax
            ch[idx] = ramp[li]
            if lum > 0.80: bright.append(idx)

    # ── passes d'ambiance ──
    def starfield(self, dt):
        fb = self.fb; W, H = fb.w, fb.h; zb, ch, co = fb.z, fb.ch, fb.co
        cx, cy, f = self.cx, self.cy, self.focal; t = self.t
        for s in self.stars:
            s[2] -= dt * 0.9
            if s[2] < 6: s[2] = 60.0
            x, y, z = s[0], s[1], s[2]
            iz = f / z; sx = cx + x * iz * 2.0; sy = cy - y * iz
            if sx < 0 or sy < 0: continue
            ix = int(sx); iy = int(sy)
            if ix >= W or iy >= H: continue
            i = iy * W + ix
            if z >= zb[i]: continue
            k = (0.35 + 0.65 * (0.5 + 0.5 * fsin(t * 2.2 + s[3]))) * min(1.0, 22.0 / z)
            zb[i] = z
            ch[i] = '.' if k < 0.4 else ('+' if k < 0.75 else '*')
            co[i] = pack(150 * k, 175 * k, 220 * k)

    def bloom_pass(self):
        fb = self.fb; W, H = fb.w, fb.h; n = fb.n
        gr = [0.0] * n; gg = [0.0] * n; gb = [0.0] * n
        co, ch = fb.co, fb.ch
        for idx in self.bright:
            c = co[idx]; r = (c >> 16) & 255; g = (c >> 8) & 255; b = c & 255
            y, x = divmod(idx, W)
            for dy in (-1, 0, 1):
                yy = y + dy
                if yy < 0 or yy >= H: continue
                for dx in (-1, 0, 1):
                    xx = x + dx
                    if xx < 0 or xx >= W or (dx == 0 and dy == 0): continue
                    w = 0.15 if (dx and dy) else 0.27
                    j = yy * W + xx
                    gr[j] += r * w; gg[j] += g * w; gb[j] += b * w
        vig = fb.vig
        for j in range(n):
            if ch[j] != ' ': continue
            v = gr[j]
            if v > 9.0:
                f = vig[j] * 0.55
                ch[j] = '.' if v < 45 else ':'
                co[j] = pack(gr[j] * f, gg[j] * f, gb[j] * f)

    def nebula(self):
        fb = self.fb; W, H = fb.w, fb.h; ch, co = fb.ch, fb.co; t = self.t * 0.35
        for y in range(H):
            base = y * W; a = fsin(y * 0.155 - t * 0.9)
            for x in range(W):
                i = base + x
                if ch[i] != ' ': continue
                v = fsin(x * 0.085 + t) + a + fsin((x * 0.045 + y * 0.10) + t * 0.6)
                if v > 0.9:
                    k = (v - 0.9) * 0.55
                    ch[i] = ':' if v > 2.0 else '·'
                    co[i] = pack(14 + 42 * k, 8 + 20 * k, 34 + 78 * k)

    def compose_wire(self):
        fb = self.fb; bits, bzc, bcol = fb.bits, fb.bzc, fb.bcol
        ch, co, z = fb.ch, fb.co, fb.z
        for i in range(fb.n):
            b = bits[i]
            if b and bzc[i] <= z[i] * 1.035:
                ch[i] = chr(0x2800 + b); co[i] = bcol[i]

    # ── HUD ──
    def put(self, x, y, txt, col):
        fb = self.fb
        if y < 0 or y >= fb.h: return
        base = y * fb.w
        for c in txt:
            if 0 <= x < fb.w:
                fb.ch[base + x] = c; fb.co[base + x] = col
            x += 1

    def banner_txt(self, txt, x, y, alpha, hue):
        for k, ch in enumerate(txt.upper()):
            g = FONT.get(ch, FONT[' '])
            col = pack(*[c * alpha for c in hsv(hue + k * 0.035, 0.75, 1.0)])
            for r in range(5):
                row = g[r]
                for c in range(3):
                    if row[c] == '1':
                        self.put(x + k * 4 + c, y + r, '█', col)

    def hud_draw(self, scene, pts):
        W, H = self.W, self.H
        GRN = pack(140, 224, 38); RED = pack(230, 32, 42); CYN = pack(60, 215, 255)
        WHT = pack(228, 234, 240); DIM = pack(88, 94, 106); MAG = pack(255, 70, 180)
        self.put(0, 0, '▛▀▜', RED)
        self.put(3, 0, ' ASCIIVERSE ', GRN)
        self.put(15, 0, '▙▄▟', RED)
        info = ' %02d/%02d ' % (self.si + 1, len(self.scenes))
        self.put(19, 0, info, DIM); self.put(19 + len(info), 0, scene['name'], CYN)
        x = 19 + len(info) + len(scene['name']) + 2
        fc = GRN if self.fps > 45 else (pack(255, 200, 40) if self.fps > 24 else RED)
        self.put(x, 0, '│ %5.1f FPS ' % self.fps, fc); x += 13
        self.put(x, 0, '│ %6d pts ' % pts, DIM); x += 14
        self.put(x, 0, '│ Q%d ' % self.q, DIM); x += 6
        mode = {24: 'TRUECOLOR', 256: '256c', 16: '16c', 0: 'MONO'}[self.s.mode]
        self.put(x, 0, '│ ' + mode, MAG)
        if self.auto:
            p = int(8 * self.timer / self.autoT)
            self.put(W - 12, 0, '[%s%s]' % ('▰' * p, '▱' * (8 - p)), GRN)
        if self.paused and int(self.t * 2) % 2 == 0:
            self.put(W // 2 - 4, 2, '▌PAUSE▐', RED)
        keys = ' ←→↑↓ orbite  +/- zoom  TAB scène  1-0 direct  w fil  b bloom  l scan  v nébuleuse  r rampe  c couleurs  x EXPLOSION  s capture  i HUD  a auto  ESPACE pause  q quitter'
        self.put(0, H - 1, keys[:W - 1], DIM)
        for i in range(min(26, W // 3)):
            h = 0.5 + 0.5 * fsin(self.t * 3.1 + i * 0.55) * fcos(self.t * 1.3 + i * 0.21)
            lvl = int(h * 8)
            self.put(W - 28 + i, H - 2, ' ▁▂▃▄▅▆▇█'[lvl], pack(*hsv(i / 26.0 + self.t * 0.08, 0.8, 0.9)))
        if self.msgT > 0:
            self.put(2, H - 3, ' ' + self.msg + ' ', pack(255, 235, 120))
        if self.banner > 0:
            a = min(1.0, self.banner / 0.9)
            self.banner_txt(scene['name'], 2, 2, a, 0.30 + self.si * 0.07)
            self.put(2, 8, scene['desc'][:W - 4], pack(int(120 * a), int(130 * a), int(145 * a)))

    # ── image complète ──
    def frame(self, dt):
        fb = self.fb; fb.clear(); self.bright = []
        sc = self.scenes[self.si]
        self.dist = sc['dist'] / self.zoom
        yaw = sc['yaw'] * self.t + self.uy
        pitch = sc['pitch'] + 0.10 * fsin(self.t * 0.29) + self.up
        pitch = max(-1.45, min(1.45, pitch))
        self.cam = rot(pitch, yaw, 0.0)
        cam = self.cam
        self.starfield(dt)
        pts = 0
        if sc.get('custom'):
            sc['custom'](self, self.t, dt)
        stride0 = self.q
        for inst in sc['inst']:
            sh = inst.shape
            ax, ay, az, s, (ox, oy, oz) = inst.anim(self.t)
            M = mmul(cam, rot(ax, ay, az))
            cox = cam[0] * ox + cam[1] * oy + cam[2] * oz
            coy = cam[3] * ox + cam[4] * oy + cam[5] * oz
            coz = cam[6] * ox + cam[7] * oy + cam[8] * oz
            st = stride0 * inst.stride
            if sh.cloud and self.wire != 2:
                self.cloud(sh.cloud, M, s, cox, coy, coz, st, sh.emissive, sh.twosided,
                           sh.ramp or RAMPS[self.ri])
                pts += len(sh.cloud) // st
            if sh.wires and self.wire:
                self.wires(sh, M, s, cox, coy, coz)
        if self.bloom and self.wire != 2: self.bloom_pass()
        self.compose_wire()
        if self.neb: self.nebula()
        if self.hud: self.hud_draw(sc, pts)
        if self.W < 46 or self.H < 16:
            fb.ch = [' '] * fb.n
            self.put(max(0, self.W // 2 - 12), self.H // 2, 'AGRANDIS LE TERMINAL (80x30+)', pack(230, 32, 42))

    # ── entrées ──
    def key(self, k):
        kl = k.lower()
        if kl == 'q' or k == '\x1b': return False
        if k == 'LEFT': self.uy -= 0.12
        elif k == 'RIGHT': self.uy += 0.12
        elif k == 'UP': self.up -= 0.08
        elif k == 'DOWN': self.up += 0.08
        elif kl in '+=': self.zoom = min(3.0, self.zoom * 1.12)
        elif kl in '-_': self.zoom = max(0.35, self.zoom / 1.12)
        elif kl == ' ': self.paused = not self.paused
        elif kl == '\t' or kl == 'n': self.goto(self.si + 1)
        elif kl == 'p': self.goto(self.si - 1)
        elif kl in '1234567890':
            self.goto(9 if kl == '0' else int(kl) - 1)
        elif kl == 'w':
            self.wire = (self.wire + 1) % 3
            self.say(['SOLIDE', 'SOLIDE + FIL BRAILLE', 'FIL BRAILLE SEUL'][self.wire])
        elif kl == 'b': self.bloom = not self.bloom; self.say('BLOOM ' + ('ON' if self.bloom else 'OFF'))
        elif kl == 'l': self.scan = not self.scan; self.vignette(); self.say('SCANLINES ' + ('ON' if self.scan else 'OFF'))
        elif kl == 'v': self.neb = not self.neb; self.say('NÉBULEUSE ' + ('ON' if self.neb else 'OFF'))
        elif kl == 'r': self.ri = (self.ri + 1) % len(RAMPS); self.say('RAMPE %d (%d niveaux)' % (self.ri, len(RAMPS[self.ri])))
        elif kl == 'c':
            order = [24, 256, 16, 0]; self.s.mode = order[(order.index(self.s.mode) + 1) % 4]
            self.s.cache.clear(); self.s.force = True; self.say('MODE COULEUR %d' % self.s.mode)
        elif kl == 'i': self.hud = not self.hud
        elif kl == 'a': self.auto = not self.auto; self.timer = 0; self.say('AUTO ' + ('ON' if self.auto else 'OFF'))
        elif kl == 'x': self.ex = 1.9; self.say('💥 EXPLOSION')
        elif kl == 's': self.shot()
        elif kl == 'g': self.q = 1 if self.q >= 3 else self.q + 1; self.say('QUALITÉ stride=%d' % self.q)
        return True

    def say(self, m): self.msg = m; self.msgT = 2.0
    def goto(self, i):
        self.si = i % len(self.scenes); self.timer = 0.0; self.banner = 3.0; self.ex = 1.1
        self.s.force = True
    def shot(self):
        self.shots += 1; fn = 'asciiverse_%03d.ans' % self.shots
        fb = self.fb; out = []
        for y in range(fb.h):
            last = -1
            for x in range(fb.w):
                i = y * fb.w + x; c = fb.co[i]
                if c != last: out.append('\x1b[38;2;%d;%d;%dm' % ((c >> 16) & 255, (c >> 8) & 255, c & 255)); last = c
                out.append(fb.ch[i])
            out.append('\x1b[0m\n')
        try:
            open(fn, 'w', encoding='utf-8').write(''.join(out)); self.say('CAPTURE → ' + fn)
        except Exception as e: self.say('Erreur capture: %s' % e)

    # ── boucle ──
    def run(self, kb, target):
        last = time.perf_counter(); acc = 0.0; frames = 0; adj = 0
        while True:
            now = time.perf_counter(); dt = min(0.05, now - last); last = now
            sz = shutil.get_terminal_size((100, 32))
            if (sz.columns, sz.lines) != (self.W, self.H):
                self.resize(max(20, sz.columns), max(8, sz.lines))
            for k in kb.keys():
                if not self.key(k): return
            sdt = 0.0 if self.paused else dt
            self.t += sdt
            self.ex *= math.exp(-2.6 * dt)
            if self.ex < 0.004: self.ex = 0.0
            if self.msgT > 0: self.msgT -= dt
            if self.banner > 0: self.banner -= dt
            if self.auto and not self.paused:
                self.timer += dt
                if self.timer >= self.autoT: self.goto(self.si + 1)
            # morphing
            if self.scenes[self.si]['name'] == 'MORPHING':
                self.mt += sdt
                cyc = 3.6
                if self.mt >= cyc:
                    self.mt -= cyc; self.mi = (self.mi + 1) % len(self.morph)
                a = self.morph[self.mi]; b = self.morph[(self.mi + 1) % len(self.morph)]
                f = max(0.0, (self.mt - 1.5) / 2.1)
                f = min(1.0, f); f = f * f * (3 - 2 * f)
                self.mcloud = a.cloud if f <= 0 else (b.cloud if f >= 1 else lerp_cloud(a.cloud, b.cloud, f))
                self.morph_inst.shape.cloud = self.mcloud
            t0 = time.perf_counter()
            self.frame(sdt)
            self.s.present(self.fb.ch, self.fb.co, self.W, self.H)
            self.cost = 0.9 * self.cost + 0.1 * (time.perf_counter() - t0)
            frames += 1; acc += dt
            if acc >= 0.5:
                self.fps = frames / acc; frames = 0; acc = 0.0
                adj += 1
                if adj >= 2:
                    adj = 0
                    if self.cost > 0.040 and self.q < 4: self.q += 1
                    elif self.cost < 0.016 and self.q > 1: self.q -= 1
            sl = 1.0 / target - (time.perf_counter() - now)
            if sl > 0: time.sleep(sl)

# ──────────────────────────────── bootstrap ────────────────────────────────
def main():
    import argparse
    p = argparse.ArgumentParser(description='ASCIIVERSE — moteur 3D ASCII truecolor')
    p.add_argument('--scene', type=int, default=1, help='scène de départ (1..10)')
    p.add_argument('--fps', type=int, default=50)
    p.add_argument('--ramp', type=int, default=0, help='rampe ASCII 0..3')
    p.add_argument('--mono', action='store_true'); p.add_argument('--c256', action='store_true')
    p.add_argument('--no-auto', action='store_true'); p.add_argument('--no-scan', action='store_true')
    p.add_argument('--list', action='store_true')
    a = p.parse_args()
    names = ['DONUT', 'PLANETE', 'ADN', 'NOEUD', 'COEUR', 'GALAXIE', 'HYPERSPACE', 'CRISTAL', 'MORPHING', 'CHAOS']
    if a.list:
        for i, n in enumerate(names, 1): print('%2d. %s' % (i, n))
        return
    if not sys.stdout.isatty():
        print('À lancer dans un vrai terminal (pas dans un pipe / IDE).'); return
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    if os.name == 'nt':
        try:
            import ctypes
            k = ctypes.windll.kernel32; h = k.GetStdHandle(-11); m = ctypes.c_uint32()
            if k.GetConsoleMode(h, ctypes.byref(m)): k.SetConsoleMode(h, m.value | 0x0004)
        except Exception:
            os.system('')
    a.scene = max(0, min(9, a.scene - 1)); a.ramp = max(0, min(3, a.ramp))
    scr = Screen(0 if a.mono else (256 if a.c256 else None))
    kb = Keyboard(); atexit.register(kb.restore); atexit.register(scr.end)
    scr.begin()
    eng = Engine(scr, a)
    if a.no_scan: eng.scan = False
    try:
        eng.run(kb, a.fps)
    except KeyboardInterrupt:
        pass
    finally:
        kb.restore(); scr.end()
        print('\n  ASCIIVERSE — sortie propre.Terminal restauré. À bientôt.\n')

if __name__ == '__main__':
    main()