#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

extern "C" void RefHandle__initRetained_002106E0(void *arg0, s32 *arg1);
extern "C" void RefHandle__destroy_00210710(void *arg0, int arg1);
extern "C" void func_00265F48(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *r);

extern "C" void func_00296870(char *arg0, char **arg1) {
    s32 buf0[4];
    s32 sp10;
    s32 newVal;
    s32 oldVal;
    s32 *dst;
    char *self = arg0;
    char **s2 = (char **)(self + 0x10C);

    if ((void *)arg1 != (void *)s2) {
        Rep *q = (Rep *)(*s2 - 0x10);
        if (--q->ref == 0) {
            s32 size = q->cap + 0x10;
            adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
        }
        char *v = *arg1;
        Rep *r = (Rep *)(v - 0x10);
        if (r->sel != 0) {
            v = func_005C2560(r);
        } else {
            r->ref++;
        }
        *s2 = v;
    }

    dst = (s32 *)(self + 0x12C);
    sp10 = 0;
    RefHandle__initRetained_002106E0(buf0, &sp10);
    if ((void *)dst != (void *)buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *dst = newVal;
    }
    RefHandle__destroy_00210710(buf0, 2);
    func_00265F48(self, 0);
}
