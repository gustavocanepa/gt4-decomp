#include "types.h"

struct RefCounter;

struct Obj {
    char pad0[4];
    char *vt;
};

struct VEntry {
    s16 delta;
    s16 index;
    void *(*fn)(void *, u8 *, u8 *, u8 *);
};

extern "C" void func_00221B28(void *arg0, void *arg1);
extern "C" void func_00312370(void *arg0, void *arg1);
extern "C" u8 *func_00314920(u8 *arg0);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void func_00312318(void *arg0, int arg1);
extern "C" void func_00221AD0(void *arg0, int arg1);

extern "C" void MNetConf__EditFiles(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 buf4[4];
    s32 *p_s5;
    s32 *p_s6;
    s32 *p_s7;
    s32 *p_s1;
    char *obj;
    VEntry *e;
    u8 *r1;
    u8 *r2;
    u8 *r3;
    void *t1;
    s32 newVal;
    s32 oldVal;

    if (arg2 >= 0x3) {
        func_00221B28(buf0, arg1);
        p_s7 = buf1;
        func_00312370(p_s7, arg3);
        p_s6 = buf2;
        func_00312370(p_s6, (char *)arg3 + 0x4);
        p_s5 = buf3;
        func_00312370(p_s5, (char *)arg3 + 0x8);
        obj = (char *)buf0[0];
        e = (VEntry *)(((Obj *)obj)->vt + 0x300);
        obj = obj + e->delta;
        r1 = func_00314920((u8 *)p_s7[0]);
        r2 = func_00314920((u8 *)p_s6[0]);
        r3 = func_00314920((u8 *)p_s5[0]);
        t1 = e->fn(obj, r1, r2, r3);
        p_s1 = buf4;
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
        func_00312318(p_s5, 0x2);
        func_00312318(p_s6, 0x2);
        func_00312318(p_s7, 0x2);
        func_00221AD0(buf0, 0x2);
    }
}
