#include "types.h"
struct VEntry { short delta; short index; s32 (*fn)(void *); };
struct VObj { char pad[4]; VEntry *vtbl; };
static inline s32 vcall(char *o) {
    VEntry *e = &((VObj *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" void mNetworkHandle__destroy(void *, s32) throw();
extern "C" s32 online__readWordFromGlobal0x645FAC(s32);
extern "C" void func_001F4EB8(void *, s32, s32);
extern "C" void hArrayHandle__destroy(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void MNetwork__getGamePlayers(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4], buf1[4];
    s32 t1, nv, ov;
    s32 *p;
    mNetwork__initHandleFromCast(buf0, arg1);
    t1 = online__readWordFromGlobal0x645FAC(buf0[0]);
    if (arg2 > 0) t1 = vcall(*arg3);
    p = buf1;
    func_001F4EB8(p, buf0[0], t1);
    if (arg0 != p) {
        nv = *p;
        if (nv != 0) RefCounter__retain(nv);
        ov = *arg0;
        if (ov != 0) RefCounter__release(ov);
        *arg0 = nv;
    }
    hArrayHandle__destroy(p, 2);
    mNetworkHandle__destroy(buf0, 2);
}
