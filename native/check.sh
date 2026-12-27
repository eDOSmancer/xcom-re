#!/bin/bash
# check.sh [FOLDER] : what can be checked without the game: the programs are there, need only the C library,
# start, and ask for the game (which the player must have)
d=${1:-$(dirname "$(readlink -f "$0")")/build}; d=$(readlink -f "$d"); bad=0; empty=$(mktemp -d); trap 'rmdir "$empty"' EXIT
for p in geoscape tactical intro; do
    file "$d/xcom-$p" | grep -q "ELF 32-bit.*80386" || { echo "$p: not a 32-bit program"; bad=1; }
    needs=$(readelf -d "$d/xcom-$p" | sed -n 's/.*NEEDED.*\[\(.*\)\]/\1/p' | grep -vE '^(libc|libm|libdl|libpthread|ld-linux)\.so' )
    [ -z "$needs" ] || { echo "$p: needs $needs"; bad=1; }
    says=$(cd "$empty" && SDL_VIDEO_DRIVER=dummy SDL_AUDIO_DRIVER=dummy timeout 20 "$d/xcom-$p" 0 2>&1); code=$?
    echo "$p: code $code: $says"
    [ $code -eq 1 ] && [[ $says == *"not found: start in a game folder"* ]] || bad=1
done
exit $bad
