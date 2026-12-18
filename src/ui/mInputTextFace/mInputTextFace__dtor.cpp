/* Deleting destructor of mInputTextFace (object size 0xDF0, large because of the member block at 0x578; freed with the allocator name "RefCounter" when bit 0 of flags is set).
 * Members go in reverse order: the object at 0x578 (func_004B4400), six 0x10-byte objects at 0x154, 0x144, 0x134, 0x124, 0x114 and 0x104 and one at 0xE0 (all ui__destroyAndDeleteIfOwned, 2),
 * then the member at 0xA0, whose destructor (member_dtor_0) releases the std::string at +0x10 and then runs ui__destroyAndDeleteIfOwned on +0. The mWidget base destructor finishes it.
 * The repeated ui__destroyAndDeleteIfOwned calls are individual members, not a loop, because the offsets are not evenly spaced as a whole. */
#include "gt4/mInputTextFace.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mInputTextFace__vtable;
extern "C" void func_004B4400(void *, s32);
extern "C" void ui__destroyAndDeleteIfOwned(void *, s32);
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


static inline void member_dtor_0(char *m) {
    str_release((Str *)(m + 0x10));
    ui__destroyAndDeleteIfOwned(m, 2);
}
extern "C" void mInputTextFace__dtor(void *self, s32 flags) {
    ((struct mInputTextFace *)self)->unk4 = &mInputTextFace__vtable;
    func_004B4400((char *)self + 0x578, 0x2);
    ui__destroyAndDeleteIfOwned((char *)self + 0x154, 0x2);
    ui__destroyAndDeleteIfOwned((char *)self + 0x144, 0x2);
    ui__destroyAndDeleteIfOwned((char *)self + 0x134, 0x2);
    ui__destroyAndDeleteIfOwned((char *)self + 0x124, 0x2);
    ui__destroyAndDeleteIfOwned((char *)self + 0x114, 0x2);
    ui__destroyAndDeleteIfOwned((char *)self + 0x104, 0x2);
    ui__destroyAndDeleteIfOwned((char *)self + 0xe0, 0x2);
    member_dtor_0((char *)self + 0xa0);
    mWidget__dtor(self, 0x0);
    if ((flags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xdf0, 0x4, "RefCounter");
    }
}
