#!/usr/bin/env bash
set -euo pipefail

# Apply clang-format to all C/C++ source and header files under include/, src/, and test/.
CLANG_FORMAT=clang-format
if ! command -v ${CLANG_FORMAT} >/dev/null 2>&1; then
  echo "clang-format not found, please install clang-format (e.g., apt install clang-format or brew install clang-format)"
  exit 1
fi

echo "Formatting repository files with ${CLANG_FORMAT}"
find include src test -regex '.*\(cpp\|hpp\|c\|h\|cc\|hh\)$' -print0 | xargs -0 -n1 ${CLANG_FORMAT} -i
echo "Formatting complete."
