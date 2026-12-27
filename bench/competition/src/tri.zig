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
    var arena = std.heap.ArenaAllocator.init(std.heap.page_allocator);
    defer arena.deinit();
    const allocator = arena.allocator();

    const ns0 = std.time.nanoTimestamp();
    var s: i64 = 0;
    const a = try allocator.alloc(i64, 100000);
    var x: i64 = 12345;
    for (0..100000) |i| {
        x = @bitCast(@as(u64, @bitCast(x)) *% 1103515245 +% 12345);
        x = x & 0x7fffffff;
        a[i] = @rem(x, MOD);
    }
    std.mem.sort(i64, a, {}, std.sort.asc(i64));
    for (0..100000) |i| { s = @rem(s + a[i]*@as(i64, @intCast(i+1)), MOD); }
    allocator.free(a);
    const ns = std.time.nanoTimestamp() - ns0;
    std.debug.print("RESULT:{}\nINTERNAL_NS:{}\n", .{s, ns});
}
