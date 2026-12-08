/*
 * view_state: the RDP state the game sets before it draws a model, for the
 * model viewer (bt_view / bt_viewer). C99.
 *
 * The model display lists never set the texture filter, the colours or the
 * render mode themselves: the game's draw path does that before it walks the
 * geo layout, and the display lists call segment 3 for their render mode.
 * The viewer decodes a model with no game around it, so it rebuilds that
 * state here (DEC-129).
 */
#ifndef VIEW_STATE_H
#define VIEW_STATE_H

#include <stddef.h>
#include <stdint.h>

#include "bt_gfx.h"
#include "gbi_decode.h"

/* The ROM is mapped 1:1 to KSEG0 for core2's data: ROM offset = RAM address
 * - VS_ROM_BASE (D_8011B9B0 is at ROM 0x1EF52A0 in asm/data/core2/
 * 1EF5290.data.s). bt_view's MIP_ROM_BASE is the same value. */
#define VS_ROM_BASE 0x7E226710u

/* D_80122DC8 is a table of {unk0, unk4} render-mode blocks indexed by
 * D_8012CA28; the game binds segment 3 to .unk0 when the env alpha is 0xFF
 * (else .unk4). Index 1 is the normal z-buffered one (1E6B900.c:143 restores
 * it after a special draw; index 0 is the same set without Z), so .unk0 of
 * index 1 = D_8011C830. Each 16-byte entry is one 29-bit G_SETOTHERMODE_L and
 * a G_ENDDL; a model DL picks its entry by the offset it calls (0x00 opaque,
 * 0x10 alpha-as-coverage, 0x80 alpha-blended, ...). The block runs to the
 * next one, D_8011D6B0. */
#define VS_RM_BLOCK 0x8011C830u
#define VS_RM_BLOCK_SIZE 0xE80u

/* Write the preamble display list (colours, cycle type, texture filter, a
 * default render mode, G_ENDDL) to out. Returns the bytes written, or 0 when
 * cap is too small. */
size_t vs_seed_dl(uint8_t *out, size_t cap);

/* Copy the segment-3 render-mode block out of the decompressed ROM image.
 * Returns the bytes copied (VS_RM_BLOCK_SIZE), or 0 when the ROM is too
 * short, cap is too small, or the block does not start with a
 * G_SETOTHERMODE_L (not this ROM). */
size_t vs_render_modes(const uint8_t *rom, size_t romSize,
                       uint8_t *out, size_t cap);

/* DEC-129: the viewer's mesh vertex for a decoded one: position, raw st, the
 * vertex colour (white when lit: the rgb bytes are a normal then) and the
 * vertex alpha in both cases, as F3DEX2 keeps the loaded alpha after
 * lighting. */
void vs_mesh_vertex(const GbiVtx *gv, int lit, BtVertex *out);

#endif
