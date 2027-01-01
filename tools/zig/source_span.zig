const std = @import("std");
pub const SourceSpan = struct {
    start: usize,
    length: usize,
    pub fn end(self: SourceSpan) ?usize {
        return std.math.add(usize, self.start, self.length) catch null;
    }
    pub fn contains(self: SourceSpan, offset: usize) bool {
        const last = self.end() orelse return false;
        return offset >= self.start and offset < last;
    }
};
test "span end rejects integer overflow" {
    const span = SourceSpan{ .start = std.math.maxInt(usize) - 2, .length = 8 };
    try std.testing.expect(span.end() == null);
}
test "span uses a half-open range" {
    const span = SourceSpan{ .start = 4, .length = 3 };
    try std.testing.expect(span.contains(4));
    try std.testing.expect(span.contains(6));
    try std.testing.expect(!span.contains(7));
    try std.testing.expect(!span.contains(3));
}
