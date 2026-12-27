#!/usr/bin/env python3
"""Build the native X-COM programs: python3 build.py [--asan] [--sdl FOLDER] [geoscape] [tactical] [intro]

Compiles ../PROGRAM/src and ../PROGRAM/port unchanged with gcc -m32, together with host/ (SDL3 in place of the PC).
Everything made goes to build/. No file of the game is needed here; ./play --game FOLDER copies the game for playing.
$CC: another compiler than gcc.
"""
import argparse
import concurrent.futures
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CC = os.environ.get("CC", "gcc")
XCOM = HERE.parent
PROGRAMS = {                    # program: (file in the game folder, its size and checksum (load_image), function that starts it, variables to poll beyond the volatile ones)
    "geoscape": ("UFOEXE/GEOSCAPE.EXE", 382957, 0xbe5b77a6, "main", ()),
    "tactical": ("UFO2EXE/TACTICAL.EXE", 384985, 0xcafa9641, "tactical_main", ()),
    "intro": ("INTRO.EXE", 74314, 0x3ea169a0, "main", ("VblCount",)),
}
FLAGS = """-m32 -std=gnu99 -O2 -g -fno-pie -fvisibility=hidden -D_FILE_OFFSET_BITS=64
    -funsigned-char -fpack-struct=1 -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks
    -ftrivial-auto-var-init=zero -fno-builtin-memcpy -fpermissive -w""".split()
HOST_FLAGS = "-m32 -std=gnu11 -O2 -g -fno-pie -fvisibility=hidden -msse2 -D_FILE_OFFSET_BITS=64 -Wall -Wextra -Wno-parentheses -Wno-address".split()
ASAN = "-fsanitize=address,undefined -fno-sanitize=alignment,shift,bounds,object-size -fsanitize-recover=address -fno-omit-frame-pointer".split()
# Pointers that are used before they are set. In DOS a NULL pointer reads the interrupt vectors at address 0, here it
# would stop the program: it gets the first bytes that DOSBox-X has there instead.
LOW_MEMORY_POINTERS = {"tactical": ("current_unit",)}
NOT_POLLED = {"click_x", "click_y"}     # nothing waits for these, and locals have the same names
NATURAL = {"screen.c"}          # port files whose far pointers must keep their 8 byte entries: no struct packing

# called through host/ instead: {source file: functions}; the original gets the name game_...
HOOKED = {"screen.c": ("copy_screen",)}
HOOKED_IN = {"tactical": {      # host/tactical/hd_hooks.c: what draws or moves pictures, for the high-resolution view
    "screen.c": ("clear_screen",),
    "packed_pictures.c": ("draw_picture_clipped", "draw_tile_clipped"),
    "draw_sprite.c": ("draw_sprite",),
    "draw_small_number.c": ("draw_small_number",),
    "draw_view_window.c": ("draw_view_window",),
    "draw_view_cells.c": ("draw_view_cells",),
    "scroll_view.c": tuple("scroll_view_" + d for d in "left right down up left_down right_down left_up right_up".split()),
    "copy_rect_to_screen.c": ("copy_rect_to_screen",),
    "copy_screen_range.c": ("copy_screen_range",),
    "video.c": ("show_rectangle",),
    "save_block_from_screen.c": ("save_block_from_screen",),
    "copy_block_to_screen.c": ("copy_block_to_screen",),
    "draw_box.c": ("draw_box",),
    "draw_nested_frame.c": ("draw_nested_frame",),
    "play_dimmed_sprite_anim.c": ("play_dimmed_sprite_anim",),
    "draw_humanoid.c": ("draw_humanoid",),      # whose picture it is
    "draw_map_entry.c": ("draw_map_entry",),
    "unpack_picture.c": ("unpack_picture",),    # from here on hd_panel.c: panel, screens, menus
    "glyphs.c": ("draw_small_glyph", "draw_large_glyph"),
    "unpack_rle_rows.c": ("unpack_rle_rows",),
    "draw_unit_bars.c": ("draw_unit_bars",),
    "fill_band_rows.c": ("draw_stat_page",),
    **{f + ".c": (f,) for f in "draw_button draw_option_box draw_ring_panel draw_number_boxes draw_status_band darken_mode_block "
       "shade_buffer_rect shade_screen_rect draw_unit_marks copy_tile_transparent copy_grid_to_screen draw_tile_masked".split()},
}, "geoscape": {                # host/geoscape/hd_hooks.c
    "screen.c": ("clear_screen",),
    "glyphs.c": ("draw_small_glyph", "draw_large_glyph"),
    "draw_text_centred.c": ("draw_text_centred",),
    "draw_sprite.c": ("draw_sprite",),
    "unpack_picture.c": ("unpack_picture",),
    "copy_picture_to_buffer.c": ("copy_picture_to_buffer",),
    "draw_box.c": ("draw_box",),
    "draw_button.c": ("draw_button",),
    "invert_button_box.c": ("invert_button_box",),
    "reverse_box_pixels.c": ("reverse_box_pixels",),
    "darken_rect.c": ("darken_rect",),
    "video.c": ("show_rectangle",),
    "draw_shaded_block.c": ("draw_shaded_block",),
    "draw_stats_panel.c": ("draw_stats_panel",),
    "refresh_globe_layers.c": ("refresh_globe_layers",),
    "draw_cities.c": ("draw_cities",),
    "draw_slot_markers.c": ("draw_slot_markers",),
    "draw_graph.c": ("draw_graph",),
    "line_setup.c": ("line_setup",),
    "draw_link_window.c": ("draw_link_window",),
}}


def hooked(prog, name):
    """-D options for one source file"""
    return [f"-D{f}=game_{f}" for f in (*HOOKED.get(name, ()), *HOOKED_IN.get(prog, {}).get(name, ()))]


def run(cmd):
    r = subprocess.run([str(c) for c in cmd], capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr


def write(path, text):
    """only when it changed, so that nothing is compiled again for no reason"""
    if not path.exists() or path.read_text() != text:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)


def variables(prog):
    """{name: address} from the comments of globals.h and port/, and {port file: {name: other name}}: a file of port/
    may use a name for something else than globals.h does"""
    out, renamed = {}, {}
    d = XCOM / prog
    for f in [d / "include/globals.h", d / "include/types.h", *sorted((d / "port").glob("*.[ch]"))]:
        for m in re.finditer(r"^extern\s([^;]*);[ \t]*(?:/\*\s*@([0-9a-f]{8}))?", f.read_text(), re.M):
            decl, at = m.groups()
            if re.search(r"\w\s*\([^*]", decl) and not re.search(r"\(\s*\*", decl):
                continue                                    # a function
            fp = re.search(r"\(\s*\*\s*(\w+)", decl)
            name = fp.group(1) if fp else re.search(r"(\w+)\s*(\[[^\]]*\]\s*)*$", decl).group(1)
            if not at:
                x = re.fullmatch(r"DAT_([0-9a-f]{8})", name)
                if not x:
                    sys.exit(f"{f}: no address for {name}")
                at = x.group(1)
            if out.setdefault(name, int(at, 16)) != int(at, 16):
                if f.suffix != ".c":
                    sys.exit(f"{f}: two addresses for {name}")
                renamed.setdefault(f.name, {})[name] = f"{name}_{at}"
                out[f"{name}_{at}"] = int(at, 16)
    return out, renamed


def generate(prog, out):
    exe, size, checksum, _entry, more = PROGRAMS[prog]
    names, renamed = variables(prog)
    write(out / "variables.s", "".join(f".globl {n}\n.hidden {n}\n.set {n}, {a:#x}\n" for n, a in sorted(names.items()))
          + '.section .note.GNU-stack,"",@progbits\n')
    text = (XCOM / prog / "include/globals.h").read_text()
    polled = [n for n in re.findall(r"^extern volatile [^;]*?(\w+);", text, re.M) if n not in NOT_POLLED] + list(more)
    write(out / "polled.h", "".join(f"#define {n} POLLED({n})\n" for n in polled))
    protos = (XCOM / prog / "include/protos.h").read_text()
    write(out / "tags.h", "".join(f"struct {t};\n" for t in sorted(set(re.findall(r"struct (\w+)", protos)))))
    shared, statics = set(re.findall(r"(\w+)\([^;]*;", protos)), {}
    for f in sorted((XCOM / prog / "src").glob("*.c")):
        own = [n for n in re.findall(r"^static [^;={(]*?(\w+)\(", f.read_text(), re.M) if n in shared]
        if own:
            statics[f.name] = out / f"own_{f.stem}.h"
            write(statics[f.name], "".join(f"#define {n} own_{n}\n" for n in sorted(set(own))))
    write(out / "image_info.c", '#include "host.h"\nconst struct image_info image_info = '
          f'{{"{exe}", {size}, {checksum:#x}}};\n'
          + "void *const low_memory_pointers[] = {"
          + "".join(f"(void *){names[n]:#x}, " for n in LOW_MEMORY_POINTERS.get(prog, ())) + "NULL};\n")
    return renamed, statics


def compile_all(jobs):
    """[(command, source, object)] -> False when one fails"""
    todo = []
    for cmd, src, obj in jobs:
        dep = obj.with_suffix(".d")
        stamp = obj.with_suffix(".cmd")
        line = shlex.join(map(str, cmd))
        fresh = obj.exists() and dep.exists() and stamp.exists() and stamp.read_text() == line
        if fresh:
            t = obj.stat().st_mtime
            files = dep.read_text().replace("\\\n", " ").split(":", 1)[1].split()
            fresh = all(os.path.exists(f) and os.path.getmtime(f) <= t for f in files)
        if not fresh:
            todo.append((cmd, src, obj, stamp, line))

    def one(j):
        cmd, src, obj, stamp, line = j
        obj.parent.mkdir(parents=True, exist_ok=True)
        rc, log = run([*cmd, "-MD", "-c", src, "-o", obj])
        if not rc:
            stamp.write_text(line)
        return rc, src, log
    ok = True
    with concurrent.futures.ThreadPoolExecutor(5) as pool:
        for rc, src, log in pool.map(one, todo):
            if log.strip():
                print(f"-- {src}\n{log[:3000]}")
            ok &= not rc
    return ok


def build(prog, asan, folder, sdl=None):
    out = folder / (prog + ("-asan" if asan else ""))
    renamed, statics = generate(prog, out)
    d = XCOM / prog
    extra = ASAN if asan else []
    entry = PROGRAMS[prog][3]
    game = [CC, *FLAGS, *extra, f"-D{entry}=game_main", "-include", HERE / "include/dos.h", "-iquote", HERE / "include",
            "-iquote", out, "-I", HERE / "include", "-I", d / "include", "-I", d / "port"]
    jobs = []
    for f in [*sorted((d / "src").glob("*.c")), *sorted((d / "port").glob("*.c"))]:
        cmd = [c for c in game if not (f.name in NATURAL and f.parent.name == "port" and str(c).startswith("-fpack"))]
        if f.parent.name == "port":
            cmd += [f"-D{a}={b}" for a, b in renamed.get(f.name, {}).items()]
        elif f.name in statics:
            cmd.append(f'-DOWN_STATICS="{statics[f.name].name}"')
        cmd += hooked(prog, f.name)
        jobs.append((cmd, f, out / f.parent.name / (f.stem + ".o")))
    host = [CC, *HOST_FLAGS, *extra, *(["-I", sdl / "include"] if sdl else []), "-I", HERE / "host", "-idirafter", HERE / "include"]      # the last one for the types of the game
    for f in [*sorted((HERE / "host").glob("*.c")), *sorted((HERE / "host" / prog).glob("*.c")), out / "image_info.c"]:
        jobs.append((host, f, out / "host" / (f.stem + ".o")))
    for f in sorted((HERE / "third_party/emu8950").glob("*.c")):
        jobs.append(([*host, "-w"], f, out / "host" / (f.stem + ".o")))
    if not compile_all(jobs):
        return False
    objects = [o for _c, _s, o in jobs]
    exe = folder / ("xcom-" + out.name)
    rc, log = run([CC, "-m32", "-no-pie", "-g", *extra, "-o", exe.with_suffix(".new"), *objects, "-x", "assembler", out / "variables.s",
                   "-x", "none", *([sdl / "lib/libSDL3.a", "-ldl"] if sdl else ["-lSDL3"]), "-lm", "-lpthread"])
    if not rc:
        os.replace(exe.with_suffix(".new"), exe)        # the game may be running
    print(log[:6000] if rc else f"{exe}: built")
    return not rc


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("programs", nargs="*")
    a.add_argument("--asan", action="store_true", help="with the address and undefined behaviour checks of gcc")
    a.add_argument("--sdl", type=Path, help="folder with a static 32-bit SDL3 (build_sdl.sh) instead of the one of the system")
    a.add_argument("--build", type=Path, default=HERE / "build", help="where everything made goes")
    a = a.parse_args()
    if wrong := set(a.programs) - set(PROGRAMS):
        sys.exit(f"no such program: {', '.join(sorted(wrong))}")
    os.nice(5)
    return not all([build(p, a.asan, a.build.resolve(), a.sdl and a.sdl.resolve()) for p in a.programs or PROGRAMS])


if __name__ == "__main__":
    sys.exit(main())
