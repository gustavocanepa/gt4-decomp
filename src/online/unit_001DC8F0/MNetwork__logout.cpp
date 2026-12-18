#include "types.h"
struct RefCounter;

extern "C" void mNetworkHandle__destroy(void *, s32) throw();
extern "C" void mNetwork__initHandleFromCast(void *, s32) throw();
extern "C" u32 func_001F1578(s32);
extern "C" s32 func_001F16A8(s32);
extern "C" s32 func_001F2308(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(RefCounter *);
extern "C" void RefCounter__release(RefCounter *);

static inline void assign(s32 *dst, s32 *src) {
    if (dst != src) {
        s32 x = *src;
        if (x != 0)
            RefCounter__retain((RefCounter *)x);
        s32 old = *dst;
        if (old != 0)
            RefCounter__release((RefCounter *)old);
        *dst = x;
    }
}

extern "C" void MNetwork__logout(s32 *dst, s32 a1) {
    struct F { s32 h[4]; s32 r[4]; } fr;
    mNetwork__initHandleFromCast(fr.h, a1);
    if (func_001F1578(fr.h[0]) == 0 || func_001F2308(fr.h[0]) == 0 || func_001F16A8(fr.h[0]) == 0) {
        s32 *pr = fr.r;
        adhoc__boxInt(pr, 0);
        assign(dst, pr);
        HInt__dtor(pr, 2);
        mNetworkHandle__destroy(fr.h, 2);
    } else {
        s32 *pr = fr.r;
        adhoc__boxInt(pr, 1);
        assign(dst, pr);
        HInt__dtor(pr, 2);
        mNetworkHandle__destroy(fr.h, 2);
    }
}
