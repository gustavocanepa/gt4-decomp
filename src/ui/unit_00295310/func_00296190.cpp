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

extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *r);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefHandle__initRetained_002106E0(void *arg0, s32 *arg1);
extern "C" void RefHandle__destroy_00210710(void *arg0, int arg1);
extern "C" void func_00265F48(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void func_00296190(char *arg0, char **arg1) {
    s32 buf0[4];
    s32 sp10;
    s32 newVal;
    s32 oldVal;
    s32 *s1;

    if (arg1 != (char **)(arg0 + 0xFC)) {
        char **s2 = (char **)(arg0 + 0xFC);
        Rep *q = (Rep *)(*s2 - 0x10);
        if (--q->ref == 0) {
            s32 size = q->cap + 0x10;
            adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
        }
        char *d = *arg1;
        Rep *r = (Rep *)(d - 0x10);
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            r->ref++;
        }
        *s2 = d;
    }

    s1 = (s32 *)(arg0 + 0x11C);
    sp10 = 0;
    RefHandle__initRetained_002106E0(buf0, &sp10);
    if (s1 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *s1 = newVal;
    }
    RefHandle__destroy_00210710(buf0, 2);
    func_00265F48(arg0, 0);
}
