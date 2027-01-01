# Mojo compiler utilities

The constant_fold.mojo file is an isolated prototype for checked compile-time
arithmetic on signed 32-bit integer constants. It widens operands to Int64
before add, subtract, and multiply, then checks whether the result is
representable as i32. This avoids performing an overflowing Int32 operation
during constant folding.

Run it with a current Mojo SDK:

    mojo run tools/mojo/constant_fold.mojo

Mojo is not yet a required build dependency. The prototype is deliberately kept
outside the default CI until the project can pin and validate a supported Mojo
SDK installation in its hosted runners. It is not wired into the executable
compiler pipeline yet.
