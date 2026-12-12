# dmenu

[dmenu](https://tools.suckless.org/dmenu) 5.4 (git master) with two patches:

- [mouse support](https://tools.suckless.org/dmenu/patches/mouse-support/): left click
  picks an item (ctrl+click picks it and keeps dmenu open), right click quits, middle
  click pastes the selection (shift: the clipboard), the wheel pages through the items,
  and clicking the input field clears it.
- [alpha](https://tools.suckless.org/dmenu/patches/alpha/): background opacity, set with
  `alpha` in `config.h`. It is set to opaque; other values need a compositor.
  Fixed here: the window flashed in a random color before the menu was drawn.

The other fonts in `config.h` show emoji (Noto Color Emoji) and Font Awesome icons. `drw.c` has
the same baseline and fallback-font fixes as dwm's.

## Installation

Needs the X11, Xft, Xinerama, Xrender and fontconfig headers.

```sh
make
sudo make install
```
