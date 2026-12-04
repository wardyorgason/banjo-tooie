#!/usr/bin/env python3
"""Make a linker script suitable for a NONMATCHING build from splat's script.

Splat's script lists, for every object, the exact input sections it has in the
matching build, and ends with `/DISCARD/ { *(*); }`.  A NONMATCHING body can add
a section the script does not list (typically .rodata or .bss in a file that had
none), and the link then fails with "defined in discarded section".

This tool rewrites the build root in object paths (build/us -> --build-root) and,
inside every output section that has a TEXT/RODATA/DATA/BSS region, adds one line
per object of that section that was not listed for that region, just before the
region's END marker:

    <object>(.rodata .rodata.* .rdata .rdata.*);

Only objects already listed in the same output section are extended, so a new
section lands inside its own region and nothing is pulled into a segment it does
not belong to (which would move code or data out of its overlay's VRAM range).
Archive members and splat's own wildcard entries are left alone.

Usage: nm_ld_script.py --build-root build/us-nm [--src-root build/us] IN OUT
"""

import argparse
import re
import sys

SECTION_LINE = re.compile(r"^(\s*)([^\s()]+)\(([^)]*)\);\s*$")
MARKER = re.compile(r"^\s*(\w+)_(TEXT|RODATA|DATA|BSS)_(START|END) = \.;\s*$")

# Input sections an object may gain in a NONMATCHING build, per region.
REGION_SECTIONS = {
    "TEXT": [".text", ".text.*", ".sdata", ".lit4"],
    "RODATA": [".rodata", ".rodata.*", ".rdata", ".rdata.*"],
    "DATA": [".data", ".data.*", ".sdata"],
    "BSS": [".bss", ".bss.*", ".sbss", ".scommon", "COMMON"],
}


def is_object(path: str) -> bool:
    """Object files we may extend. Archive members (x.a:y.o) and splat's own
    wildcard entries (`*(.data)` in bin segments) are left alone."""
    return (
        ".a:" not in path
        and ".a(" not in path
        and not path.startswith("*")
    )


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

    # Walk the script, recording for each output section the objects it lists.
    # `section_of_line` maps a line index to the output section holding it.
    section_of_line = {}
    objects_in_section = []
    depth = 0
    current = None
    for i, line in enumerate(lines):
        stripped = line.strip()
        if stripped == "{":
            depth += 1
            if depth == 2:
                objects_in_section.append(set())
                current = len(objects_in_section) - 1
        elif stripped == "}":
            depth -= 1
            if depth <= 1:
                current = None
        elif depth == 2 and current is not None:
            section_of_line[i] = current
            sm = SECTION_LINE.match(line)
            if sm:
                objects_in_section[current].add(sm.group(2))

    # Emit, inserting the missing lines before each region's END marker.
    # Only objects already listed in the *same* output section are extended, so
    # a new .rodata/.bss lands inside its own region and never in a bin
    # segment's header block (which would move data out of its overlay).
    out = []
    region = None
    seen = set()
    section_objects = set()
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
                section_objects = objects_in_section[sec]
            elif region == kind:
                secs = " ".join(REGION_SECTIONS[kind])
                for obj in sorted(section_objects):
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
