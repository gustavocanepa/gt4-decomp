/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "graph_view.h"

extern "C" s32 func_001236A0(GraphView *, s32);
extern "C" GraphRow *func_00123500(s32);
extern "C" void pgluTriangleStrip3fv(s32, void *, void *, void *, s32, s32);
extern "C" f32 *pglAllocatePacket(s32);
extern "C" s32 func_004AA0D0(f32, f32, f32, f32, f32);

extern "C" void func_001218C0(GraphView *self, s32 ch, GraphSampleFn fn, GraphColor *col, f32 y0, f32 scale) {
    if (func_001236A0(self, ch) == 0) return;
    if (func_00123500(ch)->hidden != 0) return;
    {
        GraphGrid *wave = self->grid;
        f32 step = wave->step;
        f32 s = self->left;
        f32 e = self->right;
        f32 inv = 1.0f / step;
        s32 count = wave->count[ch];
        s32 lo = (s32)(s * inv) - 1;
        s32 hi = (s32)(e * inv) + 1;
        if (lo < 0) lo = 0;
        if (!(hi < count)) hi = count - 1;
        f32 fl = (f32)lo * step;
        f32 fh = (f32)hi * step;
        if (e < fl) return;
        if (fh < s) return;
        {
            s32 diff = hi - lo;
            s32 stride = 1;
            if (diff >= 0x3E9) {
                f32 st0 = step;
                do {
                    stride++;
                    step += st0;
                } while (diff / stride >= 0x3E9);
            }
            f32 r = col->rgba[0];
            f32 g = col->rgba[1];
            f32 b = col->rgba[2];
            f32 a = col->rgba[3];
            f32 x = fl;
            s32 i;
            s32 n = 0;
            s32 col0 = func_004AA0D0(r, g, b, a, 128.0f);
            f32 *v = pglAllocatePacket(0x30);
            s32 *c = (s32 *)pglAllocatePacket(0x10);
            GraphSample *src = wave->samples[ch];
            for (i = lo; i <= hi; i += stride) {
                f32 val = fn(&src[i]);
                f32 y = y0 + val * scale;
                s32 col1 = func_004AA0D0(r, g, b, a, val * 127.0f + 128.0f);
                v[n * 3] = x;
                v[n * 3 + 3] = x;
                v[n * 3 + 1] = y;
                v[n * 3 + 2] = 0.0f;
                v[n * 3 + 4] = y0;
                v[n * 3 + 5] = 0.0f;
                c[n] = col1;
                c[n + 1] = col0;
                n += 2;
                if (n == 0x40) {
                    pgluTriangleStrip3fv(n, v, 0, c, 0, 0);
                    v = pglAllocatePacket(0x30);
                    c = (s32 *)pglAllocatePacket(0x10);
                    v[0] = x;
                    v[3] = x;
                    v[1] = y;
                    v[2] = 0.0f;
                    v[4] = y0;
                    v[5] = 0.0f;
                    c[0] = col1;
                    c[1] = col0;
                    n = 2;
                }
                x += step;
            }
            if (n >= 4) pgluTriangleStrip3fv(n, v, 0, c, 0, 0);
        }
    }
}
