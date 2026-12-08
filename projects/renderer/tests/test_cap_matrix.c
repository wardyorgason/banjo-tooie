/* test_cap_matrix: DEC-121 -- the capture's N64 matrix writer must not overflow
 * 16.16 fixed point.
 *
 * The model-oracle capture (bt_view --capture) writes an orthographic P and a
 * look-at MV as 64-byte N64 Mtx blocks. The N64 stores each element as signed
 * 16.16, range +-32768. Model 7510's look-at eye sits 111518 units from the
 * model, so MV[3][2] (the z translation) is 111518.278: past the range. The old
 * writer cast (int32_t)(v * 65536.0f), which overflowed and stored -32768; that
 * put every triangle past the far plane and bt_replay drew nothing.
 *
 * The checks:
 *   1. A 111518.278 entry is clamped (not wrapped) to about +32768 and reported
 *      as clamped. The old cast produced a negative garbage value.
 *   2. The 7510 camera (eye ~111518 away) comes back scaled by a power of two,
 *      with every MV and P entry at most CAP_SCALE_CAP and nothing clamped.
 *   3. Those scaled matrices round-trip through the writer and BOTH readers
 *      (bt's load_matrix element order and GLideN64's integer[i][j^1]) to the
 *      intended values within 1e-3.
 *   4. With the fixed matrices every bounding-box corner lands inside the NDC
 *      depth range (|z/w| <= 1); the old overflow pushed them outside it.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#include "cap_matrix.h"

static int failures;

static void check(int ok, const char *name)
{
    printf("  %-62s %s\n", name, ok ? "ok" : "FAIL");
    if (!ok) {
        failures++;
    }
}

/* GLideN64 RSP_LoadMatrix: the port's RDRAM is word-swapped (logical byte a at
 * physical a^3), and the reader takes native little-endian s16/u16 through
 * `struct { s16 integer[4][4]; u16 fraction[4][4]; }` at [i][j^1]. buf here is
 * the logical big-endian block, so first un-swap it into a physical image. */
static void gl_read(const uint8_t buf[64], float mtx[4][4])
{
    uint8_t phys[64];
    int i, j, a;

    for (a = 0; a < 64; a++) {
        phys[a] = buf[a ^ 3];
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            int e = i * 4 + (j ^ 1);
            uint16_t w0 = (uint16_t)(phys[e * 2] | (phys[e * 2 + 1] << 8));
            uint16_t w1 = (uint16_t)(phys[32 + e * 2] | (phys[32 + e * 2 + 1] << 8));
            int16_t hi = (int16_t)w0;
            int32_t v = ((int32_t)hi << 16) | w1;

            mtx[i][j] = (float)v / 65536.0f;
        }
    }
}

/* Max |decoded[c*4+r] - want[r*4+c]| over the matrix (decoder order vs the
 * row-major M[r][c] the builder returns). */
static float max_err_decoder(const float decoded[16], const float want[16])
{
    float worst = 0.0f;
    int r, c;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            float d = fabsf(decoded[c * 4 + r] - want[r * 4 + c]);

            if (d > worst) {
                worst = d;
            }
        }
    }
    return worst;
}

static float max_err_gl(const float mtx[4][4], const float want[16])
{
    float worst = 0.0f;
    int r, c;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            float d = fabsf(mtx[r][c] - want[r * 4 + c]);

            if (d > worst) {
                worst = d;
            }
        }
    }
    return worst;
}

static float max_abs16(const float m[16])
{
    float best = 0.0f;
    int i;

    for (i = 0; i < 16; i++) {
        if (fabsf(m[i]) > best) {
            best = fabsf(m[i]);
        }
    }
    return best;
}

/* The 7510 drawn-vertex bounding box (from bt_view's model trace). */
static const float BB_MIN[3] = { -18500.0f, -15400.0f, -14500.0f };
static const float BB_MAX[3] = {  17000.0f,  15000.0f,  16000.0f };

int main(void)
{
    uint8_t buf[64];
    float MV[16], P[16];
    float decoded[16];
    float gl[4][4];
    float s;
    int clamped, i, j, k;

    /* 1. A translation past +32768 is clamped, not wrapped. */
    memset(MV, 0, sizeof(MV));
    for (i = 0; i < 4; i++) {
        MV[i * 5] = 1.0f;
    }
    MV[3 * 4 + 2] = 111518.278f;      /* the 7510 look-at z translation */
    clamped = cap_matrix_encode(buf, MV);
    cap_matrix_decode(buf, decoded);
    printf("  clamp: entry %.3f -> %.3f (clamped=%d)\n",
           (double)MV[3 * 4 + 2], (double)decoded[2 * 4 + 3], clamped);
    check(clamped == 1, "an out-of-range entry is reported as clamped");
    check(decoded[2 * 4 + 3] > 30000.0f,
          "the clamped entry stays large and positive (not wrapped to -32768)");

    /* 2. The 7510 camera fits 16.16 with a power-of-two scale. */
    s = cap_camera_build(BB_MIN, BB_MAX, 320, 240, P, MV);
    printf("  camera: scale=%g max|MV|=%.2f max|P|=%.8f\n",
           (double)s, (double)max_abs16(MV), (double)max_abs16(P));
    {
        float e = log2f(s);

        check(e == floorf(e + 0.5f), "the camera picked a power-of-two scale");
    }
    check(s != 1.0f, "the camera had to scale (7510's look-at does not fit 16.16)");
    check(max_abs16(MV) <= CAP_SCALE_CAP && max_abs16(P) <= CAP_SCALE_CAP,
          "every scaled MV and P entry is at most CAP_SCALE_CAP");
    /* Without scaling the translation would have overflowed. */
    check(max_abs16(MV) / s > 32768.0f,
          "unscaled, the look-at translation would overflow 16.16 (the bug)");

    /* 3. The scaled matrices round-trip through the writer and both readers. */
    {
        int cP = cap_matrix_encode(buf, P);
        float pDec[16];

        cap_matrix_decode(buf, pDec);
        gl_read(buf, gl);
        printf("  P round-trip: bt err=%.6f gl err=%.6f\n",
               (double)max_err_decoder(pDec, P), (double)max_err_gl(gl, P));
        check(cP == 0, "P encodes without clamping");
        check(max_err_decoder(pDec, P) <= 1e-3f, "P reads back through bt's load_matrix");
        check(max_err_gl(gl, P) <= 1e-3f, "P reads back through GLideN64's RSP_LoadMatrix");
    }
    {
        int cMV = cap_matrix_encode(buf, MV);
        float mvDec[16];

        cap_matrix_decode(buf, mvDec);
        gl_read(buf, gl);
        printf("  MV round-trip: bt err=%.6f gl err=%.6f\n",
               (double)max_err_decoder(mvDec, MV), (double)max_err_gl(gl, MV));
        check(cMV == 0, "MV encodes without clamping");
        check(max_err_decoder(mvDec, MV) <= 1e-3f, "MV reads back through bt's load_matrix");
        check(max_err_gl(gl, MV) <= 1e-3f, "MV reads back through GLideN64's RSP_LoadMatrix");
    }

    /* 4. Every bounding-box corner lands inside the NDC depth range. The N64
     * uses row vectors: clip = (x,y,z,1) . (MV . P). */
    {
        int inside = 1;
        float worst = 0.0f;

        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 2; k++) {
                    float v[4] = { i ? BB_MAX[0] : BB_MIN[0],
                                   j ? BB_MAX[1] : BB_MIN[1],
                                   k ? BB_MAX[2] : BB_MIN[2], 1.0f };
                    float mv[4], clip[4];
                    int a, b;

                    for (a = 0; a < 4; a++) {
                        mv[a] = 0.0f;
                        for (b = 0; b < 4; b++) {
                            mv[a] += v[b] * MV[b * 4 + a];   /* row-vector MV */
                        }
                    }
                    for (a = 0; a < 4; a++) {
                        clip[a] = 0.0f;
                        for (b = 0; b < 4; b++) {
                            clip[a] += mv[b] * P[b * 4 + a]; /* row-vector P */
                        }
                    }
                    if (clip[3] != 0.0f) {
                        float zn = clip[2] / clip[3];

                        if (fabsf(zn) > worst) worst = fabsf(zn);
                        if (zn < -1.0001f || zn > 1.0001f) inside = 0;
                    }
                }
            }
        }
        printf("  bbox: max |z/w| = %.4f\n", (double)worst);
        check(inside, "every bounding-box corner is inside the NDC depth range");
    }

    /* 5. DEC-129: cap_bbox spans every corner of every triangle. The two
     * triangles of model 2361 (x = 0, y -28..122, z -38..187): taking axis k
     * from corner k only gave z = -38..-38. The records carry an extra field
     * after the three corners, as bt_view's TriRec does. */
    {
        typedef struct { int16_t pos[3]; uint8_t pad[10]; } Vtx;
        typedef struct { Vtx v[3]; int group; } Tri;
        static const Tri tris[2] = {
            { { { { 0, -28, 187 } }, { { 0, 122, 187 } }, { { 0, 122, -38 } } }, 0 },
            { { { { 0, -28, -38 } }, { { 0, -28, 187 } }, { { 0, 122, -38 } } }, 0 },
        };
        float mn[3], mx[3];

        cap_bbox(tris[0].v[0].pos, 2, sizeof(Tri), sizeof(Vtx), mn, mx);
        printf("  bbox: (%g,%g,%g)-(%g,%g,%g)\n", (double)mn[0], (double)mn[1],
               (double)mn[2], (double)mx[0], (double)mx[1], (double)mx[2]);
        check(mn[0] == 0.0f && mx[0] == 0.0f, "cap_bbox: x spans 0..0");
        check(mn[1] == -28.0f && mx[1] == 122.0f, "cap_bbox: y spans -28..122");
        check(mn[2] == -38.0f && mx[2] == 187.0f,
              "cap_bbox: z spans -38..187 (every corner, not corner k for axis k)");
        cap_bbox(NULL, 0, sizeof(Tri), sizeof(Vtx), mn, mx);
        check(mn[0] == -1.0f && mx[2] == 1.0f, "cap_bbox: no triangles gives -1..1");
    }

    if (failures) {
        fprintf(stderr, "%d checks failed\n", failures);
        return 1;
    }
    puts("test_cap_matrix: all checks passed");
    return 0;
}
