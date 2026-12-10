/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
static inline f32 minf(const f32 &a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
struct O { char p[4]; f32 lo; char p2[4]; f32 span; int p3; unsigned char clamp; };
extern "C" int func_00422A20(f32);
extern "C" f32 func_0042A290(O *o, f32 x) {
    if (o->clamp) {
        return minf(x, o->lo + o->span);
    }
    f32 s = o->span;
    f32 lo = o->lo;
    f32 d = x - lo;
    if (s != 0.0f) {
        d -= s * (f32)func_00422A20(d / s);
    }
    return d + lo;
}
