# st

[st](https://st.suckless.org) 0.9.3 (git master) with a few patches. Settings and
key bindings are in `config.h`; `man ./st.1` lists the shortcuts.

## Patches

- [scrollback](https://st.suckless.org/patches/scrollback/) (ring buffer, 2000 lines,
  `HISTSIZE` in `st.h`): <kbd>alt+k/j</kbd>, <kbd>alt+u/d</kbd>, <kbd>shift+pageup/down</kbd>
  or the mouse wheel. In full-screen programs (less, vim) the wheel scrolls the
  program instead.
  Fixed here: widening the window while a full-screen program runs no longer fills the new
  columns of the shell's screen with that program's colors, and `reset` no longer crashes
  st after a reverse scroll followed by a taller window.
- [externalpipe](https://st.suckless.org/patches/externalpipe/), piping the whole
  scrollback to two scripts installed alongside st:
  - `st-urlhandler`: <kbd>alt+l</kbd> opens and <kbd>alt+y</kbd> copies a URL, newest first.
  - `st-copyout`: <kbd>alt+o</kbd> copies the output of a command. It recognises prompt
    lines by comparing them with the current prompt, which works when the prompt
    starts with one word that varies (like zsh's `%~ %% `) or with a fixed one.
- [boxdraw](https://st.suckless.org/patches/boxdraw/): box drawing and block characters
  are drawn by st, so they line up.
- [font2](https://st.suckless.org/patches/font2/): `Noto Color Emoji` for emoji and
  `Symbols Nerd Font` for icons, as the main font lacks both. Changed here: a color font is
  only tried for two-cell characters, so emoji are always in color and text symbols (✔ ⚠)
  stay text. Flags, families, skin tones and keycaps show as their parts: they are several
  characters, and st draws each one by itself.
- [alpha](https://st.suckless.org/patches/alpha/): background opacity, changed with
  <kbd>alt+s/a</kbd>. Only visible with a compositor such as `picom`.
- Sixel images, written for this st (`tsixel` in `st.c`, `xsixel` in `x.c`): `chafa picture.jpg`
  prints the picture, and lf's previews are sixels. An image is stored in the cells it covers,
  so it scrolls, clears and gets overwritten like text. Left out: images that don't start
  with their size (of the usual encoders, only netpbm's `ppmtosixel`) and HLS colors.
- The window class is `St` (instance `st`), which dwm's rules match.

The 16 colors are st's defaults (the xterm palette).

## Installation

Needs the X11, Xft and fontconfig headers; the scripts need `dmenu`, `xclip` and
`xdg-open`. To see an image, use a program that encodes sixels, like `chafa`.

```sh
make
sudo make install
```

`make install` also installs the `st-256color` terminfo entry with `tic`.
