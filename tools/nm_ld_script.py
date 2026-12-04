#!/usr/bin/env python3
"""Make a linker script suitable for a NONMATCHING build from splat's script.

Splat's script lists, for every object, the exact input sections it has in the
matching build, and ends with `/DISCARD/ { *(*); }`.  A NONMATCHING body can add
a section the script does not list (typically .rodata or .bss in a file that had
none), and the link then fails with "defined in discarded section".

This tool rewrites the build root in object paths (build/us -> --build-root) and,
inside every output section that has a TEXT/RODATA/DATA/BSS region, adds one line
per object that belongs to the segment but was not listed for that region, just
before the region's END marker:

    <object>(.rodata .rodata.* .rdata .rdata.*);

"Belongs to the segment" means the object is listed somewhere in that segment's
output sections (.foo and .foo_bss are one segment).  Only such objects are
extended, so nothing is pulled into a segment it does not belong to (which would
move code or data out of its overlay's VRAM range); archive members are left
alone.

Usage: nm_ld_script.py --build-root build/us-nm [--src-root build/us] IN OUT
"""

import argparse
import re
import sys

SECTION_LINE = re.compile(r"^(\s*)([^\s()]+)\(([^)]*)\);\s*$")
MARKER = re.compile(r"^\s*(\w+)_(TEXT|RODATA|DATA|BSS)_(START|END) = \.;\s*$")
OUTPUT_SECTION = re.compile(r"^\s*\.(\w+)\b.*:\s*(?:AT\(|SUBALIGN\()")

# Input sections an object may gain in a NONMATCHING build, per region.
REGION_SECTIONS = {
    "TEXT": [".text", ".text.*", ".sdata", ".lit4"],
    "RODATA": [".rodata", ".rodata.*", ".rdata", ".rdata.*"],
    "DATA": [".data", ".data.*", ".sdata"],
    "BSS": [".bss", ".bss.*", ".sbss", ".scommon", "COMMON"],
}


def segment_of(name: str) -> str:
    for suffix in ("_bss", "_header"):
        if name.endswith(suffix):
            return name[: -len(suffix)]
    return name


def is_object(path: str) -> bool:
    """Object files we may extend. Archive members (x.a:y.o) are left alone."""
    return ".a:" not in path and ".a(" not in path


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build-root", default="build/us")
    ap.add_argument("--src-root", default="build/us",
                    help="build root already used in the paths of the script")
    ap.add_argument("infile")
    ap.add_argument("outfile")
    args = ap.parse_args()

    with open(args.infile, "r", encoding="utf-8") as f:
        lines = f.read().splitlines()

    src_prefix = args.src_root.rstrip("/") + "/"
    dst_prefix = args.build_root.rstrip("/") + "/"
    if src_prefix != dst_prefix:
        lines = [l.replace(src_prefix, dst_prefix) for l in lines]

    # Walk the script, recording for each output section its segment and the
    # objects it lists.  `section_of_line` maps a line index to that section.
    section_of_line = {}
    section_segment = []
    section_objects = []
    depth = 0
    pending_name = None
    current = None
    for i, line in enumerate(lines):
        stripped = line.strip()
        m = OUTPUT_SECTION.match(line)
        if m:
            pending_name = m.group(1)
        if stripped == "{":
            depth += 1
            if depth == 2:
                section_segment.append(segment_of(pending_name or ""))
                section_objects.append(set())
                current = len(section_objects) - 1
        elif stripped == "}":
            depth -= 1
            if depth <= 1:
                current = None
        elif depth == 2 and current is not None:
            section_of_line[i] = current
            sm = SECTION_LINE.match(line)
            if sm:
                section_objects[current].add(sm.group(2))

    # Objects belonging to each segment.
    segment_objects = {}
    for seg, objs in zip(section_segment, section_objects):
        segment_objects.setdefault(seg, set()).update(objs)

    # Emit, inserting the missing lines before each region's END marker.
    out = []
    region = None
    seen = set()
    for i, line in enumerate(lines):
        stripped = line.strip()
        sec = section_of_line.get(i)
        if sec is None:
            if stripped == "}":
                region = None
            out.append(line)
            continue

        sm = SECTION_LINE.match(line)
        mk = MARKER.match(line)
        if mk:
            kind = mk.group(2)
            if mk.group(3) == "START":
                region = kind
                seen = set()
            elif region == kind:
                secs = " ".join(REGION_SECTIONS[kind])
                for obj in sorted(segment_objects[section_segment[sec]]):
                    if obj not in seen and is_object(obj):
                        out.append(f"        {obj}({secs});")
                region = None
                seen = set()
        elif sm and region is not None:
            seen.add(sm.group(2))

        out.append(line)

    with open(args.outfile, "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
