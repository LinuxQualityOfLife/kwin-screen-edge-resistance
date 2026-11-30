#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail

if [[ $# != 1 ]]; then
    printf 'Usage: %s /path/to/patched/kwin\n' "$0" >&2
    exit 2
fi

test_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
build_dir=$(mktemp -d)
trap 'rm -rf -- "$build_dir"' EXIT
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -I "$1/src" "$test_dir/pressure.cpp" -o "$build_dir/pressure"
"$build_dir/pressure"
