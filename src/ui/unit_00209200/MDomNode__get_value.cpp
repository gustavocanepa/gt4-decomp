#include "types.h"
struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct RefCounter;
struct Holder { char pad[0x30]; char *str; };

extern "C" void mDomNodeHandle__destroy(void *, s32) throw();
extern "C" void *mDomNode__initHandleFromCast(void *, s32) throw();
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(RefCounter *);
extern "C" void RefCounter__release(RefCounter *);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *);

extern "C" void MDomNode__get_value(s32 *dst, s32 a1) {
    struct F { s32 h[4]; char *s[4]; s32 pad[4]; Holder *obj[4]; } fr;
    Holder **po = &fr.obj[0];
    mDomNode__initHandleFromCast(po, a1);
    char *d = (*po)->str;
    char **ps = &fr.s[0];
    Rep *r = (Rep *)(d - 0x10);
    if (r->sel != 0) {
        d = func_005C2560(r);
    } else {
        r->ref++;
    }
    *ps = d;
    hString__allocateHandle(fr.h, ps);
    if (dst != fr.h) {
        s32 n = fr.h[0];
        if (n != 0)
            RefCounter__retain((RefCounter *)n);
        s32 old = *dst;
        if (old != 0)
            RefCounter__release((RefCounter *)old);
        *dst = n;
    }
    hStringHandle__destroy(fr.h, 2);
    Rep *q = (Rep *)(*ps - 0x10);
    if (--q->ref == 0) {
        s32 cap = q->cap + 0x10;
        adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
    }
    mDomNodeHandle__destroy(po, 2);
}
