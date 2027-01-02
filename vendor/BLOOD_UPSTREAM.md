# Blood upstream pin

- Upstream: https://github.com/anomalyco/blood
- Branch at import: `dev`
- Immutable commit: `d59c051bc1af1203b892968a2342cf1a25c38ca1`
- License: MIT (upstream `LICENSE`, copyright Anomaly 2026)

Run `tools/blood/fetch_upstream.sh` to materialize the complete source into the ignored `vendor/blood-upstream/` directory. The **Blood upstream import** Actions workflow fetches the same revision, verifies required compiler files and license, and uploads a SHA-256-checksummed source archive for 90 days.

Do not change the pin to a moving branch name. Pin updates must include a reviewed upstream commit, source/license verification, test results and before/after benchmarks.
