#include "types.h"

/* Fills the rectangle (x, y, w, h) with its four corners cut off by `corner` pixels: an octagon
 * sent as an 8-vertex triangle strip (z = 0), rows top to bottom, left vertex before right. */

extern "C" f32 *pglAllocatePacket(s32 arg0);
extern "C" void pgluTriangleStrip3fv(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

extern "C" void func_003AFBB8(s32 x, s32 y, s32 w, s32 h, s32 corner) {
    volatile f32 *v = pglAllocatePacket(6);

    v[0] = x + corner;
    v[1] = y;
    v[2] = 0.0f;
    v[3] = x + w - corner;
    v[4] = y;
    v[5] = 0.0f;
    v[6] = x;
    v[7] = y + corner;
    v[8] = 0.0f;
    v[9] = x + w;
    v[10] = y + corner;
    v[11] = 0.0f;
    v[12] = x;
    v[13] = y + h - corner;
    v[14] = 0.0f;
    v[15] = x + w;
    v[16] = y + h - corner;
    v[17] = 0.0f;
    v[18] = x + corner;
    v[19] = y + h;
    v[20] = 0.0f;
    v[21] = x + w - corner;
    v[22] = y + h;
    v[23] = 0.0f;

    pgluTriangleStrip3fv(8, (void *)v, 0, 0, 0, 0);
}
