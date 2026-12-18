#include "gt4/mWidget.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mWidget__vtable;
extern "C" void func_00255058(void *);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const void *);
extern "C" void mTransformHandle__destroy(void *, s32);
extern "C" void func_005DD9C0(void *);
extern "C" void *func_005DEA88(void);
extern "C" void mWindowContextHandle__destroy(void *, s32);
extern "C" void RefCounter__releaseWeak(void *);
extern "C" void hModule__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)s->p - 1;
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

struct Member60 {
    char pad0[4];
    void *p0;
    char pad8[0x24];
};

static inline void member_0(Member60 *m) {
    mTransformHandle__destroy(&m->pad8[0], 0x2);
    func_005DD9C0(m);
    void *p0 = m->p0;
    void *r3 = func_005DEA88();
    adhoc__deallocateAligned(p0, 0xc, 0x4, *(void **)(r3));
}

struct mWidgetInternal {
    void *vptr0;
    void *unk4;
    s32 unk8;
    s32 unkC;
    char pad10[0x1C];
    void *unk2C;
    char pad30[0x30];
    Member60 member60;
    Str str8C;
    void *unk90;
    Str str94;
};

extern "C" void mWidget__dtor(mWidgetInternal *self, s32 deleteFlags) {
    self->unk4 = &mWidget__vtable;
    func_00255058(self->unk90);
    str_release(&self->str94);
    str_release(&self->str8C);
    member_0(&self->member60);
    mWindowContextHandle__destroy(self->pad30, 0x2);
    if (self->unk2C != 0) {
        RefCounter__releaseWeak(self->unk2C);
    }
    hModule__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xa0, 0x4, "RefCounter");
    }
}
