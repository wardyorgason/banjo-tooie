/*
 * cap_matrix: the model-oracle capture's N64 matrix writer and camera. C99.
 *
 * See include/cap_matrix.h for the DEC-121 background.
 */
#include "cap_matrix.h"

#include <math.h>
#include <string.h>

/* Signed 16.16 fixed point holds +-32768; the integer part is a signed 16-bit
 * half and the fraction an unsigned 16-bit half, packed as one int32. */
#define CAP_FIX_ONE   65536.0
#define CAP_FIX_MAX   2147483647.0
#define CAP_FIX_MIN   (-2147483648.0)

/* Truncate toward zero to 16.16 and clamp into the representable range, setting
 * *clamped when the value had to be clamped. Truncation matches the old writer's
 * (int32_t)(v * 65536.0f), so a capture whose entries all fit comes out
 * byte-identical; only an overflow (which the old cast wrapped) differs.
 * Working in double keeps v * 65536 from overflowing an int32 the way that cast
 * did for a translation of 111518 (DEC-121). */
static int32_t quantize16_16(float v, int *clamped)
{
    double f = trunc((double)v * CAP_FIX_ONE);

    if (f > CAP_FIX_MAX) {
        f = CAP_FIX_MAX;
        *clamped = 1;
    } else if (f < CAP_FIX_MIN) {
        f = CAP_FIX_MIN;
        *clamped = 1;
    }
    return (int32_t)f;
}

int cap_matrix_encode(uint8_t buf[64], const float *m)
{
    int i, j, clamped = 0;

    memset(buf, 0, 64);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            int32_t f = quantize16_16(m[i * 4 + j], &clamped);   /* M[i][j] */
            uint32_t u = (uint32_t)f;
            size_t hi = (size_t)(i * 4 + j) * 2u;
            size_t lo = 32u + (size_t)(i * 4 + j) * 2u;

            buf[hi] = (uint8_t)(u >> 24);          /* integer half, big-endian */
            buf[hi + 1] = (uint8_t)(u >> 16);
            buf[lo] = (uint8_t)(u >> 8);           /* fraction, big-endian */
            buf[lo + 1] = (uint8_t)u;
        }
    }
    return clamped;
}

void cap_matrix_decode(const uint8_t buf[64], float out[16])
{
    int i;

    for (i = 0; i < 16; i++) {
        int16_t hi = (int16_t)(((uint16_t)buf[(i / 4) * 8 + (i % 4) * 2] << 8) |
                               (uint16_t)buf[(i / 4) * 8 + (i % 4) * 2 + 1]);
        uint16_t lo = (uint16_t)(((uint16_t)buf[32 + (i / 4) * 8 + (i % 4) * 2] << 8) |
                                 (uint16_t)buf[32 + (i / 4) * 8 + (i % 4) * 2 + 1]);
        int32_t v = ((int32_t)hi << 16) | lo;

        /* The decoder's element order: out[c*4+r] = M[r][c]. */
        out[(i % 4) * 4 + i / 4] = (float)v / 65536.0f;
    }
}

static void vec3_sub(const float a[3], const float b[3], float o[3])
{
    o[0] = a[0] - b[0];
    o[1] = a[1] - b[1];
    o[2] = a[2] - b[2];
}

static float vec3_dot(const float a[3], const float b[3])
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static void vec3_cross(const float a[3], const float b[3], float o[3])
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static void vec3_normalise(float a[3])
{
    float n = sqrtf(vec3_dot(a, a));

    if (n > 0.0f) {
        a[0] /= n;
        a[1] /= n;
        a[2] /= n;
    }
}

/* bt_view's view_look_at: the column-vector look-at, stored v[col*4+row]. */
static void look_at(float v[16], const float eye[3], const float centre[3],
                    const float up[3])
{
    float f[3], s[3], u[3];

    vec3_sub(centre, eye, f);
    vec3_normalise(f);
    vec3_cross(f, up, s);
    vec3_normalise(s);
    vec3_cross(s, f, u);
    memset(v, 0, 16 * sizeof(float));
    v[0] = s[0];  v[4] = s[1];  v[8]  = s[2];  v[12] = -vec3_dot(s, eye);
    v[1] = u[0];  v[5] = u[1];  v[9]  = u[2];  v[13] = -vec3_dot(u, eye);
    v[2] = -f[0]; v[6] = -f[1]; v[10] = -f[2]; v[14] = vec3_dot(f, eye);
    v[15] = 1.0f;
}

static float max_abs(const float *m, int n)
{
    float best = 0.0f;
    int i;

    for (i = 0; i < n; i++) {
        float a = fabsf(m[i]);

        if (a > best) {
            best = a;
        }
    }
    return best;
}

/* The largest power-of-two scale s (searched from 1 outward) such that s*MV and
 * P/s both fit CAP_SCALE_CAP. A similarity (eye scaled by s, projection by 1/s)
 * leaves every clip-space ratio unchanged, so the picture is identical. */
static float choose_scale(const float P[16], const float MV[16])
{
    float maxMV = max_abs(MV, 16);
    float maxP = max_abs(P, 16);
    int k;

    for (k = 0; k <= 60; k++) {
        int sign;

        for (sign = 0; sign < 2; sign++) {
            int e = sign ? -k : k;
            float s = ldexpf(1.0f, e);

            if (maxMV * s <= CAP_SCALE_CAP && maxP / s <= CAP_SCALE_CAP) {
                return s;
            }
        }
    }
    return 1.0f;
}

void cap_bbox(const int16_t *pos, int triCount, size_t triStride, size_t vtxStride,
              float bbMin[3], float bbMax[3])
{
    int i, k;

    for (k = 0; k < 3; k++) {
        bbMin[k] = 1e30f;
        bbMax[k] = -1e30f;
    }
    for (i = 0; i < triCount * 3; i++) {
        const int16_t *p = (const int16_t *)((const uint8_t *)pos +
                                             (size_t)(i / 3) * triStride +
                                             (size_t)(i % 3) * vtxStride);

        for (k = 0; k < 3; k++) {
            float v = (float)p[k];

            if (v < bbMin[k]) bbMin[k] = v;
            if (v > bbMax[k]) bbMax[k] = v;
        }
    }
    for (k = 0; k < 3; k++) {
        if (bbMin[k] > bbMax[k]) {
            bbMin[k] = -1.0f;
            bbMax[k] = 1.0f;
        }
    }
}

float cap_camera_build(const float bbMin[3], const float bbMax[3],
                       int viewW, int viewH, float P[16], float MV[16])
{
    const float up[3] = { 0.0f, 1.0f, 0.0f };
    float dir[3], az, el, centre[3], eye[3], radius;
    float v[16];
    float l, r, b, t, zn, zf;
    float s;
    int i, j, k;

    az = 45.0f * 3.14159265f / 180.0f;
    el = 30.0f * 3.14159265f / 180.0f;
    dir[0] = cosf(el) * cosf(az);
    dir[1] = sinf(el);
    dir[2] = cosf(el) * sinf(az);
    centre[0] = (bbMin[0] + bbMax[0]) * 0.5f;
    centre[1] = (bbMin[1] + bbMax[1]) * 0.5f;
    centre[2] = (bbMin[2] + bbMax[2]) * 0.5f;
    radius = 0.5f * sqrtf((bbMax[0] - bbMin[0]) * (bbMax[0] - bbMin[0]) +
                          (bbMax[1] - bbMin[1]) * (bbMax[1] - bbMin[1]) +
                          (bbMax[2] - bbMin[2]) * (bbMax[2] - bbMin[2]));
    if (radius < 0.001f) {
        radius = 1.0f;
    }
    eye[0] = centre[0] + dir[0] * radius * 4.0f;
    eye[1] = centre[1] + dir[1] * radius * 4.0f;
    eye[2] = centre[2] + dir[2] * radius * 4.0f;
    look_at(v, eye, centre, up);

    l = 1e30f; r = -1e30f; b = 1e30f; t = -1e30f;
    zn = 1e30f; zf = -1e30f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                float q[3], w[3];
                q[0] = (i ? bbMax[0] : bbMin[0]);
                q[1] = (j ? bbMax[1] : bbMin[1]);
                q[2] = (k ? bbMax[2] : bbMin[2]);
                w[0] = v[0] * q[0] + v[4] * q[1] + v[8] * q[2] + v[12];
                w[1] = v[1] * q[0] + v[5] * q[1] + v[9] * q[2] + v[13];
                w[2] = v[2] * q[0] + v[6] * q[1] + v[10] * q[2] + v[14];
                if (w[0] < l) l = w[0];
                if (w[0] > r) r = w[0];
                if (w[1] < b) b = w[1];
                if (w[1] > t) t = w[1];
                if (-w[2] < zn) zn = -w[2];
                if (-w[2] > zf) zf = -w[2];
            }
        }
    }
    if (r - l < 1e-4f) { l -= 0.5f; r += 0.5f; }
    if (t - b < 1e-4f) { b -= 0.5f; t += 0.5f; }
    {
        float mx = (r - l) * 0.08f, my = (t - b) * 0.08f;
        l -= mx; r += mx; b -= my; t += my;
    }
    {
        float w = r - l, h = t - b;
        float want = (viewH > 0) ? (float)viewW / (float)viewH : 4.0f / 3.0f;
        if (w / h < want) {
            float mid = (l + r) * 0.5f, half = h * want * 0.5f;
            l = mid - half;
            r = mid + half;
        } else {
            float mid = (b + t) * 0.5f, half = w / want * 0.5f;
            b = mid - half;
            t = mid + half;
        }
    }
    zn -= 1.0f;
    zf += 1.0f;

    /* guOrthoF (ultralib gu/ortho.c:15-32): w = 1, translate in row 3. */
    memset(P, 0, 16 * sizeof(float));
    P[0] = 2.0f / (r - l);                 /* [0][0] */
    P[5] = 2.0f / (t - b);                 /* [1][1] */
    P[10] = -2.0f / (zf - zn);             /* [2][2] */
    P[12] = -(r + l) / (r - l);            /* [3][0] */
    P[13] = -(t + b) / (t - b);            /* [3][1] */
    P[14] = -(zf + zn) / (zf - zn);        /* [3][2] */
    P[15] = 1.0f;                          /* [3][3] */

    /* MV row-major (m[r*4+c] = M[r][c]): view = (x,y,z,1) . MV, so the
     * translation is in the last row. view_look_at's column-vector layout is
     * already that (v[i*4+j] = M[i][j]), so it is a straight copy. */
    memcpy(MV, v, 16 * sizeof(float));

    /* DEC-121: keep every entry inside 16.16. Scale eye space by s and the
     * projection by 1/s; clip = P' * (s * MV) * v = P * MV * v, so x/w, y/w and
     * z/w are unchanged. */
    s = choose_scale(P, MV);
    for (i = 0; i < 16; i++) {
        MV[i] *= s;
        P[i] /= s;
    }
    return s;
}
