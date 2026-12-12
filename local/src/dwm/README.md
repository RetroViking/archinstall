# dwm

[dwm](https://dwm.suckless.org) 6.8 (git master) with a few patches. All settings
and key bindings are in `config.h`; `man ./dwm.1` lists the window management keys.

## Patches

- [scratchpads](https://dwm.suckless.org/patches/scratchpads/): a floating terminal
  (<kbd>super+shift+enter</kbd>) and calculator (<kbd>super+'</kbd> or the Calculator key) that toggle in and out of view.
- [swallow](https://dwm.suckless.org/patches/swallow/): a graphical program started from
  a terminal takes the terminal's place until it exits.
- [vanitygaps](https://dwm.suckless.org/patches/vanitygaps/), cut down to the tile layout.
  The only layouts are tile and floating.
- [stacker](https://dwm.suckless.org/patches/stacker/): <kbd>super+shift+j/k</kbd> move a
  window down/up the stack, <kbd>super+v</kbd> focuses the master window.
- [actualfullscreen](https://dwm.suckless.org/patches/actualfullscreen/) (<kbd>super+f</kbd>).
  A new tiled window ends fullscreen on the focused one.
- [hide vacant tags](https://dwm.suckless.org/patches/hide_vacant_tags/) and
  [underlined tags](https://dwm.suckless.org/patches/underlinetags/) in the bar.
- [restartsig](https://dwm.suckless.org/patches/restartsig/) and
  [preserveonrestart](https://dwm.suckless.org/patches/preserveonrestart/):
  <kbd>super+F5</kbd> or `pkill -HUP dwm` restarts dwm (to load a new build) without
  losing the windows' tags. There is no quit key; `pkill dwm` quits.
- [systray](https://dwm.suckless.org/patches/systray/), cut down to one tray at the right end of
  the focused monitor's bar. Unlike upstream's, it answers a GTK3 icon's resize request even
  when the size stays the same, so an icon that docks alone isn't left blank.
- New windows open centered.
- Programs are started with `posix_spawn` instead of `fork`.
- `drw.c` draws every font on the first font's baseline, so icons and emoji line up with the
  text, and looks up a fallback font once: upstream's second lookup lets a `fonts.conf` that
  lists Noto Color Emoji for `sans-serif` hand every missing icon to that font, which draws boxes.
  Font Awesome comes after the emoji font in `config.h`, so its icons always use its own design.

## Installation

Needs the X11, Xft, Xinerama, fontconfig and xcb-res headers (on Arch: `libx11 libxft
libxinerama libxcb`), plus the fonts named in `config.h`.

```sh
make
sudo make install
pkill -HUP dwm    # if dwm is already running (or super+F5)
```

Start it with `exec dwm` at the end of `~/.xinitrc`. The bar shows the root window
name; set it with `xsetroot -name` from any status script.
