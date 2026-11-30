# KWin Bottom Edge Resistance

KWin’s **Screen Edges** settings gain a **Require a push at the bottom edge** checkbox. When enabled, reaching the bottom edge lets you use whatever is there. Continuing to move the mouse downward triggers the configured action, such as **Present Windows (All Desktops)**.

The checkbox uses the existing **Edge barrier** distance and the same pressure decay as KWin’s monitor crossings. A barrier of **None** keeps the original activation behavior. The checkbox defaults to off. Bottom corners, touch gestures, and auto-hide panels keep their existing behavior.

## Build and install

This is a source patch for KWin on Plasma 6 Wayland. The compositor and Screen Edges settings module are built together using your distribution’s KWin packaging. Keep the resulting packages together when installing or rolling back.

Use the packaging recipe for your distribution release and KWin version. The patch was checked against KWin 6.8.3 with Arch and Fedora’s packaging patches and Debian 13’s KWin 6.3.6 with Debian’s packaging patches. It also applies to upstream 6.7.4 and 6.8.0. Use the same check when a distribution updates KWin.

```sh
./apply-patch.sh --check /path/to/unpacked/kwin
```

The helper identifies the matching patch without modifying the tree when given `--check`. It exits with an error if neither patch fits. You’ll need `git` for the helper. The packaging steps below let the distro build apply the patch after its own patches.

### Arch Linux

1. Install `base-devel` and `devtools`, then obtain the official recipe with `pkgctl repo clone --protocol=https kwin` ([Arch build system](https://wiki.archlinux.org/title/Arch_build_system)).
2. Copy the matching patch from this repository into the packaging directory as `bottom-edge-resistance.patch`. Add that file to the `source` array in `PKGBUILD` and run `updpkgsums` to update the checksum array.
3. At the end of `prepare()`, after the existing patches have been applied and while still in the KWin source directory, add `patch --forward -p1 -i "$srcdir/bottom-edge-resistance.patch"`.
4. Run `makepkg -s`. Install the resulting KWin package with `sudo pacman -U` and log out and back in. To roll back, run `sudo pacman -S kwin`.

### Fedora

1. Get the matching branch of the [Fedora KWin package](https://src.fedoraproject.org/rpms/kwin) with `fedpkg clone -a kwin` and `fedpkg switch-branch f$(rpm -E %fedora)`. If the branch has moved past your package version, use the packaging revision for the installed build.
2. Copy the matching patch beside `kwin.spec` as `bottom-edge-resistance.patch`. Add `Patch999: bottom-edge-resistance.patch` after the distribution’s patches. The existing `%autosetup -p1` applies it.
3. Run `fedpkg sources`, `sudo dnf builddep kwin.spec`, and `fedpkg local`. Reinstall the matching locally built RPMs for your installed KWin packages as a set, then log out and back in. To roll back, use `dnf reinstall` with the corresponding official package names.

### Debian

1. Enable source repositories, then run `apt source kwin` and `sudo apt build-dep kwin`. Debian 13 uses `patches/kwin-6.3.patch`. For newer Debian versions, use whichever patch the check reports.
2. Copy the matching patch to the unpacked source’s `debian/patches/bottom-edge-resistance.patch` and append `bottom-edge-resistance.patch` to `debian/patches/series`.
3. In the source directory, run `dpkg-buildpackage -b -us -uc`. Reinstall the locally built `.deb` files for the KWin binary packages already installed on your system, including `kwin-common` and `kwin-wayland`. Log out and back in. To roll back, use `apt install --reinstall` with the corresponding official package names.

## Enable and check

Open **System Settings → Screen Edges**, set an action on the middle of the bottom edge, enable **Require a push at the bottom edge**, and click **Apply**. Move down until the pointer stops at the bottom, then continue moving the mouse or touchpad down. Test with the checkbox off to restore normal edge activation.

To run the pressure regression tests against an unpacked source tree:

```sh
./apply-patch.sh /path/to/unpacked/kwin
./tests/run.sh /path/to/unpacked/kwin
```

This project is licensed under GPL-2.0-or-later, matching the modified KWin source files. See [COPYING](COPYING).
