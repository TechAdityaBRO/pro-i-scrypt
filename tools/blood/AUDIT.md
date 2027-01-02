# Blood source audit

The pinned import workflow proves that a checkout can be fetched and packaged. This second gate independently audits the materialized checkout before any future compiler integration work.

Run locally:

```sh
rustc --edition=2021 --test tools/blood/audit.rs -o /tmp/blood-audit-tests
/tmp/blood-audit-tests
tools/blood/fetch_upstream.sh /tmp/blood-upstream
rustc --edition=2021 tools/blood/audit.rs -o /tmp/blood-source-audit
/tmp/blood-source-audit /tmp/blood-upstream
```

The audit checks the immutable commit, MIT license/copyright notice, required compiler paths, and presence of Blood compiler source files. Directory traversal skips symlinks rather than following them.

This is a provenance and source-layout gate, **not** a compiler correctness, memory-safety, fuzzing, or performance result. Those require the pinned Blood seed toolchain and dedicated tests/benchmarks.
