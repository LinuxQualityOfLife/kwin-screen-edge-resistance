# KWin Bottom Edge Resistance

A per-user KWin effect for Plasma 6 on Wayland. Reach the bottom edge and keep moving downward to open **Present Windows (All Desktops)**. The effect uses KWin’s **Edge barrier** distance and pressure decay. It leaves the official KWin package installed.

## Install

Build against the development files for the version of KWin installed on your system. Common build prerequisites:

| Distribution | Packages |
| --- | --- |
| Arch / CachyOS | `base-devel cmake extra-cmake-modules vulkan-headers` and the installed `kwin` package |
| Fedora | `gcc-c++ cmake extra-cmake-modules kwin-devel vulkan-headers` |
| Debian | `g++ cmake extra-cmake-modules kwin-dev libvulkan-dev` |

Depending on your distribution, the KWin development package may require additional Qt and KDE Frameworks development packages. The installer uses CMake’s KWin package configuration and does not need root.

```sh
./install.sh
```

Log out and back in so Plasma can find the add-on. Rebuild it after a KWin upgrade so the effect matches the new KWin version.

## Enable

1. In **System Settings → Screen Edges**, set the middle bottom edge to **No Action** and set **Edge barrier** to a positive distance, such as **100 px**.
2. In **System Settings → Desktop Effects**, search for **Bottom Edge Resistance**, tick it, and click **Apply**. Keep the built-in **Present Windows** effect enabled.

The add-on provides the bottom-edge action independently. The stock edge assignment would otherwise still open it on contact. Bottom corners, monitor crossings, mouse buttons, and touch gestures remain handled by KWin.

Disable the effect using the same Desktop Effects checkbox. To remove the files, run `./install.sh --uninstall` and log out and back in.

## Development

Run `./tests/run.sh` to check initial contact, deliberate pushes, decay, and resets.

This project is licensed under GPL-2.0-or-later. See [COPYING](COPYING).
