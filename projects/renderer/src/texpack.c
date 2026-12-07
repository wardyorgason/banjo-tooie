/*
 * texpack: load replacement (upscaled) textures from a pack folder (DEC-107).
 * See texpack.h for the format. C99, no GPU, no dependencies beyond stb_image.
 *
 * The manifest parser is a scanner for the two fields it needs - "key" and
 * "file" - inside each object of the textures array. It does not interpret
 * anything else (the export's other columns belong to the upscaler), so an
 * added column cannot break a load, and a row without a usable key or file is
 * skipped rather than failing the pack: one bad row should not cost every
 * other replacement.
 */
#include "texpack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "texkey.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

typedef struct {
    uint64_t key;
    char rel[256];      /* file, relative to the pack dir */
    int decoded;        /* 0 not yet, 1 ok, -1 bad (missing/corrupt) */
    BtTexpackPng png;
} PackEntry;

static struct {
    char dir[512];
    char err[256];
    PackEntry *e;
    int n, cap;
    BtTexpackStats st;
    int loaded;
} P;

/* ------------------------------------------------------------- manifest --- */

/* Skip JSON whitespace. */
static const char *skip_ws(const char *p, const char *end)
{
    while (p < end && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')) {
        p++;
    }
    return p;
}

/* The value of the string property `name` inside one object's text
 * [start,end), copied to out. Returns 1 on a hit; 0 when the object has no
 * such string property. Scanning is token-based (every quoted string, key or
 * value, is a token) so the row's other columns - numbers, nulls, the nested
 * "uses" array - pass through untouched. */
static int obj_string(const char *start, const char *end, const char *name,
                      char *out, size_t outlen)
{
    const char *p = start;
    size_t nlen = strlen(name);

    while (p < end) {
        const char *q, *r;
        size_t len;

        if (*p != '"') {
            p++;
            continue;
        }
        q = p + 1;
        while (q < end && *q != '"') {
            if (*q == '\\') {
                q++;
            }
            q++;
        }
        if (q >= end) {
            return 0;
        }
        len = (size_t)(q - (p + 1));
        if (len == nlen && memcmp(p + 1, name, nlen) == 0) {
            r = skip_ws(q + 1, end);
            if (r >= end || *r != ':') {
                return 0;
            }
            r = skip_ws(r + 1, end);
            if (r >= end || *r != '"') {
                return 0;
            }
            q = ++r;
            while (q < end && *q != '"') {
                if (*q == '\\') {
                    q++;
                }
                q++;
            }
            if (q >= end) {
                return 0;
            }
            len = (size_t)(q - r);
            if (len >= outlen) {
                len = outlen - 1;
            }
            memcpy(out, r, len);
            out[len] = '\0';
            return 1;
        }
        p = q + 1;
    }
    return 0;
}

/* The extent of the object starting at *pp (which must point at '{'): the
 * matching '}' with brace depth tracked over strings, so the nested "uses"
 * array's objects do not end the row early. Returns 0 at a truncated tail. */
static int obj_extent(const char **pp, const char *end, const char **out)
{
    const char *p = *pp;
    int depth = 0;

    while (p < end) {
        if (*p == '"') {
            p++;
            while (p < end && *p != '"') {
                if (*p == '\\') {
                    p++;
                }
                p++;
            }
        } else if (*p == '{') {
            depth++;
        } else if (*p == '}') {
            depth--;
            if (depth == 0) {
                *out = p + 1;
                *pp = p + 1;
                return 1;
            }
        }
        p++;
    }
    *out = end;
    *pp = end;
    return 0;
}

static PackEntry *pack_add(void)
{
    if (P.n == P.cap) {
        int cap = P.cap ? P.cap * 2 : 64;
        PackEntry *v = (PackEntry *)realloc(P.e, (size_t)cap * sizeof(PackEntry));

        if (!v) {
            return NULL;
        }
        P.e = v;
        P.cap = cap;
    }
    memset(&P.e[P.n], 0, sizeof(P.e[P.n]));
    return &P.e[P.n++];
}

static int pack_find(uint64_t key)
{
    int i;

    for (i = 0; i < P.n; i++) {
        if (P.e[i].key == key) {
            return i;
        }
    }
    return -1;
}

/* ------------------------------------------------------------ lazy decode --- */

static int entry_decode(PackEntry *e)
{
    char path[768];
    unsigned char *px;
    int w, h, comp;

    if (e->decoded == 1) {
        return 0;
    }
    if (e->decoded < 0) {
        return -1;
    }
    e->decoded = -1;
    if (snprintf(path, sizeof(path), "%s/%s", P.dir, e->rel) >= (int)sizeof(path)) {
        fprintf(stderr, "bt_texpack: path too long for %s\n", e->rel);
        P.st.badPng++;
        return -1;
    }
    px = stbi_load(path, &w, &h, &comp, 4);
    if (px == NULL) {
        /* Missing or corrupt: use the original texture, and say so once for
         * this entry - every later lookup of this key stays silent. */
        fprintf(stderr, "bt_texpack: %s (%s); using the original texture\n",
                path, stbi_failure_reason() ? stbi_failure_reason() : "unreadable");
        P.st.badPng++;
        return -1;
    }
    e->png.w = w;
    e->png.h = h;
    e->png.rgba = px;
    e->decoded = 1;
    P.st.decoded++;
    return 0;
}

static void entry_free(PackEntry *e)
{
    if (e->decoded == 1 && e->png.rgba != NULL) {
        stbi_image_free((void *)e->png.rgba);
    }
    e->png.rgba = NULL;
    e->png.w = e->png.h = 0;
    e->decoded = 0;
}

/* ------------------------------------------------------------------ API --- */

int bt_texpack_load(const char *dir)
{
    char path[600];
    FILE *f;
    long size;
    char *buf;
    const char *p, *arr;
    int skipped = 0;

    bt_texpack_free();
    P.err[0] = '\0';
    if (dir == NULL || dir[0] == '\0') {
        snprintf(P.err, sizeof(P.err), "no directory given");
        return -1;
    }
    snprintf(path, sizeof(path), "%s/manifest.json", dir);
    f = fopen(path, "rb");
    if (f == NULL) {
        snprintf(P.err, sizeof(P.err), "cannot open %.196s", path);
        return -1;
    }
    if (fseek(f, 0, SEEK_END) != 0 || (size = ftell(f)) < 0 ||
        fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        snprintf(P.err, sizeof(P.err), "cannot size %.196s", path);
        return -1;
    }
    buf = (char *)malloc((size_t)size + 1);
    if (buf == NULL || fread(buf, 1, (size_t)size, f) != (size_t)size) {
        free(buf);
        fclose(f);
        snprintf(P.err, sizeof(P.err), "cannot read %.196s", path);
        return -1;
    }
    fclose(f);
    buf[size] = '\0';

    snprintf(P.dir, sizeof(P.dir), "%.400s", dir);
    p = strstr(buf, "\"textures\"");
    arr = p != NULL ? strchr(p, '[') : NULL;
    if (arr == NULL) {
        snprintf(P.err, sizeof(P.err), "no textures array in %.200s", path);
        free(buf);
        return -1;
    }
    p = arr + 1;
    for (;;) {
        const char *objStart, *objEnd;
        char keyStr[24], file[256];
        uint64_t key;

        p = skip_ws(p, buf + size);
        if (p < buf + size && *p == ',') {
            p = skip_ws(p + 1, buf + size);   /* the separator between rows */
        }
        if (p >= buf + size || *p == ']') {
            break;
        }
        if (*p != '{') {
            break;    /* malformed from here on: keep what was parsed */
        }
        objStart = p;
        (void)obj_extent(&p, buf + size, &objEnd);
        keyStr[0] = '\0';
        file[0] = '\0';
        (void)obj_string(objStart, objEnd, "key", keyStr, sizeof(keyStr));
        (void)obj_string(objStart, objEnd, "file", file, sizeof(file));
        key = bt_texkey_parse(keyStr);
        if (key == 0 || file[0] == '\0' || file[0] == '/' ||
            strstr(file, "..") != NULL) {
            skipped++;    /* unusable row: the texture renders as it did */
            continue;
        }
        if (pack_find(key) < 0) {
            PackEntry *e = pack_add();

            if (e == NULL) {
                snprintf(P.err, sizeof(P.err), "out of memory");
                free(buf);
                bt_texpack_free();
                return -1;
            }
            e->key = key;
            snprintf(e->rel, sizeof(e->rel), "%s", file);
            P.st.entries++;
        }
    }
    free(buf);
    P.loaded = 1;
    if (skipped > 0) {
        fprintf(stderr, "bt_texpack: %s: skipped %d unusable manifest row(s)\n",
                path, skipped);
    }
    printf("bt_texpack: loaded %d replacement(s) from %s\n", P.n, P.dir);
    return 0;
}

void bt_texpack_free(void)
{
    int i;

    for (i = 0; i < P.n; i++) {
        entry_free(&P.e[i]);
    }
    free(P.e);
    memset(&P, 0, sizeof(P));
}

const char *bt_texpack_error(void)
{
    return P.err;
}

int bt_texpack_active(void)
{
    return P.loaded && P.n > 0;
}

int bt_texpack_lookup(uint64_t key, BtTexpackPng *pngOut)
{
    int i;

    if (!P.loaded || key == 0) {
        return 0;
    }
    i = pack_find(key);
    if (i < 0) {
        P.st.misses++;
        return 0;
    }
    if (entry_decode(&P.e[i]) != 0) {
        P.st.misses++;
        return 0;
    }
    P.st.hits++;
    if (pngOut != NULL) {
        *pngOut = P.e[i].png;
    }
    return 1;
}

BtTexpackStats bt_texpack_stats(void)
{
    return P.st;
}

void bt_texpack_drop_decodes(void)
{
    int i;

    for (i = 0; i < P.n; i++) {
        entry_free(&P.e[i]);
    }
    P.st.decoded = 0;
    P.st.badPng = 0;
}