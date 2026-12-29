#!/usr/bin/env bash
# Install Watcom C/C++ 9.5 with its own installer in headless DOSBox. Run inside the sandbox:
#   tools/box tools/sandbox.sh --rw build/install -- tools/install_toolchain.sh
# The installer's questions are pre-answered in a working copy of INSTALL.SCR.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
work=build/install

mkdir "$work/SRC"
for n in 01 02 03 04 05 06 07 08 09 10; do
    find "toolchain/unpacked/disk$n" -maxdepth 1 -type f ! -name EA ! -name WP -exec cp --preserve=timestamps -t "$work/SRC" {} +
done

answers='wcc=y wpp=y doshost=y os2host=n nthost=y dosx=y pls=y ecs=y dos4g=y ads=n win3tgt=y
         wex=n doc=n penw=n os2tgt=y nttgt=y nlm=n help=n wprof=n pen=n clibexam=n'
edits=()
for answer in $answers; do
    edits+=(-e "s/^(if %[a-z0-9]+ )?ask ${answer%=*} .*/set ${answer%=*} ${answer#*=}\r/")
done
sed -E "${edits[@]}" toolchain/unpacked/disk01/INSTALL.SCR > "$work/SRC/INSTALL.SCR"
if grep -qE '(^| )ask ' "$work/SRC/INSTALL.SCR"; then
    echo 'install_toolchain.sh: an installer question has no answer' >&2
    exit 1
fi

cat > "$work/dosbox.conf" <<'CONF'
[dosbox]
captures=capture
[cpu]
core=dynamic
cycles=max
[autoexec]
mount c .
mount a SRC -t floppy
c:
A:\INSTALL A: C:\WATCOM\
echo done > C:\FINISHED
exit
CONF
cd "$work"
# The screen goes to screen.png every few seconds, so a waiting prompt can be read.
mkdir -p -m 1777 /tmp/.X11-unix
Xvfb :99 -screen 0 800x600x24 -extension GLX > xvfb.log 2>&1 &
xvfb=$!
trap 'kill "$xvfb" 2>/dev/null || true' EXIT
export DISPLAY=:99 SDL_AUDIODRIVER=dummy SDL12COMPAT_OPENGL_SCALING=0 SDL_RENDER_DRIVER=software SDL_FRAMEBUFFER_ACCELERATION=0
sleep 2
timeout "${HST_INSTALL_SECONDS:-900}" dosbox -conf dosbox.conf > dosbox.log 2>&1 &
dosbox=$!
# The installer asks one question of its own: "Do you wish to continue (y/n)?"
sleep 10
xdotool type y 2>/dev/null || true
sleep 1
xdotool key Return 2>/dev/null || true
# Each "Insert disk N" prompt needs only Enter, because drive A: holds the files of all disks.
while kill -0 "$dosbox" 2>/dev/null; do
    sleep 5
    xdotool key Return 2>/dev/null || true
    xdotool key ctrl+F5 2>/dev/null || true
done
test -f FINISHED
