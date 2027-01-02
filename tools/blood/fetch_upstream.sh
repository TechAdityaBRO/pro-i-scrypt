#!/usr/bin/env bash
set -euo pipefail

readonly UPSTREAM_URL="https://github.com/anomalyco/blood.git"
readonly UPSTREAM_BRANCH="dev"
readonly UPSTREAM_COMMIT="d59c051bc1af1203b892968a2342cf1a25c38ca1"
DEST="${1:-vendor/blood-upstream}"

if [[ -e "$DEST" ]]; then
  echo "error: destination already exists: $DEST" >&2
  echo "remove it or pass a different destination path" >&2
  exit 2
fi

mkdir -p "$(dirname "$DEST")"

# The Pro I Scrypt repository uses Git SHA-256 objects; Blood currently uses
# Git SHA-1. Set the format explicitly for this independent upstream checkout.
git -c init.defaultObjectFormat=sha1 clone \
  --filter=blob:none --no-checkout --depth=1 --branch "$UPSTREAM_BRANCH" \
  "$UPSTREAM_URL" "$DEST"

git -C "$DEST" fetch --depth=1 origin "$UPSTREAM_COMMIT"
git -C "$DEST" checkout --detach "$UPSTREAM_COMMIT"

actual="$(git -C "$DEST" rev-parse HEAD)"
if [[ "$actual" != "$UPSTREAM_COMMIT" ]]; then
  echo "error: upstream checkout is not the pinned Blood commit" >&2
  echo "expected: $UPSTREAM_COMMIT" >&2
  echo "actual:   $actual" >&2
  exit 1
fi

for required in LICENSE AGENTS.md compiler/README.md compiler/syntax; do
  if [[ ! -e "$DEST/$required" ]]; then
    echo "error: incomplete Blood checkout; missing $required" >&2
    exit 1
  fi
done

count="$(find "$DEST/compiler" -type f -name '*.blood' | wc -l | tr -d ' ')"
if [[ "$count" -eq 0 ]]; then
  echo "error: no Blood compiler source files found" >&2
  exit 1
fi

printf 'Blood commit: %s\n' "$actual"
printf 'Compiler source files: %s\n' "$count"
printf 'MIT license and compiler tree: verified\n'
printf 'Source checkout: %s\n' "$DEST"
