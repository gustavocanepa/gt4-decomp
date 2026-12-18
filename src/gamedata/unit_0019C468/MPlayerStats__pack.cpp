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

struct Str {
    char *p;
    char pad[12];
};

struct Handle {
    void *p;
    char pad[0xC];
};

extern "C" void mPlayerStatsHandle__destroy(void *arg0, int arg1);
extern "C" void mPlayerStats__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0019DAA8(Str *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

extern "C" void MPlayerStats__pack(void **arg0, void *arg1) {
    Handle r[2];
    Str s;
    Handle h;


    Handle *ph = &h;
    Str *ps = &s;
    mPlayerStats__initHandleFromCast(ph, arg1);
    func_0019DAA8(ps, ph->p);
    hString__allocateHandle(r, ps);
    if ((void *)arg0 != (void *)r) {
        void *p = r[0].p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*arg0 != 0) {
            RefCounter__release(*arg0);
        }
        *arg0 = p;
    }
    hStringHandle__destroy(r, 2);
    {
        Rep *q = (Rep *)(ps->p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
    mPlayerStatsHandle__destroy(ph, 2);
}
