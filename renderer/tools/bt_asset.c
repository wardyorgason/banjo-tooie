/*
 * bt_asset: list, check and extract Banjo-Tooie ROM assets.
 *
 *   bt_asset <rom> list
 *   bt_asset <rom> extract <id> <outfile>
 *   bt_asset <rom> check
 *
 * Output is ASCII only. Asset contents are never printed: `extract` writes
 * them to a file and prints only the byte count.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "btasset.h"

static void usage(void)
{
    fprintf(stderr,
            "usage: bt_asset <rom> list\n"
            "       bt_asset <rom> extract <id> <outfile>\n"
            "       bt_asset <rom> check\n");
}

static int cmd_list(const BtAssetRom *r)
{
    int i, n = bta_count(r);

    for (i = 0; i < n; i++) {
        int type, flags;
        uint32_t off, comp;
        size_t dec = 0;
        uint8_t *p = NULL;

        if (bta_info(r, i, &type, &flags, &off, &comp) != 0)
            return 1;
        if (comp != 0) {
            p = bta_load(r, i, &dec);
            if (p != NULL)
                free(p);
        }
        /*
         * id, type, flags, ROM offset, compressed size, decompressed size.
         * 67 ROM entries decode to zero bytes (a 0 header and an empty
         * stream); their last column is a plain 0. A '-' means the entry
         * could not be inflated.
         */
        if (comp == 0)
            printf("%d %d %d 0x%08x %u 0\n", i, type, flags, off, 0u);
        else if (p == NULL)
            printf("%d %d %d 0x%08x %u -\n", i, type, flags, off, comp);
        else
            printf("%d %d %d 0x%08x %u %lu\n", i, type, flags, off, comp,
                   (unsigned long)dec);
    }
    return 0;
}

static int cmd_extract(const BtAssetRom *r, int id, const char *path)
{
    uint8_t *p;
    size_t n = 0;
    FILE *f;

    p = bta_load(r, id, &n);
    if (p == NULL) {
        fprintf(stderr, "bt_asset: asset 0x%x cannot be loaded\n", id);
        return 1;
    }
    f = fopen(path, "wb");
    if (f == NULL) {
        fprintf(stderr, "bt_asset: cannot write %s\n", path);
        free(p);
        return 1;
    }
    if (n != 0 && fwrite(p, 1, n, f) != n) {
        fprintf(stderr, "bt_asset: short write to %s\n", path);
        fclose(f);
        free(p);
        return 1;
    }
    fclose(f);
    free(p);
    fprintf(stderr, "bt_asset: asset 0x%x -> %s (%lu bytes)\n", id, path,
            (unsigned long)n);
    return 0;
}

/* Load every non-empty entry and report totals: the ROM-wide acceptance run. */
static int cmd_check(const BtAssetRom *r)
{
    int i, n = bta_count(r);
    int empty = 0, nonempty = 0, failed = 0;
    int type0 = 0, type0magic = 0;
    long byType[16];
    int t;

    for (t = 0; t < 16; t++)
        byType[t] = 0;
    for (i = 0; i < n; i++) {
        int type, flags;
        uint32_t off, comp;
        uint8_t *p;
        size_t sz = 0;

        if (bta_info(r, i, &type, &flags, &off, &comp) != 0)
            return 1;
        if (comp == 0) {
            empty++;
            continue;
        }
        nonempty++;
        byType[type & 0xF]++;
        p = bta_load(r, i, &sz);
        if (p == NULL) {
            failed++;
            continue;
        }
        if (type == 0) {
            type0++;
            if (sz >= 4 && p[0] == 0x00 && p[1] == 0x00 && p[2] == 0x00 &&
                p[3] == 0x0B)
                type0magic++;
        }
        free(p);
    }
    printf("entries %d\n", n);
    printf("empty %d\n", empty);
    printf("non-empty %d\n", nonempty);
    for (t = 0; t < 16; t++)
        if (byType[t] != 0)
            printf("type %d %ld\n", t, byType[t]);
    printf("type0 %d\n", type0);
    printf("type0-magic-0000000B %d\n", type0magic);
    printf("load-failed %d\n", failed);
    return failed == 0 ? 0 : 2;
}

int main(int argc, char **argv)
{
    BtAssetRom *r;
    int rc;

    if (argc < 3) {
        usage();
        return 2;
    }
    r = bta_open(argv[1]);
    if (r == NULL) {
        fprintf(stderr, "bt_asset: cannot open ROM %s\n", argv[1]);
        return 1;
    }
    if (strcmp(argv[2], "list") == 0 && argc == 3) {
        rc = cmd_list(r);
    } else if (strcmp(argv[2], "check") == 0 && argc == 3) {
        rc = cmd_check(r);
    } else if (strcmp(argv[2], "extract") == 0 && argc == 5) {
        char *end = NULL;
        long id = strtol(argv[3], &end, 0);

        if (end == argv[3] || *end != '\0' || id < 0 || id >= bta_count(r)) {
            fprintf(stderr, "bt_asset: bad asset id %s\n", argv[3]);
            rc = 2;
        } else {
            rc = cmd_extract(r, (int)id, argv[4]);
        }
    } else {
        usage();
        rc = 2;
    }
    bta_close(r);
    return rc;
}
