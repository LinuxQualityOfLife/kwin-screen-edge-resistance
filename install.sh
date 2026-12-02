#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail

project_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
data_dir=${XDG_DATA_HOME:-"$HOME/.local/share"}
config_dir=${XDG_CONFIG_HOME:-"$HOME/.config"}
prefix="$data_dir/kwin-bottom-edge-resistance"
env_file="$config_dir/plasma-workspace/env/bottom-edge-resistance.sh"

if [[ ${1:-} == --uninstall ]]; then
    rm -f -- "$prefix/qt-plugins/kwin/effects/plugins/bottomedgeresistance.so" \
        "$prefix/qt-plugins/kwin/effects/configs/edgepressureconfig.so" "$env_file"
    printf 'Save your work before logging out. Open apps will close, and unsaved work can be lost.\n'
    printf 'Log out and back in to unload Screen Edge Resistance.\n'
    exit 0
fi

if (( EUID == 0 )); then
    printf 'Run ./install.sh as your desktop user. The installer uses sudo for system packages when needed.\n' >&2
    exit 1
fi

if [[ ${1:-} == --skip-dependencies ]]; then
    shift
else
    . "$project_dir/dependencies.sh"
    distro=$(detect_distribution)
    ensure_build_dependencies "$distro"
fi

build_dir=$(mktemp -d)
trap 'rm -rf -- "$build_dir"' EXIT
cmake -S "$project_dir" -B "$build_dir" -DCMAKE_BUILD_TYPE=Release "$@" -DCMAKE_INSTALL_PREFIX="$prefix"
cmake --build "$build_dir" --parallel
cmake --install "$build_dir"

mkdir -p -- "$(dirname -- "$env_file")"
cat > "$env_file" <<'PLASMA_ENV'
# Expose the per-user KWin effect to the compositor and System Settings.
edge_plugin_dir="${XDG_DATA_HOME:-$HOME/.local/share}/kwin-bottom-edge-resistance/qt-plugins"
case ":${QT_PLUGIN_PATH:-}:" in
    *":$edge_plugin_dir:"*) ;;
    *) export QT_PLUGIN_PATH="$edge_plugin_dir${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}" ;;
esac
unset edge_plugin_dir
PLASMA_ENV

printf 'Save your work before logging out. Open apps will close, and unsaved work can be lost.\n'
printf 'Log out and back in, then enable Screen Edge Resistance in System Settings → Desktop Effects.\n'
