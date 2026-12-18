#include "types.h"
struct RefCounter;
struct Str { char *p; };

extern char D_006959D8[];

extern "C" void mNetworkHandle__destroy(void *, s32) throw();
extern "C" void mNetwork__initHandleFromCast(void *, s32) throw();
extern "C" s32 func_001F6930(s32, s32, const char *);
extern "C" void HInt__dtor(void *, s32);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" Str *adhoc__add0x10ToInput_00314920(s32);
extern "C" void RefCounter__retain(RefCounter *);
extern "C" void RefCounter__release(RefCounter *);

static inline const char *cstr(Str *s) {
    char *d = s->p;
    s32 len = ((s32 *)d)[-4];
    if (len == 0)
        return D_006959D8;
    d[len] = 0;
    return s->p;
}

extern "C" void MNetwork__gjoinLAN(s32 *dst, s32 a1, s32 n, s32 *obj) {
    struct F { s32 h[4]; s32 k[4]; s32 s[4]; s32 r[4]; } fr;
    if (n >= 2) {
        mNetwork__initHandleFromCast(fr.h, a1);
        s32 *pk = fr.k;
        hInt__initHandleFromCast(pk, obj);
        s32 sv = adhoc__readWordAt0x10_002FE250(pk[0]);
        s32 *ps = fr.s;
        hString__initHandleFromCast(ps, obj + 1);
        s32 h0 = fr.h[0];
        Str *p = adhoc__add0x10ToInput_00314920(ps[0]);
        s32 v = func_001F6930(h0, sv, cstr(p));
        s32 *pr = fr.r;
        adhoc__boxInt(pr, v != 0);
        if (dst != pr) {
            s32 x = pr[0];
            if (x != 0)
                RefCounter__retain((RefCounter *)x);
            s32 old = *dst;
            if (old != 0)
                RefCounter__release((RefCounter *)old);
            *dst = x;
        }
        HInt__dtor(pr, 2);
        hStringHandle__destroy(ps, 2);
        HInt__dtor(pk, 2);
        mNetworkHandle__destroy(fr.h, 2);
    }
}
