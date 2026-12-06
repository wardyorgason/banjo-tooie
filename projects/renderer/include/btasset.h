/* btasset: Banjo-Tooie ROM asset table and inflate. C99. */
#ifndef BTREND_BTASSET_H
#define BTREND_BTASSET_H

#include <stdint.h>
#include <stddef.h>

typedef struct BtAssetRom BtAssetRom;
BtAssetRom *bta_open(const char *romPath);           /* the decompressed ROM */
/* Added by T7: open from bytes in memory (the web page fetches the ROM). The
 * bytes are copied. */
BtAssetRom *bta_open_memory(const void *bytes, size_t size);
void        bta_close(BtAssetRom *r);
int         bta_count(const BtAssetRom *r);
/* type: 4-bit type, flags: 2-bit flags, compSize: 0 for empty entries */
int         bta_info(const BtAssetRom *r, int id, int *type, int *flags, uint32_t *romOffset, uint32_t *compSize);
/* Returns a malloc'd, decompressed, big-endian buffer; *size set. NULL on error or empty entry. */
uint8_t    *bta_load(const BtAssetRom *r, int id, size_t *size);
/* Added by T7: the decompressed ROM image itself, so a caller can read data
 * the asset table does not describe (the game's mip-setup template display
 * lists). The buffer stays owned by the ROM handle. */
const uint8_t *bta_rom_bytes(const BtAssetRom *r, size_t *size);

#endif /* BTREND_BTASSET_H */
