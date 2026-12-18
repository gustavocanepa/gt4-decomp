#include "gt4/mCarFace.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mCarFace__vtable;
extern "C" void mModelStreamHandle__destroy(void *, s32);
extern "C" void mCarGarageHandle__destroy(void *, s32);
extern "C" void mCarModelHandle__destroy(void *, s32);
extern "C" void ui__destroyAndDeleteIfOwned(void *, s32);
extern "C" void RefHandle__destroy_00210710(void *, s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mWidget__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline void member_0(char *m) {
    if ((char *)m + 0x14 != 0) {
        char *p0 = m + 0x164;
        while (m + 0x14 != p0) {
            p0 -= 0x54;
            ui__destroyAndDeleteIfOwned((char *)p0 + 0x44, 0x2);
            ui__destroyAndDeleteIfOwned((char *)p0 + 0x34, 0x2);
            ui__destroyAndDeleteIfOwned((char *)p0 + 0x24, 0x2);
            ui__destroyAndDeleteIfOwned((char *)p0 + 0x14, 0x2);
        }
    }
    ui__destroyAndDeleteIfOwned(m + 0x4, 0x2);
}

extern "C" void mCarFace__dtor(void *self, s32 deleteFlags) {
    ((struct mCarFace *)self)->unk4 = &mCarFace__vtable;
    mModelStreamHandle__destroy((char *)self + 0x2ac, 0x2);
    mCarGarageHandle__destroy((char *)self + 0x2a8, 0x2);
    mCarModelHandle__destroy((char *)self + 0x2a4, 0x2);
    member_0((char *)self + 0x138);
    RefHandle__destroy_00210710((char *)self + 0xcc, 0x2);
    str_release((Str *)((char *)self + 0xa0));
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x2bc, 0x4, "RefCounter");
    }
}
