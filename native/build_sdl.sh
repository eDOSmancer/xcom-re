#!/bin/bash
# build_sdl.sh FOLDER : a static 32-bit SDL3 for build.py --sdl FOLDER, for systems that have none (3.4 or later is needed: SDL_LoadPNG).
# X11, Wayland, OpenGL and the sound servers are looked for when the game starts, so one program runs on many systems.
set -euo pipefail
version=3.4.14
sha256=30d4aa2b3037718142b32dffd4e72f917ebb6cc5227150e7bb9c45efb2153aeb
mkdir -p "$1"; to=$(readlink -f "$1"); work=$(mktemp -d); trap 'rm -rf "$work"' EXIT; cd "$work"
curl -sfL --retry 3 -o sdl.tar.gz "https://github.com/libsdl-org/SDL/releases/download/release-$version/SDL3-$version.tar.gz"
echo "$sha256  sdl.tar.gz" | sha256sum -c -
tar xzf sdl.tar.gz
export PKG_CONFIG_LIBDIR=/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig
cmake -S "SDL3-$version" -B b -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$to" -DCMAKE_INSTALL_LIBDIR=lib \
    -DCMAKE_C_COMPILER="${CC:-gcc}" -DCMAKE_C_FLAGS="-m32 -msse2" -DCMAKE_SYSTEM_PROCESSOR=i686 -DCMAKE_LIBRARY_ARCHITECTURE=i386-linux-gnu \
    -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_CAMERA=OFF -DSDL_UNIX_CONSOLE_BUILD=OFF
cmake --build b
cmake --install b
