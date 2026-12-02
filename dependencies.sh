#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later

detect_distribution() (
    local ID= ID_LIKE= distro
    . /etc/os-release
    for distro in "$ID" ${ID_LIKE:-}; do
        case "$distro" in
            arch | cachyos) printf 'arch\n'; return ;;
            fedora) printf 'fedora\n'; return ;;
            debian | ubuntu) printf 'debian\n'; return ;;
        esac
    done
    printf 'Automatic dependency installation is unavailable for %s. Install the build dependencies and rerun with --skip-dependencies.\n' "$ID" >&2
    return 1
)

package_is_installed() {
    case "$1" in
        arch) pacman -Q -- "$2" >/dev/null 2>&1 ;;
        fedora) rpm -q --quiet -- "$2" ;;
        debian) [[ $(dpkg-query -W -f='${db:Status-Status}' -- "$2" 2>/dev/null) == installed ]] ;;
    esac
}

ensure_build_dependencies() {
    local distro=$1 package
    local -a required install_command missing=()
    case "$distro" in
        arch)
            required=(base-devel cmake extra-cmake-modules kcmutils vulkan-headers)
            install_command=(pacman -S --needed)
            ;;
        fedora)
            required=(gcc-c++ make cmake extra-cmake-modules kwin-devel kf6-kcmutils-devel
                kf6-kcoreaddons-devel qt6-qtbase-devel qt6-qtdeclarative-devel
                wayland-devel libepoxy-devel libdrm-devel pkgconf-pkg-config
                vulkan-headers vulkan-loader-devel)
            install_command=(dnf install)
            ;;
        debian)
            required=(g++ make cmake extra-cmake-modules kwin-dev libkf6kcmutils-dev
                libwayland-dev libdrm-dev pkg-config libvulkan-dev)
            install_command=(apt-get install)
            ;;
        *) return 1 ;;
    esac

    for package in "${required[@]}"; do
        if ! package_is_installed "$distro" "$package"; then
            missing+=("$package")
        fi
    done
    if (( ${#missing[@]} == 0 )); then
        return 0
    fi

    printf 'Installing missing build dependencies: %s\n' "${missing[*]}"
    if [[ $distro == debian ]]; then
        sudo apt-get update || return
    fi
    sudo "${install_command[@]}" "${missing[@]}"
}
