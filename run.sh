#!/usr/bin/env bash
# Compile a C file and run it, without leaving a binary behind.
# Usage: ./run.sh path/to/file.c [program args...]
set -euo pipefail

if [ $# -lt 1 ]; then
    echo "Usage: $0 path/to/file.c [program args...]" >&2
    exit 1
fi

src=$1
shift

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

# Run from the file's directory so relative paths (e.g. file.txt) work.
cd "$(dirname "$src")"
${CC:-gcc} -Wall -Wextra -g "$(basename "$src")" -o "$tmp/prog" -lm
"$tmp/prog" "$@"
