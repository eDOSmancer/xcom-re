#!/usr/bin/env python3
"""Rebuild GEOSCAPE.EXE, TACTICAL.EXE and INTRO.EXE from the sources in this folder.

    python3 build.py --game FOLDER [--fw FOLDER] [--out FOLDER] [geoscape] [tactical] [intro]

--game: a folder with the original programs, searched with its subfolders. Data and library code come from them.
--fw:   the re-fw framework (default: $REFW, or ../re-fw); its paths.toml must name the Watcom compilers.
"""
import argparse
import csv
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
PROGRAMS = ("geoscape", "tactical", "intro")


def original(folder, name, sha):
    """the original program of that name with the right contents"""
    found = [f for f in Path(folder).rglob("*") if f.name.upper() == name and f.is_file()]
    for f in found:
        if hashlib.sha256(f.read_bytes()).hexdigest() == sha:
            return f
    sys.exit(f"{name}: " + ("found, but it is another version" if found else f"not found in {folder}"))


def prepare(name, exe, work):
    """a project of the framework: our sources, and what can be read from the original program"""
    from refw.objfmt.le import Le
    from refw.project import Project
    shutil.rmtree(work, ignore_errors=True)
    shutil.copytree(HERE / name, work)
    (work / "import").mkdir()
    le = Le(exe.read_bytes())
    with open(work / "import/memory.jsonl", "w") as w:
        for a, b, x in le.objects:
            w.write(json.dumps({"addr": a, "exec": x, "bytes": bytes(b).hex()}) + "\n")
    places = sorted(a for a, (k, _t) in le.fixups.items() if k == 7)
    rows = list(csv.DictReader(open(HERE / name / "functions.tsv"), delimiter="\t", quoting=csv.QUOTE_NONE))
    with open(work / "import/functions.jsonl", "w") as w:
        for r in rows:
            a, n = int(r["address"], 16), int(r["size"])
            w.write(json.dumps({"addr": a, "name": r["name"], "size": n, "kind": r["kind"],
                                "relocs": [p - a for p in places if a <= p < a + n]}) + "\n")
    (work / "import/fixups.json").write_text(json.dumps(places))
    p = Project(work)
    with p.db:
        p.db.executemany(
            "insert into func(addr,name,size,kind,unit,status,flagset,source,proto,proto_ok) values(?,?,?,?,?,?,?,?,?,1)",
            [(int(r["address"], 16), r["name"], int(r["size"]), r["kind"], int(r["address"], 16), r["status"],
              r["options"], r["source"] or None, r["prototype"] or None) for r in rows])


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("programs", nargs="*", metavar="program", help=", ".join(PROGRAMS))
    a.add_argument("--game", required=True)
    a.add_argument("--fw", default=os.environ.get("REFW") or HERE.parent / "re-fw")
    a.add_argument("--out", default=HERE / "build")
    a = a.parse_args()
    if wrong := set(a.programs) - set(PROGRAMS):
        sys.exit(f"no such program: {', '.join(sorted(wrong))}")
    fw, out = Path(a.fw).resolve(), Path(a.out).resolve()
    if not (fw / "refw/rebuild.py").exists():
        sys.exit(f"no re-fw framework in {fw}: use --fw")
    sys.path.insert(0, str(fw))
    bad = 0
    for name in a.programs or PROGRAMS:
        want = tomllib.loads((HERE / name / "project.toml").read_text())["original"]
        exe, work = original(a.game, want["file"], want["sha256"]), out / "work" / name
        prepare(name, exe, work)
        print(f"== {name}", flush=True)
        bad |= subprocess.run([str(fw / "bin/re"), "port", "build", str(exe), "-o", str(out / want["file"])],
                              cwd=work).returncode
    return bad


if __name__ == "__main__":
    sys.exit(main())
