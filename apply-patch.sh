#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail

check_only=false
if [[ ${1:-} == --check ]]; then
    check_only=true
    shift
fi
if [[ $# != 1 || ! -f $1/src/screenedge.cpp ]]; then
    printf 'Usage: %s [--check] /path/to/unpacked/kwin\n' "$0" >&2
    exit 2
fi

project_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
source_dir=$(cd -- "$1" && pwd)
cd -- "$source_dir"

for patch in kwin.patch kwin-6.3.patch; do
    patch_file="$project_dir/patches/$patch"
    if git apply --check "$patch_file" 2>/dev/null; then
        if ! "$check_only"; then
            git apply "$patch_file"
        fi
        printf '%s matches %s\n' "$patch" "$source_dir"
        exit 0
    fi
    if git apply --reverse --check "$patch_file" 2>/dev/null; then
        printf '%s is already applied in %s\n' "$patch" "$source_dir"
        exit 0
    fi
done

printf 'No compatible patch for %s. The source was left unchanged.\n' "$source_dir" >&2
exit 1
