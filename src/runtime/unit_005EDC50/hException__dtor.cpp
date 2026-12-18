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

struct HString {
    s32 m0;
    void *vtbl;
    char pad8[8];
    char *p;
};

extern char hException__vtable[];
extern char D_0069D7C8[];

extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void hObject__dtor(void *p, s32 flags);

extern "C" void hException__dtor(struct HString *self, s32 flags) {
    self->vtbl = hException__vtable;
    {
        Rep *q = (Rep *)(self->p - 0x10);
        if (--q->ref == 0) {
            s32 size = q->cap + 0x10;
            adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
        }
    }
    hObject__dtor(self, 0);
    if (flags & 1) {
        return adhoc__deallocateAligned(self, 0x14, 4, D_0069D7C8);
    }
}
