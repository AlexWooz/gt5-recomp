#!/usr/bin/env bash
# Gran Turismo 5 recomp on Linux: the game with your files in this folder (what play.bat does on
# Windows). Build it first with setup.sh in the folder above.
#   bash GT5/play.sh
# Keyboard while no controller is connected:
#   Z = Cross (OK)   X = Circle   A = Square   S = Triangle   Q/W = L1/R1   1/2 = L2/R2
#   arrows = D-pad   Enter = Start   Tab = Select   Esc = quit
#   (other keys: PS3_KEYS, near the end of this file)
# Controllers (DualSense, DualShock 4, Xbox, Steam Deck through Steam Input) go through SDL2.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GAME="$HERE/build-linux/gt5"
if [ ! -x "$GAME" ]; then
    echo "No $GAME yet: run setup.sh in $(dirname "$HERE") first." >&2
    exit 1
fi

export PS3_VFS_ROOT="$HERE/vfs"
export PS3_HDD0_ROOT="$HERE/hdd0"
export PS3_HDD1_ROOT="$HERE/hdd1"
export PS3_DEV_FLASH="$HERE/dev_flash"
export PS3_TITLE="Gran Turismo 5"
# The port's version in the window title (setup.sh notes it in .gt5/version.txt).
if [ -f "$HERE/../.gt5/version.txt" ]; then
    v="$(head -n1 "$HERE/../.gt5/version.txt" | tr -d '\r')"
    v="${v#development build }"
    case "$v" in v*) export PS3_TITLE="Gran Turismo 5 (recomp $v)";; esac
fi
export PS3_VERBOSE=0
# An SPU job manager polls for work while the game loads; it is not stuck.
export SPU_DMA_REPEAT_SECS=100000
# Seven job managers want an SPU each. A PC can spare them; the PS3 had to take turns.
export SPURS_EXTRA_SPUS=2
# GT5's SPU jobs fill holes in the GPU command stream, slowly during loads. Wait for them.
export GCM_PARK_GRACE_MS=600000
# A few timing lines every 5 s in logs/play.err, to see how a real session runs.
export GCM_DRAIN_STAT=1
# What the game received from the controller, also in logs/play.err.
export PAD_TRACE=1
# The controller keeps working if another window takes focus.
export PAD_BACKGROUND=1
# The Vulkan renderer: the game's own shaders (compiled once, then cached in GT5/shadercache), draws
# batched into one submission, no copy of each frame back to the CPU.
export PS3RECOMP_VK_WINDOW=1
export PS3RECOMP_VK_GUEST_PROGRAMS=1
export PS3RECOMP_SPIRV_CACHE="$HERE/shadercache"
export VK_DRAW_BATCH=1
export PS3RECOMP_VK_NO_READBACK=1
# Shaders the game hasn't used before are built on spare CPU cores instead of stopping the game for
# them (a new car or track needs a hundred or more at once: a freeze of up to seconds). The cost: an
# object can be missing for its first few frames on screen. 0 builds them in place, as before.
export PS3RECOMP_VK_ASYNC_SHADERS=1
# Full screen: remove the # from the next line.
# export PS3RECOMP_VK_FULLSCREEN=1
# Resolution: the TV mode the game is told it's on, as on a PS3. 720 = its 720p mode (races drawn at
# 1152x648). 1080 = its 1080p mode (races at 1728x972, sharper menus), for a strong graphics card.
export PS3_VIDEO_MODE=720
# Skip the opening movie: a quicker start. GT TV still plays it. Comment it out to watch it.
export PS3_SKIP_INTRO=1
# Watch mode, for B-Spec races and replays: remove the # and it comes on by itself after 10 s
# without input (draws fewer frames), and goes off the moment you press something.
# export LD_WATCH=1
# Your own keyboard keys: button:key pairs, ',' between pairs, '/' between keys for one button,
# none for no key. Buttons: cross circle square triangle l1 r1 l2 r2 l3 r3 start select up down
# left right, and lstick_up/down/left/right, rstick_up/down/left/right. Keys: A-Z, 0-9, F1-F24,
# Num0-Num9, Space, Enter, Tab, LShift, LCtrl, LAlt, Up, Down, Left, Right, Comma, Mouse4 ... A bound
# button takes only its new keys; GT5 accelerates with Cross, brakes with Square, shifts with R2/L2.
# export PS3_KEYS="cross:W,square:Space,l2:Q,r2:E,circle:LAlt"
# Your own settings, one "export NAME=value" per line, win over the lines above.
[ -f "$HERE/settings.sh" ] && . "$HERE/settings.sh"
# LAN play: GT5_LAN=1 and this PC's address in GT5_LAN_IP (export both in settings.sh). The game's network then
# opens on that address only, the game starts in its LAN mode (Online Race > LAN Battle), signed in with the
# local profile so that players see each other's names, and the other PCs' addresses in GT5_LAN_PEERS (commas
# between them) also get the search for rooms. The name: GT5_LAN_ID, else PS3_USER_NAME's letters, digits, - and
# _ plus "-" and the address's last number. Nothing goes to the internet.
# A room hosted on Linux is found by the PCs that have its address in GT5_LAN_PEERS.
if [ "${GT5_LAN:-}" = "1" ] && [ -n "${GT5_LAN_IP:-}" ]; then
    export PS3_NET_ONLINE=1 PS3_NET_BIND_IP="$GT5_LAN_IP" PS3_NET_PEERS="${GT5_LAN_PEERS:-}" PS3_NP_SIGNED_IN=1
    if [ -z "${GT5_LAN_ID:-}" ] && [ -z "${PS3_NP_ONLINE_ID:-}" ]; then
        n="$(printf '%s' "${PS3_USER_NAME:-}" | tr -cd 'A-Za-z0-9_-')"
        case "$n" in [A-Za-z]*) ;; *) n="Player$n";; esac
        last="${GT5_LAN_IP##*.}"
        GT5_LAN_ID="$(printf '%s' "$n" | cut -c1-$((15 - ${#last})))-$last"
    fi
    [ -n "${GT5_LAN_ID:-}" ] && export PS3_NP_ONLINE_ID="$GT5_LAN_ID"
    export PS3_ARGV="${PS3_ARGV:+$PS3_ARGV;}lanmode"
fi

mkdir -p "$HERE/hdd0" "$HERE/hdd1" "$HERE/logs" "$HERE/shadercache"
cd "$HERE" || exit 1
# Keep the last run's log as play.prev.err, so a problem report can still include it after a restart.
[ -f "$HERE/logs/play.err" ] && cp -f "$HERE/logs/play.err" "$HERE/logs/play.prev.err"
echo "Gran Turismo 5 is starting (logs in $HERE/logs)."
exec "$GAME" "$HERE/input/EBOOT.elf" > "$HERE/logs/play.out" 2> "$HERE/logs/play.err"
