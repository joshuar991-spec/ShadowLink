#!/usr/bin/env bash
set -euo pipefail

CLANG_TIDY=clang-tidy
BUILD_DIR=build-static

if ! command -v ${CLANG_TIDY} >/dev/null 2>&1; then
  echo "clang-tidy not found; skipping clang-tidy checks. Please install clang-tidy to run this script."
  exit 0
fi

if [ ! -f ${BUILD_DIR}/compile_commands.json ]; then
  echo "compile_commands.json not found in ${BUILD_DIR}; generating via CMake"
  cmake -S . -B ${BUILD_DIR} -DDESKTOP_BUILD=ON -DSTRICT_WARNINGS=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
fi

FILE_LIST=$(git diff --staged --name-only --diff-filter=ACM | grep -E '^((src|include|test)/).*(\.cpp|\.cc|\.c|\.hpp|\.hh|\.h)$' || true)
if [ -z "$FILE_LIST" ]; then
  # No staged files; check all
  FILE_LIST=$(find src include test -type f -regex '.*\(cpp\|cc\|c\|hpp\|hh\|h\)$' 2>/dev/null || true)
fi

EXIT_CODE=0
for f in $FILE_LIST; do
  echo "Running clang-tidy for $f"
  ${CLANG_TIDY} -p=${BUILD_DIR} ${f} || EXIT_CODE=1
done

exit ${EXIT_CODE}
