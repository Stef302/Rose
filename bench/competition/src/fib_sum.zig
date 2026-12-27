const std = @import("std");
pub const MOD: i64 = 1000000007;
fn queensRec(r: usize, n: usize, cols: []bool, d1: []bool, d2: []bool) i64 {
    if (r == n) return 1;
    var cpt: i64 = 0;
    for (0..n) |c| {
        if (!cols[c] and !d1[r+c] and !d2[r-c+n-1]) {
            cols[c] = true; d1[r+c] = true; d2[r-c+n-1] = true;
            cpt += queensRec(r+1, n, cols, d1, d2);
            cols[c] = false; d1[r+c] = false; d2[r-c+n-1] = false;
        }
    }
    return cpt;
}
fn queens(n: usize, allocator: std.mem.Allocator) !i64 {
    const cols = try allocator.alloc(bool, n); @memset(cols, false);
    const d1 = try allocator.alloc(bool, 2*n-1); @memset(d1, false);
    const d2 = try allocator.alloc(bool, 2*n-1); @memset(d2, false);
    const r = queensRec(0, n, cols, d1, d2);
    allocator.free(cols); allocator.free(d1); allocator.free(d2);
    return r;
}
pub fn main() !void {

    const ns0 = std.time.nanoTimestamp();
    var s: i64 = 0;
    var a: i64 = 0; var b: i64 = 1;
    var i: i64 = 0;
    while (i < 10000000) : (i += 1) {
        s = @rem(s + a, MOD);
        const t = @rem(a + b, MOD); a = b; b = t;
    }
    const ns = std.time.nanoTimestamp() - ns0;
    std.debug.print("RESULT:{}\nINTERNAL_NS:{}\n", .{s, ns});
}
