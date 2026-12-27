const std = @import("std");

pub fn main() !void {
    const ns = std.time.nanoTimestamp();
    var s: i64 = 0;
    var i: i64 = 0;
    const count = 1_000_000;
    while (i < count) {
        s = s + i;
        i += 1;
    }
    const ne = std.time.nanoTimestamp();
    const result = s;
    std.debug.print("RESULT:{}\n", .{result});
    std.debug.print("INTERNAL_NS:{}\n", .{ne - ns});
}

