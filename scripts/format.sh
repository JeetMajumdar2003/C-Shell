#!/usr/bin/env bash
set -euo pipefail

usage() {
  cat <<EOF
Usage: $0 [--check|-c]

Formats tracked C source and header files using the repository's .clang-format.

Options:
  --check, -c   Check formatting and exit non-zero if any files would change
  --help, -h    Show this help
EOF
}

if [[ "${1:-}" == "-h" || "${1:-}" == "--help" ]]; then
  usage
  exit 0
fi

if ! command -v clang-format >/dev/null 2>&1; then
  echo "clang-format not found. Install it and try again." >&2
  exit 2
fi

FILES=$(git ls-files '*.c' '*.h')
if [[ -z "$FILES" ]]; then
  echo "No tracked C files to format."
  exit 0
fi

if [[ "${1:-}" == "--check" || "${1:-}" == "-c" ]]; then
  # apply formatting, check for changes, then revert
  git ls-files '*.c' '*.h' | xargs -r clang-format -style=file -i
  if [[ -n "$(git status --porcelain)" ]]; then
    echo "The following files would be reformatted:" >&2
    git --no-pager status --porcelain
    # revert changes made for check
    git checkout -- $(git ls-files '*.c' '*.h') >/dev/null 2>&1 || true
    exit 1
  fi
  echo "All files are formatted." 
  exit 0
fi

# Default: apply formatting in-place
git ls-files '*.c' '*.h' | xargs -r clang-format -style=file -i
printf "Formatted tracked C files.\n"
