#include "types.h"
#include "sync_entry.h"
extern "C" s32 func_00535780(s32);
extern "C" s32 func_00536CF8(void);
extern "C" s32 func_00536D38(void);
static inline s32 call(u32 a, const char *b, s32 c) { return D_0064B4B4->f04(a, b, c); }
extern "C" s32 func_0052F2D8(u32 a0, const char *a1, s32 a2) {
    s32 r = func_00535780(func_00536CF8());
    if (r != 0) return r;
    s32 s0 = call(a0, a1, a2);
    s32 t = func_00535780(func_00536D38());
    r = (t == 0) ? s0 : t;
    return r;
}
