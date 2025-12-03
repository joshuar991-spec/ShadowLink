#!/usr/bin/env python3
"""
Convert clang-tidy -export-fixes YAML to a simple SARIF file.
This script reads the YAML into diagnostics and maps file offsets to line numbers to populate SARIF regions.
This is a minimal implementation suitable for CI conversion and not a complete production parser.
"""
import sys
import yaml
import json
import os

def offset_to_line_col(path, offset):
    try:
        with open(path, 'rb') as f:
            data = f.read()
            if offset < 0:
                offset = 0
            prefix = data[:offset]
            line = prefix.count(b"\n") + 1
            # column: number of bytes after last newline
            last_nl = prefix.rfind(b"\n")
            if last_nl == -1:
                col = len(prefix) + 1
            else:
                col = len(prefix) - last_nl
            return line, col
    except Exception:
        return 1, 1

def build_result(diag):
    fname = diag.get('FilePath')
    offset = diag.get('FileOffset', 0)
    message = diag.get('Message') or diag.get('DiagnosticName') or 'clang-tidy issue'
    name = diag.get('DiagnosticName') or 'clang-tidy'
    line, col = offset_to_line_col(fname, offset)
    return {
        'ruleId': name,
        'level': 'warning',
        'message': {'text': message},
        'locations': [
            {
                'physicalLocation': {
                    'artifactLocation': {'uri': fname},
                    'region': {'startLine': line, 'startColumn': col}
                }
            }
        ]
    }

def main():
    if len(sys.argv) < 3:
        print('Usage: clang_tidy_yaml_to_sarif.py examples.yml output.sarif')
        return 2
    src = sys.argv[1]
    dest = sys.argv[2]
    if not os.path.exists(src):
        print('Input file not found:', src)
        return 1
    data = yaml.safe_load(open(src))
    diags = data.get('Diagnostics', []) if isinstance(data, dict) else []
    results = [build_result(d) for d in diags]
    sarif = {
        'version': '2.1.0',
        'runs': [
            {
                'tool': {'driver': {'name': 'clang-tidy', 'informationUri': 'https://clang.llvm.org/extra/clang-tidy/'}},
                'results': results
            }
        ]
    }
    with open(dest, 'w', encoding='utf-8') as f:
        json.dump(sarif, f, indent=2)
    print('Wrote SARIF to', dest)
    return 0

if __name__ == '__main__':
    sys.exit(main())
