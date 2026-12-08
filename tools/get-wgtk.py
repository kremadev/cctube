#!/usr/bin/env python3
"""Download GTK4 and libmpv for Windows (MSYS2 ucrt64) and their dependencies into lib/wgtk."""
import hashlib, io, pathlib, re, shutil, subprocess, tarfile, urllib.request

REPO = "https://repo.msys2.org/mingw/ucrt64/"
ROOT = pathlib.Path(__file__).resolve().parent.parent / "lib" / "wgtk"
CACHE = ROOT / "cache"


def fetch(name):
    with urllib.request.urlopen(REPO + name) as r:
        return r.read()


def database():
    pkgs, provides = {}, {}
    raw = subprocess.run(["bsdtar", "-cf", "-", "--format=ustar", "@-"],
                         input=fetch("ucrt64.db"), capture_output=True, check=True).stdout
    with tarfile.open(fileobj=io.BytesIO(raw)) as db:
        for m in db:
            if not m.name.endswith("/desc"):
                continue
            f = {}
            for block in db.extractfile(m).read().decode().split("\n\n"):
                lines = block.strip().split("\n")
                f[lines[0].strip("%")] = lines[1:]
            name = f["NAME"][0]
            pkgs[name] = f
            for p in f.get("PROVIDES", []):
                provides.setdefault(p.split("=")[0], name)
    return pkgs, provides


def main():
    pkgs, provides = database()
    todo, seen = ["mingw-w64-ucrt-x86_64-gtk4", "mingw-w64-ucrt-x86_64-mpv"], set()
    while todo:
        dep = re.split(r"[<>=]", todo.pop())[0]
        name = dep if dep in pkgs else provides.get(dep)
        if name is None:
            print(f"skipping {dep}: not in the ucrt64 repo")
        elif name not in seen:
            seen.add(name)
            todo += pkgs[name].get("DEPENDS", [])

    CACHE.mkdir(parents=True, exist_ok=True)
    shutil.rmtree(ROOT / "ucrt64", ignore_errors=True)
    for i, name in enumerate(sorted(seen), 1):
        file = pkgs[name]["FILENAME"][0]
        path = CACHE / file
        data = path.read_bytes() if path.exists() else fetch(file)
        if hashlib.sha256(data).hexdigest() != pkgs[name]["SHA256SUM"][0]:
            raise SystemExit(f"checksum mismatch: {file}")
        path.write_bytes(data)
        print(f"[{i}/{len(seen)}] {file}")
        subprocess.run(["bsdtar", "-xf", str(path), "-C", str(ROOT), "--exclude", ".*"], check=True)

    # pacman normally does this after installing
    subprocess.run(["glib-compile-schemas", str(ROOT / "ucrt64/share/glib-2.0/schemas")], check=True)


if __name__ == "__main__":
    main()
