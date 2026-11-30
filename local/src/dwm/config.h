/* See LICENSE file for copyright and license details. */

#define TERMINAL "st"
#define TERMCLASS "St"
#define BROWSER "firefox"

/* appearance */
static const unsigned int borderpx  = 0;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const unsigned int gappih    = 20;       /* horiz inner gap between windows */
static const unsigned int gappiv    = 10;       /* vert inner gap between windows */
static const unsigned int gappoh    = 10;       /* horiz outer gap between windows and screen edge */
static const unsigned int gappov    = 30;       /* vert outer gap between windows and screen edge */
static int smartgaps                = 1;        /* 1 means no outer gap when there is only one window */
static const int swallowfloating    = 0;        /* 1 means swallow floating windows by default */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 0;        /* 0 means bottom bar */
static const char *fonts[]          = { "Noto Sans CJK KR:style=Regular:size=10", "NotoColorEmoji:pixelsize=10:antialias=true:autohint=true" };
static const char *colors[][3]      = {
	/*               fg         bg         border   */
	[SchemeNorm] = { "#bbbbbb", "#000000", "#444444" },
	[SchemeSel]  = { "#eeeeee", "#000000", "#770000" },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const unsigned int ulinepad     = 5;     /* horizontal padding between the underline and tag */
static const unsigned int ulinestroke  = 2;     /* thickness / height of the underline */
static const unsigned int ulinevoffset = 0;     /* how far above the bottom of the bar the line should appear */
static const int ulineall              = 0;     /* 1 to show underline on all tags, 0 for just the active ones */

/* scratchpads, toggled with togglescratch {.ui = index}; the rules below give them their tag */
static const char *spterm[] = { TERMINAL, "-n", "spterm", "-g", "120x34", NULL };
static const char *spcalc[] = { TERMINAL, "-n", "spcalc", "-f", "monospace:size=16", "-g", "50x20", "-e", "bc", "-lq", NULL };
static const char **scratchpads[] = { spterm, spcalc };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance     title           tags mask  isfloating  isterminal  noswallow  monitor */
	{ "Gimp",     NULL,        NULL,           1 << 8,    0,          0,          0,         -1 },
	{ TERMCLASS,  NULL,        NULL,           0,         0,          1,          0,         -1 },
	{ NULL,       NULL,        "Event Tester", 0,         0,          0,          1,         -1 }, /* xev */
	{ TERMCLASS,  "floatterm", NULL,           0,         1,          1,          0,         -1 },
	{ TERMCLASS,  "bg",        NULL,           1 << 7,    0,          1,          0,         -1 },
	{ TERMCLASS,  "spterm",    NULL,           SPTAG(0),  1,          1,          0,         -1 },
	{ TERMCLASS,  "spcalc",    NULL,           SPTAG(1),  1,          1,          0,         -1 },
};

/* layout(s) */
static const float mfact        = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster        = 1;    /* number of clients in master area */
static const int resizehints    = 0;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1;    /* 1 will force focus on the fullscreen window */
static const int refreshrate    = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },
/* j/k: next/previous window, v: master (focusstack moves focus, pushstack the window) */
#define STACKKEYS(MOD,ACTION) \
	{ MOD,                          XK_j,     ACTION##stack,  {.i = INC(+1) } }, \
	{ MOD,                          XK_k,     ACTION##stack,  {.i = INC(-1) } }, \
	{ MOD,                          XK_v,     ACTION##stack,  {.i = 0 } },

/* helpers for spawning commands: SHCMD goes through the shell, RUN execs argv directly */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }
#define RUN(...)   { .v = (const char*[]){ __VA_ARGS__, NULL } }

#include <X11/XF86keysym.h>

static const Key keys[] = {
	/* modifier                     key                       function        argument */
	STACKKEYS(MODKEY,                                         focus)
	STACKKEYS(MODKEY|ShiftMask,                               push)
	{ MODKEY,                       XK_grave,                 spawn,          SHCMD("c=$(cut -d ';' -f1 $XDG_DATA_HOME/chars/* | dmenu -i -l 30); [ \"$c\" ] && printf %s ${c%% *} | xclip -sel c && xdotool key Shift+Insert") },
	TAGKEYS(                        XK_1,                                     0)
	TAGKEYS(                        XK_2,                                     1)
	TAGKEYS(                        XK_3,                                     2)
	TAGKEYS(                        XK_4,                                     3)
	TAGKEYS(                        XK_5,                                     4)
	TAGKEYS(                        XK_6,                                     5)
	TAGKEYS(                        XK_7,                                     6)
	TAGKEYS(                        XK_8,                                     7)
	TAGKEYS(                        XK_9,                                     8)
	{ MODKEY,                       XK_0,                     view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,                     tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_minus,                 spawn,          RUN("ch", "vol", "3", "-") },
	{ MODKEY|ShiftMask,             XK_minus,                 spawn,          RUN("ch", "vol", "15", "-") },
	{ MODKEY,                       XK_equal,                 spawn,          RUN("ch", "vol", "3", "+") },
	{ MODKEY|ShiftMask,             XK_equal,                 spawn,          RUN("ch", "vol", "15", "+") },

	{ MODKEY,                       XK_i,                     spawn,          SHCMD("mpv --profile=normalize --terminal=no $WL") },
	{ MODKEY,                       XK_m,                     spawn,          SHCMD("if pidof mpd >/dev/null || mpd; then $TERMINAL -e ncmpcpp; fi") },
	{ MODKEY,                       XK_semicolon,             spawn,          RUN(TERMINAL, "-e", "jsh", "-c", "np") },
	{ MODKEY,                       XK_c,                     spawn,          RUN(TERMINAL, "-n", "floatterm", "-g", "60x20", "-e", "bluetui") },
	{ MODKEY,                       XK_z,                     spawn,          RUN("dl", "-v") },
	{ Mod1Mask,                     XK_space,                 spawn,          SHCMD("if [ -e $HOME/local/bin/sybil-add ]; then st -n floatterm -g 60x1 -e sh -c 'read -r input; [ \"$input\" ] && setsid -f sybil-add \"$input\"'; else notify-send 'Script is missing'; fi") },
	{ MODKEY,                       XK_Tab,                   spawn,          SHCMD("mpv --terminal=no $(xclip -o)") },
	{ MODKEY,                       XK_BackSpace,             spawn,          RUN("dl", "-d") },
	{ MODKEY,                       XK_o,                     spawn,          RUN("watchlater") },
	{ MODKEY,                       XK_u,                     spawn,          SHCMD("if setxkbmap -query | grep -q ro; then setxkbmap us; else setxkbmap ro std; fi") },
	{ MODKEY,                       XK_e,                     spawn,          RUN(BROWSER, "http://localhost:9091") },
	{ MODKEY,                       XK_q,                     killclient,     {0} },
	{ MODKEY,                       XK_x,                     spawn,          RUN("dl", "-i") },
	{ MODKEY,                       XK_w,                     spawn,          RUN(BROWSER) },
	{ MODKEY|ShiftMask,             XK_w,                     spawn,          RUN(TERMINAL, "-e", "sudo", "nmtui") },
	{ MODKEY,                       XK_r,                     spawn,          RUN(TERMINAL, "-e", "lfub") },
	{ MODKEY|ShiftMask,             XK_r,                     spawn,          RUN(TERMINAL, "-e", "htop") },
	{ MODKEY|ShiftMask,             XK_o,                     incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_p,                     spawn,          RUN("mpc", "toggle") },
	{ MODKEY|ShiftMask,             XK_p,                     spawn,          RUN("mpc", "pause") },
	{ MODKEY,                       XK_bracketleft,           spawn,          RUN("mpc", "seek", "-10") },
	{ MODKEY|ShiftMask,             XK_bracketleft,           spawn,          RUN("mpc", "seek", "-60") },
	{ MODKEY,                       XK_bracketright,          spawn,          RUN("mpc", "seek", "+10") },
	{ MODKEY|ShiftMask,             XK_bracketright,          spawn,          RUN("mpc", "seek", "+60") },
	{ MODKEY,                       XK_backslash,             view,           {0} },

	{ MODKEY,                       XK_a,                     togglegaps,     {0} },
	{ MODKEY|ShiftMask,             XK_a,                     defaultgaps,    {0} },
	{ MODKEY,                       XK_s,                     spawn,          RUN(BROWSER, "https://retroviking.github.io/sybil") },
	{ MODKEY,                       XK_d,                     spawn,          RUN("dmenu_run") },
	{ MODKEY|ShiftMask,             XK_d,                     spawn,          RUN("dl", "-a") },
	{ MODKEY,                       XK_f,                     togglefullscr,  {0} },
	{ MODKEY|ShiftMask,             XK_f,                     setlayout,      {0} }, /* toggle tile/floating */
	{ MODKEY,                       XK_h,                     setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,                     setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_apostrophe,            togglescratch,  {.ui = 1} },
	{ MODKEY|ShiftMask,             XK_apostrophe,            togglesmartgaps, {0} },
	{ MODKEY,                       XK_Return,                spawn,          RUN(TERMINAL) },
	{ MODKEY|ShiftMask,             XK_Return,                togglescratch,  {.ui = 0} },

	{ MODKEY,                       XK_g,                     incrgaps,       {.i = +3 } },
	{ MODKEY|ShiftMask,             XK_g,                     incrgaps,       {.i = -3 } },
	{ MODKEY,                       XK_b,                     togglebar,      {0} },
	{ MODKEY|ShiftMask,             XK_BackSpace,             spawn,          SHCMD("s=$(ps -a -u $USER | dmenu -l 15 -i -p 'Select process to kill' | awk '{print $1}'); [ $s ] && kill -9 $s") },
	{ MODKEY,                       XK_t,                     spawn,          SHCMD("t=$(tsp | dmenu -l 15 -i -p 'Task Spooler' | awk '{print $1}'); [ $t ] && tsp -k $t && pkill -10 status") },
	{ MODKEY,                       XK_n,                     spawn,          RUN(TERMINAL, "-e", "nvim", "-c", "VimwikiIndex") },
	{ MODKEY|ShiftMask,             XK_n,                     spawn,          RUN(TERMINAL, "-e", "podboat") },
	{ MODKEY,                       XK_slash,                 spawn,          RUN(TERMINAL, "-e", "newsboat") },
	{ MODKEY,                       XK_comma,                 spawn,          RUN("mpc", "prev") },
	{ MODKEY|ShiftMask,             XK_comma,                 spawn,          RUN("mpc", "seek", "0%") },
	{ MODKEY,                       XK_period,                spawn,          RUN("mpc", "next") },
	{ MODKEY|ShiftMask,             XK_period,                spawn,          RUN("mpc", "repeat") },

	{ MODKEY,                       XK_Left,                  focusmon,       {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_Left,                  tagmon,         {.i = -1 } },
	{ MODKEY,                       XK_Right,                 focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_Right,                 tagmon,         {.i = +1 } },

	{ MODKEY,                       XK_Insert,                spawn,          SHCMD("xdotool type $(grep -v '^#' ~/local/share/larbs/snippets | dmenu -i -l 50 | cut -d' ' -f1)") },

	{ MODKEY|ShiftMask,             XK_e,                     spawn,          SHCMD("pidof transmission-daemon >/dev/null && set 'killall transmission-daemon' disabled off || set transmission-daemon enabled on; [ \"$(printf 'No\\nYes' | dmenu -i -p \"Turn $3 Transmission?\")\" = Yes ] && eval $1 && sleep 1 && pkill -12 status && notify-send -i $PIX/transmission.svg \"Transmission $2\"") },
	{ MODKEY|ShiftMask,             XK_q,                     spawn,          SHCMD("[ \"$(printf 'Yes\\nNo' | dmenu -i -p 'Shutdown?')\" = Yes ] && shutdown -h now") },
	{ MODKEY|ShiftMask,             XK_x,                     spawn,          SHCMD("systemctl is-active --quiet emby-server && set stop disabled off || set start enabled on; [ \"$(printf 'No\\nYes' | dmenu -i -p \"Turn $3 Emby?\")\" = Yes ] && sudo systemctl $1 emby-server && notify-send -i $PIX/emby.svg \"Emby $2\"") },
	{ MODKEY|ShiftMask,             XK_z,                     spawn,          RUN("mounter") },
	{ MODKEY|ShiftMask,             XK_m,                     spawn,          RUN("mounter", "unmount") },
	{ MODKEY|ShiftMask,             XK_c,                     spawn,          SHCMD("[ \"$(cat /sys/class/bluetooth/hci0/rfkill*/state)\" -eq 1 ] && set block disabled off || set unblock enabled on; [ \"$(printf 'No\\nYes' | dmenu -i -p \"Turn $3 Bluetooth?\")\" = Yes ] && rfkill $1 bluetooth && notify-send -i $PIX/bluetooth-$3.svg \"Bluetooth $2\" && pkill -34 status") },
	{ MODKEY|ShiftMask,             XK_i,                     spawn,          SHCMD("[ \"$(cat /sys/class/net/w*/operstate)\" = up ] && set off disabled || set on enabled; [ \"$(printf 'No\\nYes' | dmenu -i -p \"Turn $1 wi-fi?\")\" = Yes ] && nmcli r wifi $1 && sleep 1 && notify-send -i $PIX/wifi-$1.svg \"wifi $2\" && pkill -35 status") },
	{ MODKEY,                       XK_F5,                    spawn,          RUN("pkill", "-HUP", "-x", "dwm") }, /* restart */
	{ MODKEY,                       XK_space,                 zoom,           {0} },
	{ MODKEY|ShiftMask,             XK_space,                 togglefloating, {0} },

	{ 0,                            XK_Print,                 spawn,          RUN("maimpick") },

	{ 0,                            XF86XK_AudioMute,         spawn,          RUN("ch", "vol", "mute") },
	{ 0,                            XF86XK_AudioRaiseVolume,  spawn,          RUN("ch", "vol", "3", "+") },
	{ 0,                            XF86XK_AudioLowerVolume,  spawn,          RUN("ch", "vol", "3", "-") },
	{ 0,                            XF86XK_AudioPrev,         spawn,          RUN("mpc", "prev") },
	{ 0,                            XF86XK_AudioNext,         spawn,          RUN("mpc", "next") },
	{ 0,                            XF86XK_AudioPause,        spawn,          RUN("mpc", "pause") },
	{ 0,                            XF86XK_AudioPlay,         spawn,          RUN("mpc", "play") },
	{ 0,                            XF86XK_AudioStop,         spawn,          RUN("mpc", "stop") },
	{ 0,                            XF86XK_AudioRewind,       spawn,          RUN("mpc", "seek", "-10") },
	{ 0,                            XF86XK_AudioForward,      spawn,          RUN("mpc", "seek", "+10") },
	{ 0,                            XF86XK_AudioMedia,        spawn,          RUN(TERMINAL, "-e", "ncmpcpp") },
	{ 0,                            XF86XK_AudioMicMute,      spawn,          RUN("pactl", "set-source-mute", "@DEFAULT_SOURCE@", "toggle") },
	{ 0,                            XK_KP_Add,                spawn,          SHCMD("xdotool key ctrl+c && transadd $(xclip -o)") },
	{ 0,                            XF86XK_Calculator,        spawn,          RUN(TERMINAL, "-e", "bc", "-l") },
	{ 0,                            XF86XK_WWW,               spawn,          RUN(BROWSER) },
	{ 0,                            XF86XK_DOS,               spawn,          RUN(TERMINAL) },
	{ 0,                            XF86XK_ScreenSaver,       spawn,          SHCMD("slock & xset dpms force off; mpc pause") },
	{ 0,                            XF86XK_TaskPane,          spawn,          RUN(TERMINAL, "-e", "htop") },
	{ 0,                            XF86XK_MyComputer,        spawn,          RUN(TERMINAL, "-e", "lfub", "/") },
	{ 0,                            XF86XK_Launch1,           spawn,          RUN("xset", "dpms", "force", "off") },
	{ 0,                            XF86XK_MonBrightnessUp,   spawn,          RUN("ch", "br", "5", "+") },
	{ 0,                            XF86XK_MonBrightnessDown, spawn,          RUN("ch", "br", "5", "-") },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        defaultgaps,    {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkClientWin,         MODKEY,         Button4,        incrgaps,       {.i = +1} },
	{ ClkClientWin,         MODKEY,         Button5,        incrgaps,       {.i = -1} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
	{ ClkRootWin,           0,              Button2,        togglebar,      {0} },
};
