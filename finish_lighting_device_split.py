#!/usr/bin/env python3
"""Finish the independent cone migration on a local PulSar checkout.
Also removes the superseded 12V generic mini board if it is still present.
Run after pulling the new device definitions. No network access is used.
"""
from pathlib import Path
import argparse
import re
import subprocess
import sys

BASES = (
    "DEVICE_TESTBED__LGT__MAPPING__CONE_V",
    "DEVICE_TESTBED__LGT__MAPPING__CONE_H",
    "DEVICE_TESTBED__LGT__MAPPING__CONE_H_ESP32S3",
)
OLD12V = "DEVICE_TESTGROUP__LIGHTING_EFFECTS__ESP32S3_12V_GENERIC_01"
HDR = "code/0_ConfigUser/Secret/01_DevelopingByTypes/FirmwareGroup_LightingEffects.h"
SORT = "code/0_ConfigUser/Secret/01_DevelopingByTypes/SORT_FirmwareGroup_LightingEffects.h"
NEW = "code/0_ConfigUser/Secret/01_DevelopingByTypes/FirmwareGroup_LightingMapping.h"
TEMPLATE = "code/0_ConfigUser/Secret/06_TemplateBuilds_From_INI/TemplateBase__Lighting.h"
INI = "build_ini/platformio27__testbeds__lighting.ini"
OLDINI = "platformio_lgt.ini"

def remove_device(text, name):
    start = re.search(r"^#ifdef[ \t]+" + re.escape(name) + r"[ \t]*$", text, re.M)
    if not start:
        return text
    depth = 0
    for m in re.finditer(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|endif)\b[^\n]*(?:\n|$)", text[start.start():], re.M):
        depth += -1 if m.group(1) == "endif" else 1
        if depth == 0:
            end = start.start() + m.end()
            return text[:start.start()] + text[end:]
    raise ValueError(f"Unclosed definition: {name}")

def change_flags(text):
    for name in BASES:
        for mode in ("1D", "2D"):
            expr = r"^([ \t]*)-D[ \t]+" + re.escape(name) + r"[ \t]*\n[ \t]*-D[ \t]+" + re.escape(name + "__OPTION__" + mode) + r"[ \t]*$"
            text, n = re.subn(expr, lambda m: m.group(1) + "-D " + name + "_" + mode, text, flags=re.M)
            if n != 1 and not (n == 0 and re.search(r"^[ \t]*-D[ \t]+" + re.escape(name + "_" + mode) + r"[ \t]*$", text, re.M)):
                raise ValueError(f"Expected exactly one {name} {mode} selector")
        if re.search(r"^[ \t]*-D[ \t]+" + re.escape(name) + r"(?:[ \t]*$|__OPTION__)", text, re.M):
            raise ValueError(f"Legacy selector remains: {name}")
    return text

def remove_old_env(text):
    return re.sub(r"^\[env:tg_lgt__esp32s3_12v_generic_01\][^\n]*(?:\n|$)[\s\S]*?(?=^\[|\Z)", "", text, flags=re.M)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--commit", action="store_true")
    args = parser.parse_args()
    if args.check and args.commit:
        parser.error("--check and --commit cannot be combined")
    root = Path(subprocess.check_output(["git", "rev-parse", "--show-toplevel"], text=True).strip())
    def git(*args):
        return subprocess.check_output(["git", "-C", str(root), *args], text=True)
    def read(path):
        raw = (root / path).read_bytes()
        return raw, raw.decode("utf-8").replace("\r\n", "\n")
    new = read(NEW)[1]
    for name in BASES:
        for mode in ("1D", "2D"):
            if f"#ifdef {name}_{mode}\n" not in new:
                sys.exit("Pull the committed standalone cone header before running.")
    if "#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_12V_4CH" not in read(TEMPLATE)[1]:
        sys.exit("Pull the new reusable 12V board template before running.")
    edits = {}
    for path in (HDR, SORT, INI, OLDINI):
        raw, text = read(path)
        updated = text
        if path in (HDR, SORT):
            for name in (*BASES, OLD12V):
                updated = remove_device(updated, name)
            if path == HDR:
                updated = re.sub(r"/\*\*[^\n]*\n[ \t]*\* 04 \| PIXEL MAPPING - CONE TESTBEDS\n[\s\S]*?\*/\n", "", updated, count=1)
        elif path == INI:
            updated = change_flags(text)
        else:
            updated = remove_old_env(text)
        if updated != text:
            if git("status", "--porcelain", "--", path):
                sys.exit(f"Local edits in {path}; no files changed.")
            data = updated.encode("utf-8")
            if b"\r\n" in raw and b"\n" not in raw.replace(b"\r\n", b""):
                data = data.replace(b"\n", b"\r\n")
            edits[path] = data
    if args.commit and git("diff", "--cached", "--name-only"):
        sys.exit("Staged changes present; no files changed.")
    if not edits:
        print("Cleanup already complete.")
        return
    print("Files to update:")
    for path in edits:
        print(path)
    if args.check:
        return
    for path, data in edits.items():
        (root / path).write_bytes(data)
    subprocess.run(["git", "-C", str(root), "diff", "--check", "--", *edits], check=True)
    if args.commit:
        subprocess.run(["git", "-C", str(root), "add", "--", *edits], check=True)
        subprocess.run(["git", "-C", str(root), "commit", "-m", "Remove compound cone selectors and superseded 12V template", "--", *edits], check=True)
    else:
        print("Updated; review git diff before committing.")

if __name__ == "__main__":
    main()
