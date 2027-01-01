# Pro I Scrypt numeric constant-folding prototype.
#
# Keep intermediate results in Int64 so every operation on two Int32 operands
# is representable before checking whether the result fits the language's i32.

fn fold_add_i32(lhs: Int32, rhs: Int32) -> Int64:
    return Int64(lhs) + Int64(rhs)

fn fold_sub_i32(lhs: Int32, rhs: Int32) -> Int64:
    return Int64(lhs) - Int64(rhs)

fn fold_mul_i32(lhs: Int32, rhs: Int32) -> Int64:
    return Int64(lhs) * Int64(rhs)

fn fits_i32(value: Int64) -> Bool:
    return value >= -2147483648 and value <= 2147483647

fn main() raises:
    let largest = Int32(2147483647)
    let smallest = Int32(-2147483648)

    assert(fold_add_i32(Int32(20), Int32(22)) == 42)
    assert(fold_sub_i32(Int32(20), Int32(22)) == -2)
    assert(fold_mul_i32(Int32(6), Int32(7)) == 42)

    assert(fits_i32(fold_add_i32(largest, Int32(0))))
    assert(not fits_i32(fold_add_i32(largest, Int32(1))))
    assert(fits_i32(fold_sub_i32(smallest, Int32(0))))
    assert(not fits_i32(fold_sub_i32(smallest, Int32(1))))
