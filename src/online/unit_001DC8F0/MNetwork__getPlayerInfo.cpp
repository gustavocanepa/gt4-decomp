#include "types.h"
struct RefCounter;
struct VE { s16 delta; s16 pad; s32 (*fn)(void *); };
struct Obj { char pad0[4]; char *vtbl; };

extern "C" void mNetworkHandle__destroy(void *, s32) throw();
extern "C" void mNetwork__initHandleFromCast(void *, s32) throw();
extern "C" s32 online__readWordFromGlobal0x64654C(s32);
extern "C" void func_001F5C10(void *, s32, s32);
extern "C" void hArrayHandle__destroy(void *, s32);
extern "C" void RefCounter__retain(RefCounter *);
extern "C" void RefCounter__release(RefCounter *);

extern "C" void MNetwork__getPlayerInfo(s32 *dst, s32 a1, s32 n, Obj **pobj) {
    struct F { s32 h[4]; s32 r[4]; s32 k[4]; } fr;
    mNetwork__initHandleFromCast(fr.h, a1);
    s32 v = online__readWordFromGlobal0x64654C(fr.h[0]);
    if (n > 0) {
        Obj *o = *pobj;
        VE *e = (VE *)(o->vtbl + 0x58);
        v = e->fn((char *)o + e->delta);
    }
    s32 *pk = fr.k;
    s32 *pr = fr.r;
    mNetwork__initHandleFromCast(pk, a1);
    func_001F5C10(pr, pk[0], v);
    if (dst != pr) {
        s32 x = pr[0];
        if (x != 0)
            RefCounter__retain((RefCounter *)x);
        s32 old = *dst;
        if (old != 0)
            RefCounter__release((RefCounter *)old);
        *dst = x;
    }
    hArrayHandle__destroy(pr, 2);
    mNetworkHandle__destroy(pk, 2);
    mNetworkHandle__destroy(fr.h, 2);
}
