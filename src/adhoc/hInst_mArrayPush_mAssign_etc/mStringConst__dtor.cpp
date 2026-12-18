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
extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hInst__vtable;
extern void *mStringConst__vtable;

static inline void str_release(char *p) {
    Rep *q = (Rep *)(p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

struct mStringConstDtorLayout {
    char pad0[0x4];
    void *unk4;
    char *unk8;
};

extern "C" void mStringConst__dtor(struct mStringConstDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mStringConst__vtable;
    str_release(self->unk8);
    self->unk4 = &hInst__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC, 4, "RefCounter");
    }
}
