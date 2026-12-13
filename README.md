# archinstall

One script that installs Arch Linux with my setup: these dotfiles, the dwm, st
and dmenu in `local/src/`, and the programs they use.

Inspired by [LARBS](https://github.com/LukeSmithxyz/LARBS) and the system it
sets up, by Luke Smith ([LukeSmithxyz](https://github.com/LukeSmithxyz)).
Licensed under the [GPLv3](LICENSE).

- Very useful scripts are in `~/local/bin/`
- Settings for:
	- vim/nvim (text editor)
	- zsh (shell)
	- lf (file manager; the st here draws its image previews). `L` reads a file in
	  less, where `l` opens it in nvim. The icons file holds the icons and the
	  colors; its first lines explain how
	- mpd/ncmpcpp (music)
	- nsxiv (image/gif viewer)
	- mpv (video player)
	- other stuff like xdg default programs, inputrc and more, etc.
- I try to minimize what's directly in `~`, so everything lives in `~/local/`:
	- `/etc/security/pam_env.conf` (written by `archinstall`) sets the XDG
	  directories for every login: configs in `~/local/etc/`, data in
	  `~/local/share/`, cache and state in `~/local/var/`, and `ZDOTDIR` to
	  `~/local/etc/zsh/`.
	- `~/local/etc/zsh/.zprofile` sets variables that move other programs'
	  files there too.
- Bookmarks in text files used by various scripts (like `~/local/bin/shortcuts`)
	- File bookmarks in `~/local/etc/shell/bm-files`
	- Directory bookmarks in `~/local/etc/shell/bm-dirs`
- System files (sysctl, udev rules, pacman hooks, keyd...) sit in `root/` at the
  path they get under `/`, where `archinstall` copies them.
- Two prebuilt binaries:
	- `root/usr/bin/jsh`, the Heirloom Bourne shell (Gunnar Ritter, 2009). `np`
	  needs a real Bourne shell (it pipes with `^`), so dwm runs it with
	  `jsh -c np`. It links only libc.
	- `local/etc/mpv/scripts/ytrangefix/http-ytproxy`, a proxy (built from Rust;
	  the source isn't kept here) that mpv starts for YouTube streams so they are
	  fetched in 10 MB ranges, to avoid YouTube's throttling. `archinstall` makes
	  its certificate. It links OpenSSL 3, so it stops working when OpenSSL's
	  library version changes.

## Usage

The suckless programs live in `local/src/`, each with its own README:
[dwm](local/src/dwm) (window manager), [st](local/src/st) (terminal) and
[dmenu](local/src/dmenu) (menu). Install one with `sudo make install` in its
directory. The status bar is `local/bin/status`.

Each is a [git subtree](https://git.kernel.org/pub/scm/git/git.git/tree/contrib/subtree/git-subtree.adoc)
of the upstream repository, with my patches committed on top. To update one to
upstream's latest (dwm shown; clean working tree needed):

```
git subtree pull --prefix=local/src/dwm https://git.suckless.org/dwm master --squash
```

zsh's syntax highlighting, in `local/share/zsh/fast-syntax-highlighting/`, is
a subtree too, without patches, updated the same way from
https://github.com/zdharma-continuum/fast-syntax-highlighting.

Git merges upstream's changes into the patched code; fix any conflicts, then
rebuild and test. A conflict on a deleted file like `config.def.h` means upstream
changed it: port what matters into `config.h`, then `git rm` the file.

[simple-mtpfs](local/src/simple-mtpfs), which `mountctl` uses for phones, is
built from upstream's git with a patch on top, so changes made on the phone
show up without a remount. `archinstall` builds it; to update or rebuild it,
run `makepkg -sif` in its directory (without `-f`, makepkg reinstalls the
last build when upstream hasn't changed). Once upstream merges the patch
([PR #101](https://github.com/phatina/simple-mtpfs/pull/101)), the build
notices and carries on.

[transmission](local/src/transmission) is built from Transmission's release
with a patch on top, so a torrent no longer sits at 99.9% while slow peers
hold its last blocks. `archinstall` builds it, and pacman never updates it:
when `pacman -Si transmission-cli` shows a newer version than
`pacman -Q transmission-cli-patched`, set that version as `pkgver` in its
PKGBUILD, replace the tarball's checksum (`updpkgsums`), and run `makepkg -si`
there. Once a release includes upstream's fix
([PR #9103](https://github.com/transmission/transmission/pull/9103)), delete
the directory and install `transmission-cli` instead.

If the internet dies, typically after heavy downloading, run `netdiag` before
rebooting. It saves the network state to `~/local/var/state/netdiag-<time>.txt`,
then tries fixes cheaper than a reboot (Wi-Fi off and on, reloading the ath9k
driver, re-adding the Wi-Fi card) and stops at the first that works.

## Install these dotfiles and all dependencies

This installs Arch Linux from scratch on a UEFI machine and **wipes the whole
disk** you install it on.

1. **Download Arch.** Get the ISO from [archlinux.org/download](https://archlinux.org/download/), or:

   ```
   curl -fLO https://geo.mirror.pkgbuild.com/iso/latest/archlinux-x86_64.iso
   ```

2. **Flash it to a USB stick.** This erases the stick. Find its name with
   `lsblk` (the whole device like `/dev/sdb`, not a partition like `/dev/sdb1`),
   then:

   ```
   sudo dd if=archlinux-x86_64.iso of=/dev/sdb bs=4M conv=fsync oflag=direct status=progress
   ```

   On Windows or macOS, use [balenaEtcher](https://etcher.balena.io) instead.

3. **Boot from it.** Plug it in, restart, and tap the boot menu key while the
   machine powers on (often F12, F11, F8 or Esc, depending on the maker). Pick
   the USB stick's UEFI entry, then the first entry in Arch's menu, and you land
   in a root shell. If it won't boot, disable Secure Boot in the firmware
   settings (often F2 or Del).

4. **Connect to the internet.** Ethernet works by itself. For Wi-Fi (the ISO has
   `iwctl`, not `nmcli`):

   ```
   iwctl --passphrase 'password' station wlan0 connect 'network name'
   ```

   If your Wi-Fi device isn't `wlan0`, `iwctl device list` shows its name.

5. **Run the install script.** Find the disk to install on with `lsblk` (e.g.
   `/dev/nvme0n1` or `/dev/sda`), then:

   ```
   curl -fLo archinstall https://tinyurl.com/retroviking
   disk=/dev/nvme0n1 sh archinstall
   ```

   Save it to a file like this instead of piping it into `sh`, because it reads
   your answers from the keyboard and copies itself into the new system.

   `disk` defaults to `/dev/sda`. You can override `hostname`, `timezone`,
   `locale` and `swap_size_gib` the same way (defaults are near the top of the
   script). The kernel options in the boot entry are for my machine
   (`mitigations=off`, built-in display `eDP-1` disabled): edit them for yours.

   It asks everything up front (disk confirmation, username, root and user
   passwords), then runs unattended. It installs the base system, creates
   your user (home is `/usr/<name>`, not `/home`), and installs the packages
   (Intel graphics drivers included), these dotfiles and the suckless programs.

6. **Reboot into the new system.** Remove the USB stick and log in as your user
   on the first console: X starts by itself. The Wi-Fi network you joined in
   step 4 carries over. To join another one, use NetworkManager, which
   remembers it for later boots:

   ```
   sudo nmcli device wifi connect 'network name' password 'password'
   ```

If the script stops after installing the base system, reboot, log in as root
and run `sh /root/archinstall <username>` to redo the rest.
