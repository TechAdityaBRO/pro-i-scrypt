const std = @import("std");

pub const IrType = enum { i32 };
pub const Instruction = union(enum) {
    constant_i32: i32,
    add_i32: struct { lhs: usize, rhs: usize },
    return_value: usize,
};
pub const Module = struct { instructions: []const Instruction };
pub const IrError = error{ InvalidOperand, UnsupportedInstruction, OutputTooSmall };

/// Encodes the restricted x86-64 body: mov eax, imm32; ret.
pub fn encodeReturnI32(value: i32, output: *[6]u8) void {
    const bits: u32 = @bitCast(value);
    output[0] = 0xB8;
    output[1] = @truncate(bits);
    output[2] = @truncate(bits >> 8);
    output[3] = @truncate(bits >> 16);
    output[4] = @truncate(bits >> 24);
    output[5] = 0xC3;
}
pub fn formatHex(bytes: []const u8, output: []u8) IrError!usize {
    const needed = bytes.len * 3;
    if (output.len < needed) return error.OutputTooSmall;
    const digits = "0123456789ABCDEF";
    for (bytes, 0..) |byte, index| {
        const at = index * 3;
        output[at] = digits[byte >> 4];
        output[at + 1] = digits[byte & 0x0F];
        output[at + 2] = if (index + 1 == bytes.len) 0 else ' ';
    }
    return if (needed == 0) 0 else needed - 1;
}
test "i32 return emits deterministic x86-64 bytes" {
    var bytes: [6]u8 = undefined;
    encodeReturnI32(42, &bytes);
    try std.testing.expectEqualSlices(u8, &.{ 0xB8, 0x2A, 0, 0, 0, 0xC3 }, &bytes);
}
test "negative i32 uses two's complement immediate" {
    var bytes: [6]u8 = undefined;
    encodeReturnI32(-1, &bytes);
    try std.testing.expectEqualSlices(u8, &.{ 0xB8, 0xFF, 0xFF, 0xFF, 0xFF, 0xC3 }, &bytes);
}
test "hex dump is stable and uppercase" {
    var bytes: [6]u8 = undefined;
    encodeReturnI32(42, &bytes);
    var rendered: [17]u8 = undefined;
    const length = try formatHex(&bytes, &rendered);
    try std.testing.expectEqualStrings("B8 2A 00 00 00 C3", rendered[0..length]);
}
