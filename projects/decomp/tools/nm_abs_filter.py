#!/usr/bin/env python3
"""Prepare asm data files for a NONMATCHING build: raw core addresses and jump tables.

Splat only replaces a word with a symbol when the value is exactly a symbol, so
pointers into the middle of a core2 table are left as plain `.word 0x8011A220`.
In a NONMATCHING build core2 (text, data, rodata, bss) and core1 data move, so
those words keep pointing at the matching build's layout.  Splat also keeps
core1/core2 jump tables as `.word .L8008E2E0` labels that only function .s files
define; a function written in C in this build has no .s, so the label is
undefined and the link fails.

This tool copies each given .s file to <out-root>/<path> and applies two
rewrites, both keeping the size of every word:

1. Jump tables (tools/nm_jtbl_filter.py, merged here so one rule can cover a
   file that needs both).  Every `.word .L<addr>` whose label is not defined by
   a GLOBAL_ASM function that is still active in this build becomes `.word 0`.

2. Absolutes (overlay data only).  Every `.word 0x80XXXXXX` that is 4-aligned
   and lies in a region that moves becomes `.word <symbol> + 0x<offset>`, where
   <symbol> is the nearest symbol at or below the value in the MATCHING map
   (build/us/banjotooie_decompressed.map) inside the same map section, provided
   it is a global (linkable) symbol.

Only data regions are rewritten for absolutes.  A raw word in core2/core1 *text*
is a bit mask, not a pointer: every 4-aligned one sits at offset +0x3C of an
actor record, which is ActorData.unk3Cw, the collision mask tested against
0x80000000 in func_80102FA0 and func_80108658.  Function pointers are already
symbols.  Those words, unaligned values and values with no usable symbol are
left unchanged and listed once, with a count.

The output is only rewritten when its content changes, so make does not
reassemble needlessly.

Usage: nm_abs_filter.py --map build/us/banjotooie_decompressed.map
                        [--elf build/us/banjotooie_decompressed.elf]
                        [--exclude config/nonmatching_exclude.txt --src-root src]
                        --out-root build/us-nm FILE.s...
"""

import argparse
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import nm_jtbl_filter  # sibling tool: active_pragmas, LABEL, WORD_LABEL

WORD = re.compile(r'(\.word\s+)0x([0-9A-Fa-f]{8})\b')
WORD_LABEL = nm_jtbl_filter.WORD_LABEL
# `/* ROM VRAM VALUE */ .float x`: group 1 is everything before `.float`, group 2 the raw word.
FLOAT_PTR = re.compile(r'(/\* [0-9A-Fa-f]+ [0-9A-Fa-f]{8} ([0-9A-Fa-f]{8}) \*/\s+)\.float\s+\S+')
SECTION = re.compile(r'^ (\.[^\s]+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)\s*$')
SYMBOL = re.compile(r'^ +0x([0-9a-f]{8,16}) +([^\s=]+)\s*$')
MARKER = re.compile(r'^ +0x([0-9a-f]+) +(\w+) = \.\s*$')
IDENT = re.compile(r'^[A-Za-z_][A-Za-z0-9_]*$')
ABS_PREFIX = 'asm/data/overlays/'


class Section:
    def __init__(self, name, addr, size, obj):
        self.name = name
        self.addr = addr
        self.size = size
        self.obj = obj
        self.symbols = []  # (addr, name), sorted by addr

    def contains(self, value):
        return self.addr <= value < self.addr + self.size


def parse_map(path):
    """Return (sections, markers) from the linker script and memory map part."""
    with open(path, 'r', errors='replace') as f:
        lines = f.read().splitlines()
    try:
        start = lines.index('Linker script and memory map')
    except ValueError:
        raise SystemExit('nm_abs_filter: no memory map in %s' % path)
    sections = []
    markers = {}
    current = None
    for line in lines[start:]:
        m = SECTION.match(line)
        if m:
            current = Section(m.group(1), int(m.group(2), 16),
                              int(m.group(3), 16), m.group(4))
            sections.append(current)
            continue
        m = MARKER.match(line)
        if m:
            markers[m.group(2)] = int(m.group(1), 16)
            continue
        m = SYMBOL.match(line)
        if m and current is not None:
            current.symbols.append((int(m.group(1), 16), m.group(2)))
    for s in sections:
        s.symbols.sort()
    return sections, markers


def read_global_symbols(elf_path):
    """Names of GLOBAL/WEAK symbols with a RAM address, or None if unreadable."""
    try:
        with open(elf_path, 'rb') as f:
            data = f.read()
    except OSError:
        return None
    if len(data) < 0x34 or data[:4] != b'\x7fELF' or data[4] != 1 or data[5] != 2:
        return None
    (e_shoff,) = struct.unpack_from('>I', data, 0x20)
    (e_shentsize, e_shnum, _e_shstrndx) = struct.unpack_from('>HHH', data, 0x2E)
    if e_shentsize < 40 or e_shnum == 0 or e_shoff == 0:
        return None
    shdrs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        if off + 40 > len(data):
            return None
        shdrs.append(struct.unpack_from('>IIIIIIIIII', data, off))
    names = set()
    for sh in shdrs:
        sh_type, sh_offset, sh_size, sh_link, sh_entsize = sh[1], sh[4], sh[5], sh[6], sh[9]
        if sh_type != 2 or sh_link >= len(shdrs):  # SHT_SYMTAB
            continue
        str_off, str_size = shdrs[sh_link][4], shdrs[sh_link][5]
        strtab = data[str_off:str_off + str_size]
        step = sh_entsize or 16
        for off in range(sh_offset, min(sh_offset + sh_size, len(data)), step):
            if off + 16 > len(data):
                break
            st_name, st_value, _st_size, st_info = struct.unpack_from('>IIIB', data, off)
            if (st_info >> 4) not in (1, 2) or st_value < 0x80000000:
                continue
            end = strtab.find(b'\0', st_name)
            if end <= st_name:
                continue
            name = strtab[st_name:end].decode('ascii', 'replace')
            if name:
                names.add(name)
    return names


def zero_jump_tables(texts, exclude, src_root):
    """nm_jtbl_filter's rewrite: undefined `.word .L...` labels become 0."""
    referenced = set()
    for fn in texts:
        referenced.update(m.group(2) for m in WORD_LABEL.finditer(texts[fn]))
    if not referenced:
        return 0
    defined = set()
    for root, _, names in os.walk(src_root):
        for n in names:
            if not n.endswith('.c'):
                continue
            p = os.path.join(root, n)
            nm = os.path.normpath(p) not in exclude
            for asm in nm_jtbl_filter.active_pragmas(p, nm):
                try:
                    with open(asm, 'r', errors='replace') as f:
                        defined.update(nm_jtbl_filter.LABEL.findall(f.read()))
                except OSError:
                    pass
    dropped = 0
    for fn in texts:
        def sub(m):
            nonlocal dropped
            if m.group(2) in defined:
                return m.group(0)
            dropped += 1
            return m.group(1) + '0'
        texts[fn] = WORD_LABEL.sub(sub, texts[fn])
    return dropped


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--map', required=True)
    ap.add_argument('--elf', default=None)
    ap.add_argument('--exclude', default=None)
    ap.add_argument('--src-root', default=None)
    ap.add_argument('--out-root', required=True)
    ap.add_argument('files', nargs='+')
    args = ap.parse_args()

    texts = {}
    for path in args.files:
        with open(path, 'r', errors='surrogateescape') as f:
            texts[path] = f.read()

    dropped = 0
    if args.src_root:
        exclude = set()
        if args.exclude and os.path.exists(args.exclude):
            with open(args.exclude) as f:
                for line in f:
                    line = line.strip()
                    if line and not line.startswith('#'):
                        exclude.add(os.path.normpath(line))
        dropped = zero_jump_tables(texts, exclude, args.src_root)

    rewritten = 0
    skipped = {}  # (value, reason) -> [count, first location]
    if not os.path.exists(args.map):
        print('nm_abs_filter: WARNING: %s not found; absolutes left as is '
              '(build the matching ROM first)' % args.map, file=sys.stderr)
    else:
        sections, markers = parse_map(args.map)
        elf = args.elf or os.path.splitext(args.map)[0] + '.elf'
        globals_ = read_global_symbols(elf)
        if globals_ is None:
            print('nm_abs_filter: WARNING: cannot read symbols from %s; '
                  'checking symbol names only' % elf, file=sys.stderr)

        def marker(name):
            if name not in markers:
                raise SystemExit('nm_abs_filter: %s not found in %s' % (name, args.map))
            return markers[name]

        # Regions whose contents move in a NONMATCHING build, as [start, end).
        # Only data: raw text words are bit masks (see the module docstring).
        rewrite_regions = [
            ('core2 data/rodata/bss', marker('core2_DATA_START'), marker('core2_BSS_END')),
            ('core1 data', marker('core1_DATA_START'), marker('core1_DATA_END')),
        ]
        text_regions = [
            ('core1 text', marker('core1_TEXT_START'), marker('core1_DATA_START')),
            ('core2 text', marker('core2_TEXT_START'), marker('core2_DATA_START')),
        ]
        lowest_region = min(lo for _, lo, _ in rewrite_regions + text_regions)
        section_pool = [s for s in sections if s.addr >= lowest_region]

        def region_of(value, regions):
            for name, lo, hi in regions:
                if lo <= value < hi:
                    return name
            return None

        def nearest_symbol(section, value):
            best = None
            for addr, name in section.symbols:
                if addr > value:
                    break
                best = (addr, name)
            if best is None:
                return None
            addr, name = best
            if not IDENT.match(name) or name.startswith(('_binary_', 'R_')):
                return None
            if globals_ is not None and name not in globals_:
                return None
            return best

        for path, text in texts.items():
            if not path.replace(os.sep, '/').startswith(ABS_PREFIX):
                continue

            def sub(m):
                nonlocal rewritten
                value = int(m.group(2), 16)
                if value < lowest_region:
                    return m.group(0)
                if region_of(value, rewrite_regions) is None:
                    text_region = region_of(value, text_regions)
                    if text_region is not None:
                        key = (value, 'in %s (bit mask, not a pointer)' % text_region)
                        entry = skipped.setdefault(key, [0, path])
                        entry[0] += 1
                    return m.group(0)
                if value % 4 != 0:
                    key = (value, 'not 4-aligned')
                    entry = skipped.setdefault(key, [0, path])
                    entry[0] += 1
                    return m.group(0)
                section = None
                for s in section_pool:
                    if s.contains(value):
                        section = s
                        break
                found = nearest_symbol(section, value) if section is not None else None
                if found is None:
                    key = (value, 'no usable symbol in %s'
                           % (section.name if section is not None else 'the map'))
                    entry = skipped.setdefault(key, [0, path])
                    entry[0] += 1
                    return m.group(0)
                addr, name = found
                rewritten += 1
                if value == addr:
                    return m.group(1) + name
                return '%s%s + 0x%x' % (m.group(1), name, value - addr)

            texts[path] = WORD.sub(sub, text)

            # Function pointers that splat typed as `.float` (e.g. the sccustom
            # callback tables in sc/infobar.data.s): the raw word is in the line's
            # comment.  Only a value that is exactly a global function symbol in
            # core text is rewritten, so a real float is never touched.
            def fsub(m):
                nonlocal rewritten
                value = int(m.group(2), 16)
                if region_of(value, text_regions) is None:
                    return m.group(0)
                section = None
                for s in section_pool:
                    if s.contains(value):
                        section = s
                        break
                found = nearest_symbol(section, value) if section is not None else None
                if found is None or found[0] != value:
                    return m.group(0)
                rewritten += 1
                return '%s.word %s' % (m.group(1), found[1])

            texts[path] = FLOAT_PTR.sub(fsub, texts[path])

    changed_files = 0
    for path, text in texts.items():
        out = os.path.join(args.out_root, path)
        os.makedirs(os.path.dirname(out), exist_ok=True)
        old = None
        if os.path.exists(out):
            with open(out, 'r', errors='surrogateescape') as f:
                old = f.read()
        if old != text:
            with open(out, 'w', errors='surrogateescape') as f:
                f.write(text)
            changed_files += 1

    print('nm_abs_filter: %d absolutes rewritten, %d jump-table entries zeroed, '
          '%d of %d files changed'
          % (rewritten, dropped, changed_files, len(texts)))
    for (value, reason), (count, where) in sorted(skipped.items()):
        print('nm_abs_filter: left 0x%08X unchanged %d time(s) (%s), e.g. %s'
              % (value, count, reason, where))
    return 0


if __name__ == '__main__':
    sys.exit(main())
