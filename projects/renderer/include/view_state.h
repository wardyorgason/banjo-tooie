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

/* DEC-129: the viewer's draw order. The game (and the frame path) draws the
 * triangles in display-list order; coplanar surfaces (1893's crate front:
 * the wall, the ghost decal, the slats at z=200) only come out right in that
 * order, because the depth test is LESS and a decal is drawn over the
 * surface drawn just before it. Splits the triangles, given as their
 * material group in display-list order, into runs of one group: run r starts
 * at triangle runFirst[r] and uses group runGroup[r]; runFirst[count] = n.
 * A group can appear in several runs. Returns the run count, or -1 when more
 * than cap runs would be needed (runFirst needs cap + 1 entries). */
int vs_draw_runs(const int *group, int n, int *runFirst, int *runGroup,
                 int cap);

/* DEC-129: coplanar surfaces in the viewer. Two coplanar triangles that do
 * not share their vertices rasterise depths that differ by rounding only, so
 * under a plain depth test they z-fight pixel by pixel (1893: its slats lie
 * on its wall, both at z=200, and are drawn after it). The viewer settles
 * each such tie one way for a whole draw run, picked to match what GLideN64
 * (the oracle's side A) shows for the models checked:
 *
 *   ZMODE_OPA/INTER, a material drawn again   the later surface wins (1893's
 *                         slats, same material as the wall, cover it);
 *   ZMODE_OPA/INTER, a material's first run  the earlier surface keeps the
 *                         pixel (2466's lit letters stay under the unlit
 *                         sign, 1979's shell under its core, 1686's cage
 *                         keeps its gold faces: variant overlays);
 *   ZMODE_XLU             the earlier surface keeps it (7462's water does not
 *                         cover its drain plate);
 *   ZMODE_DEC             its own polygon offset (bt_gfx), no change.
 *
 * The material rule is a fit to side A, not a rule of the RDP (whose
 * ZMODE_OPA compare would let every later coplanar surface win); GLideN64's
 * own result depends on its rounding. Each draw run gets a depth level
 * (vs_run_levels) and is drawn shifted toward the viewer by
 * vs_run_depth_bias(level). Triangles of one run get no shift between them,
 * and a run that only repeats faces drawn before keeps their level, so a
 * face drawn twice at the same depth keeps its first draw as on side A
 * (1819, 2190). */
enum {
    VS_RUN_NEARER = 0,   /* a new level, in front of all before */
    VS_RUN_BEHIND = 1,   /* half a level behind the top one */
    VS_RUN_SAME = 2      /* the top level (decals) */
};

/* The rule for a run drawn with othermode L (ZMODE in bits 10-11);
 * drawnBefore is 1 when an earlier run used the same material. */
int vs_run_rule(uint32_t othermodeL, int drawnBefore);

/* The NDC depth shift (added to clip z; the viewer's ortho camera has
 * w = 1) for a run at `level` of a model with `count` runs: level *
 * VS_RUN_DEPTH_STEP toward the viewer, the step reduced so the total stays
 * within VS_RUN_DEPTH_MAX (a surface really behind another never comes
 * through by more than that share of the depth range). */
#define VS_RUN_DEPTH_STEP (1.0f / 1048576.0f)   /* 2^-20 NDC, ~8 units of 24-bit z */
#define VS_RUN_DEPTH_MAX (1.0f / 1024.0f)       /* 2^-10 NDC over all runs */
float vs_run_depth_bias(float level, int count);

/* The depth level of each draw run. pos holds 9 int16 per triangle (x,y,z of
 * each corner), runFirst the run starts as vs_draw_runs returns them, rule
 * each run's VS_RUN_* rule. A run whose triangles all repeat faces of earlier
 * runs (the same three positions, in any order) takes their level; otherwise
 * the rule decides. Fills level[0..runCount-1]; returns 0, or -1 when out of
 * memory (duplicates are then not detected). */
int vs_run_levels(const int16_t *pos, const int *runFirst, const int *rule,
                  int runCount, float *level);

/* DEC-129: G_TEXTURE_GEN st for the viewer's camera. The game generates
 * texgen st from the normal and the LookAt axes, which are given in eye
 * space (gbi_texgen_st takes them back into object space through the
 * modelview), and the game's modelview includes its camera, so an
 * environment map follows the view. The viewer decodes a model with only the
 * model's own matrices (no camera), so st computed at decode time stayed fixed
 * in object space and 1916's chrome looked painted on. This composes the
 * viewer's view matrix with the vertex's modelview and generates st from
 * that. view is column-major (GL; v' = view * v, as the viewer's look-at
 * builds it); modelMv is the decoder's matrix for the vertex (NULL:
 * identity); st supplies geometryMode and the LookAt. */
void vs_texgen_view(const GbiState *st, const float *modelMv,
                    const float view[16], const GbiVtx *v, int16_t out[2]);

#endif
