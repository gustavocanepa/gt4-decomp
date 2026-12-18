#include "gt4/mTextFace.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mTextFace__vtable;
extern "C" void RefHandle__destroy_002B6EA8(void *, s32);
extern "C" void ui__destroyAndDeleteIfOwned(void *, s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mWidget__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)s->p - 1;
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

struct MemberA0 {
    char pad0[0x10];
    Str str10;
    char pad14[0x2C];
};

static inline void member_dtor_0(MemberA0 *m) {
    str_release(&m->str10);
    ui__destroyAndDeleteIfOwned(m, 2);
}

struct mTextFaceInternal {
    void *vptr0;
    void *unk4;
    s32 unk8;
    s32 unkC;
    char pad10[0x90];
    MemberA0 memberA0;
    char memberE0[0x24];
    void *unk104;
};

extern "C" void mTextFace__dtor(mTextFaceInternal *self, s32 deleteFlags) {
    self->unk4 = &mTextFace__vtable;
    RefHandle__destroy_002B6EA8(&self->unk104, 0x2);
    ui__destroyAndDeleteIfOwned(self->memberE0, 0x2);
    member_dtor_0(&self->memberA0);
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x120, 0x4, "RefCounter");
    }
}
