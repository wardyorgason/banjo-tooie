#!/usr/bin/env python3
"""Third round of edits for the Emscripten build."""
import io
import os
import sys

ROOT = "/home/ward/source/bt-bench/wasm/gfx/GLideN64/src"

def edit(relpath, old, new, count=1):
    path = os.path.join(ROOT, relpath)
    with io.open(path, "r", encoding="utf-8", errors="surrogateescape", newline="") as f:
        text = f.read()
    n = text.count(old)
    if n != count:
        print("FAIL %s: expected %d occurrence(s), found %d" % (relpath, count, n))
        sys.exit(1)
    text = text.replace(old, new, count)
    with io.open(path, "w", encoding="utf-8", errors="surrogateescape", newline="") as f:
        f.write(text)
    print("ok   %s" % relpath)

# winlnxdefs.h redefines true/false as int literals for the C sources. In C++
# that breaks <atomic>: libc++ deduces `bool` for the value and `int` for the
# literal, and the overload stops matching.
edit("winlnxdefs.h",
"""#ifndef false
#define false 0
#endif

#ifndef true
#define true 1
#endif
""",
"""#ifndef __cplusplus
#ifndef false
#define false 0
#endif

#ifndef true
#define true 1
#endif
#endif
""")

print("all patches applied")
