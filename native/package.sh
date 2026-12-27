#!/bin/bash
# package.sh FILE.tar.gz [SDL_FOLDER] : the built programs, ready to unpack and play (with the player's own copy of the game)
set -euo pipefail
here=$(dirname "$(readlink -f "$0")"); to=$(readlink -f "$(dirname "$1")")/$(basename "$1"); sdl=${2:+$(readlink -f "$2")}
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT; d=$work/xcom-native; mkdir "$d"
for p in geoscape tactical intro; do "${STRIP:-strip}" -o "$d/xcom-$p" "$here/build/xcom-$p"; done
cp "$here/play" "$here/README.md" "$d/"
[ -z "$sdl" ] || cp "$sdl/share/licenses/SDL3/LICENSE.txt" "$d/LICENSE-SDL3.txt"
cp "$here/third_party/emu8950/LICENSE" "$d/LICENSE-emu8950.txt"
chmod 755 "$d"/xcom-* "$d/play"
tar -C "$work" --owner=0 --group=0 --numeric-owner --sort=name -czf "$to" xcom-native
