# KWin Screen Edge Resistance

A per-user KWin effect for Plasma 6 on Wayland. It adds optional pointer resistance to KDE’s existing screen-edge actions and auto-hide panels while keeping the official KWin package installed.

## Use

1. In **System Settings → Screen Edges**, assign actions to the edges and corners you want. Set **Edge barrier** to a positive distance, such as **100 px**.
2. In **System Settings → Desktop Effects**, enable **Screen Edge Resistance**, then open its **Configure** dialog.
3. Set **Push distance** to the resistance you want. **Use Screen Edges setting** follows KDE’s **Edge barrier** distance. A custom value affects only the checked actions and panels.
4. Select the edges and corners that should require a push for their assigned action. Under **Auto-hide panels and taskbars**, select the sides whose panels should also require a push. Click **Apply**.

For a panel, choose **Auto hide** in that panel’s own settings. The effect uses KDE’s pointer-triggered panel reveal. A panel that is already visible behaves normally. Unchecked edges keep KDE’s original activation behavior. KDE’s **Touch Screen** gestures and monitor-crossing resistance are independent.

If you used the original bottom-only add-on, restore your bottom edge assignment in **Screen Edges**. Bottom action resistance is enabled by default when the effect is enabled. The other action and panel checkboxes default to off.

## Install

Build against the development files for your installed version of KWin. Common build prerequisites:

| Distribution | Packages |
| --- | --- |
| Arch / CachyOS | `base-devel cmake extra-cmake-modules kcmutils vulkan-headers` and the installed `kwin` package |
| Fedora | `gcc-c++ cmake extra-cmake-modules kwin-devel kf6-kcmutils-devel vulkan-headers` |
| Debian | `g++ cmake extra-cmake-modules kwin-dev libkf6kcmutils-dev libvulkan-dev` |

Depending on your distribution, the KWin development package may require additional Qt and KDE Frameworks development packages.

```sh
./install.sh
```

**Save your work before logging out.** Logging out closes your open apps, and unsaved work can be lost.

Log out and back in so Plasma can find the add-on. Rebuild it after a KWin upgrade. To remove the add-on, run `./install.sh --uninstall`, save your work, then log out and back in.

## Development

Run `./tests/run.sh` to check initial contact, deliberate pushes, decay, and resets.

This project is licensed under GPL-2.0-or-later. See [COPYING](COPYING).
