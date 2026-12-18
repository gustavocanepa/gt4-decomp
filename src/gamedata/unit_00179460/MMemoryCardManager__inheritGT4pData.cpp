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
};

struct Obj;

struct H {
    char pad0[0x1C];
    Obj *p1C;
};

extern Rep D_00659FA8;

extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void mMemoryCardManagerHandle__destroy(void *arg0, int arg1);
extern "C" void *mMemoryCardManager__initHandleFromCast(void *arg0);
extern "C" s32 func_001D4698(Obj *arg0);
extern "C" const char *GT4MC__getFileResultString(s32 arg0);

static inline H *get(H **p) {
    return *p;
}

extern "C" void MMemoryCardManager__inheritGT4pData(s32 *arg0) {
    H *buf[8];
    Str s;
    Str *ps;
    s32 newVal;
    s32 oldVal;
    s32 id;
    const char *src;
    mMemoryCardManager__initHandleFromCast(buf);
    id = func_001D4698(get(buf)->p1C);
    mMemoryCardManagerHandle__destroy(buf, 2);
    ps = &s;
    src = GT4MC__getFileResultString(id);
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        ps->p = d;
    }
    func_005C2630(ps, 0, -1, src, func_0057F260(src));
    hString__allocateHandle(buf, ps);
    if ((void *)arg0 != (void *)buf) {
        newVal = (s32)buf[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    hStringHandle__destroy(buf, 2);
    {
        Rep *q = (Rep *)(ps->p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
}
