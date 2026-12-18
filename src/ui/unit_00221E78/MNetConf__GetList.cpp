#include "types.h"

struct RefCounter;
struct S;

struct Obj {
    char pad0[4];
    char *vt;
};

struct VEntry_298 {
    s16 delta;
    s16 index;
    void *(*fn)(void *, s32, u8 *);
};

extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mNetConf__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(S *arg0);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void mNetConfHandle__destroy(void *arg0, int arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);

extern "C" void MNetConf__GetList(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s5;
    s32 *p_s4;
    s32 *p_s1;
    char *obj;
    VEntry_298 *e;
    s32 t2;
    u8 *r;
    void *t1;
    s32 newVal;
    s32 oldVal;

    if (arg2 > 0) {
        hInt__initHandleFromCast(buf0, arg3);
        p_s5 = buf1;
        hString__initHandleFromCast(p_s5, (char *)arg3 + 4);
        p_s4 = buf3;
        mNetConf__initHandleFromCast(p_s4, arg1);
        obj = (char *)*p_s4;
        e = (VEntry_298 *)(((Obj *)obj)->vt + 0x298);
        obj = obj + e->delta;
        t2 = adhoc__readWordAt0x10_002FE250((S *)buf0[0]);
        r = adhoc__add0x10ToInput_00314920((u8 *)p_s5[0]);
        t1 = e->fn(obj, t2, r);
        p_s1 = buf2;
        adhoc__boxInt(p_s1, t1);
        if (arg0 != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s1, 0x2);
        mNetConfHandle__destroy(p_s4, 0x2);
        hStringHandle__destroy(p_s5, 0x2);
        HInt__dtor(buf0, 0x2);
    }
}
