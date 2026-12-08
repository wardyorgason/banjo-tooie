/*
 * cap_matrix: the model-oracle capture's N64 matrix writer and camera. C99.
 *
 * bt_view --capture writes a model's draw as a web-port capture, whose frame
 * display list loads an orthographic projection and a look-at modelview with
 * G_MTX. Both replays read those 64-byte N64 Mtx blocks back to float 4x4:
 *
 *   - bt's src/gbi_decode.c load_matrix (big-endian through the word swap);
 *   - GLideN64's RSP_LoadMatrix (native s16 after the port's word swap,
 *     indexed [i][j^1]).
 *
 * DEC-121: the N64 stores a matrix element as signed 16.16 fixed point, whose
 * range is +-32768. A look-at whose eye is far from the model (7510's is
 * 111518 units away) puts a translation entry past that range. The cast then
 * overflowed and the entry became -32768, which pushed every triangle past the
 * far plane: GLideN64 survives it only because its depth-clamp mode clamps z
 * instead of clipping, but bt_replay clips and drew nothing.
 *
 * The fix works in scaled eye units: the modelview is pre-multiplied by a
 * uniform scale s and the projection is built with its frustum extents (l, r,
 * b, t, near, far) times s, so clip.xy/w and clip.z/w are unchanged. s is a
 * power of two chosen so every MV and P entry is at most CAP_SCALE_CAP. Any
 * entry still out of 16.16 after that is clamped and counted.
 */
#ifndef BTREND_CAP_MATRIX_H
#define BTREND_CAP_MATRIX_H

#include <stddef.h>
#include <stdint.h>

/* The largest magnitude an entry may hold; cap_camera_build targets half the
 * signed 16.16 range, leaving headroom for the round-to-nearest step. */
#define CAP_SCALE_CAP 16384.0f

/* Encode a row-major 4x4 (m[r*4+c] = M[r][c]) as the 64-byte big-endian N64
 * Mtx that both readers recover as M. Each element is rounded to the nearest
 * 16.16 value; an element outside +-32768 is clamped and counted. Returns the
 * number of entries clamped (0 when every entry fit). */
int cap_matrix_encode(uint8_t buf[64], const float *m);

/* Decode a 64-byte big-endian N64 Mtx the way src/gbi_decode.c load_matrix
 * does, into the decoder's element order: out[c*4+r] = M[r][c]. */
void cap_matrix_decode(const uint8_t buf[64], float out[16]);

/* Build the capture camera: an orthographic 3/4 look-at framed on the box,
 * exactly bt_view's build_camera framing, as separate N64 P and MV (row-major,
 * m[r*4+c] = M[r][c]). The modelview and the projection's frustum extents are
 * scaled by a power of two s so every entry is at most CAP_SCALE_CAP; clip/w is
 * unchanged by the scale. Returns s (1.0 when no scaling was needed). */
float cap_camera_build(const float bbMin[3], const float bbMax[3],
                       int viewW, int viewH, float P[16], float MV[16]);

/* DEC-129: the box cap_camera_build frames, over every corner of every
 * triangle: corner j of triangle i is the int16_t[3] at byte offset
 * i*triStride + j*vtxStride from pos. An axis with no vertex
 * gets -1..1. (bt_view's capture used tris[i].v[k].pos[k], which took axis k
 * from corner k only, so 2361, 2542 and 7569 were framed on a box a few
 * units wide and both replays clipped the model away.) */
void cap_bbox(const int16_t *pos, int triCount, size_t triStride, size_t vtxStride,
              float bbMin[3], float bbMax[3]);

#endif /* BTREND_CAP_MATRIX_H */
