#!/usr/bin/env bash
set -euo pipefail

readonly BLOOD_COMMIT="d59c051bc1af1203b892968a2342cf1a25c38ca1"
readonly SEED_TAG="v0.0.30"
readonly SEED_SHA256="634709a5df3dcea0b6922ad6d48c426cfe92987f1457c4a13e678ab4915cf1ab"
readonly SEED_ARCHIVE="blood-0.0.30-linux-x86_64.tar.gz"

ROOT="${RUNNER_TEMP:-${TMPDIR:-/tmp}}/proisc-blood-build"
SOURCE="$ROOT/source"
SEED="$ROOT/seed"
OUTPUT="${1:-$ROOT/blood-compiler}"

rm -rf "$ROOT"
mkdir -p "$ROOT" "$SEED"

echo "== Fetch pinned Blood source =="
bash tools/blood/fetch_upstream.sh "$SOURCE"
test "$(git -C "$SOURCE" rev-parse HEAD)" = "$BLOOD_COMMIT"

echo "== Install pinned Blood seed compiler =="
curl --fail --location --silent --show-error --proto '=https' --proto-redir '=https' \
  "https://github.com/anomalyco/blood/releases/download/$SEED_TAG/$SEED_ARCHIVE" \
  --output "$ROOT/$SEED_ARCHIVE"
printf '%s  %s\n' "$SEED_SHA256" "$ROOT/$SEED_ARCHIVE" | sha256sum --check -
tar -xzf "$ROOT/$SEED_ARCHIVE" -C "$SEED"
test -f "$SEED/blood"
chmod 0755 "$SEED/blood"
"$SEED/blood" --version

echo "== Check the actual Blood compiler source =="
(
  cd "$SOURCE"
  BLOOD_CACHE_DIR="$ROOT/cache" "$SEED/blood" check compiler/
)

echo "== Run focused upstream compiler regression tests =="
(
  cd "$SOURCE"
  export BLOOD_CACHE_DIR="$ROOT/cache"
  "$SEED/blood" test compiler/syntax/parse_expr_tests.blood
  "$SEED/blood" test compiler/syntax/editor_drift_tests.blood
  "$SEED/blood" test compiler/own/strict_tests.blood
)

echo "== Compile Blood compiler from Blood source =="
(
  cd "$SOURCE"
  export BLOOD_CACHE_DIR="$ROOT/cache"
  "$SEED/blood" build --dev blood.drive.main -o "$OUTPUT"
)
test -x "$OUTPUT"
"$OUTPUT" --version

echo "Blood compiler build succeeded."
echo "Source commit: $BLOOD_COMMIT"
echo "Seed compiler: $SEED_TAG ($SEED_SHA256)"
echo "Output: $OUTPUT"
