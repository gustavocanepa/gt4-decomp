#include "types.h"
struct Blk { f32 f0; f32 f4; s32 f8; f32 fC; f32 f10; s32 f14; f32 f18; f32 f1C; s32 f20; };
extern "C" void pgluTriangleStrip3fv(s32, void *, s32, s32, s32, s32);
extern "C" Blk *pglAllocatePacket(s32);

extern "C" void func_00120540(f32 a, f32 b, f32 c, f32 d) {
    Blk *v = pglAllocatePacket(3);
    v->f4 = c;
    f32 sum = a + b;
    f32 diff = a - b;
    v->f10 = c;
    v->f18 = a;
    v->f1C = d;
    v->f0 = sum;
    v->fC = diff;
    v->f8 = 0;
    v->f14 = 0;
    v->f20 = 0;
    pgluTriangleStrip3fv(3, v, 0, 0, 0, 0);
}
