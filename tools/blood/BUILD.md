# Building the pinned Blood compiler

Run `tools/blood/build_ci.sh [output-path]` from the Pro I Scrypt repository.

The script fetches the exact Blood source revision recorded in `fetch_upstream.sh`, downloads the upstream v0.0.30 Linux x86_64 seed compiler, verifies its published SHA-256, checks the compiler source tree, runs focused syntax and ownership regression tests, and compiles `blood.drive.main` from Blood source.

The CI workflow runs this process on relevant pull requests and main-branch changes, then uploads the resulting Linux x86_64 compiler with a checksum. The release workflow also runs this build before publishing.

This validates a real Blood compiler bootstrap/build. It does not claim that the Rust/C Pro I Scrypt front ends are already integrated with Blood, nor that the early upstream compiler is production-ready.
