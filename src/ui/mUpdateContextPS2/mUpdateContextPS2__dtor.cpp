#include "gt4/mUpdateContextPS2.h"
typedef int s32;

extern void *mUpdateContextPS2__vtable;
extern "C" void func_005D90F8(void *, void *);
extern "C" void *func_005DA140(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const void *);
extern "C" void func_00105280(void *, s32);
extern "C" void func_0055FA30(void *, s32);
extern "C" void func_00574DA8(void *, s32);
extern "C" void mUpdateContext__dtor(void *, s32);
struct VEntry_vcall_0 { short delta; short index; void (*fn)(void *, s32); };
static inline void vcall_0(char *o, s32 a0) {
    VEntry_vcall_0 *e = (VEntry_vcall_0 *)(*(char **)(o + 0xd0) + 0x8);
    e->fn(o + e->delta, a0);
}
static inline void member_0(char *m) {
    if (*(void **)(m + 0x8) != 0) {
        func_005D90F8(m, *(void **)((char *)*(void **)(m + 0x4) + 0x4));
        *(void **)((char *)*(void **)(m + 0x4) + 0x8) = *(void **)(m + 0x4);
        *(void **)((char *)*(void **)(m + 0x4) + 0x4) = 0x0;
        *(void **)((char *)*(void **)(m + 0x4) + 0xc) = *(void **)(m + 0x4);
        *(void **)(m + 0x8) = 0x0;
    }
    void *p0 = *(void **)(m + 0x4);
    void *r1 = func_005DA140();
    adhoc__deallocateAligned(p0, 0x1c, 0x4, *(void **)(r1));
}

extern "C" void mUpdateContextPS2__dtor(void *self, s32 deleteFlags) {
    ((struct mUpdateContextPS2 *)self)->unk4 = &mUpdateContextPS2__vtable;
    member_0((char *)self + 0x424);
    func_00105280((char *)self + 0x3e4, 0x2);
    if ((char *)self + 0x1a0 != 0) {
        char *p1 = (char *)self + 0x348;
        while ((char *)self + 0x1a0 != p1) {
            p1 -= 0xd4;
            vcall_0(p1, 0x2);
        }
    }
    func_0055FA30((char *)self + 0x160, 0x2);
    func_00574DA8((char *)self + 0x130, 0x2);
    mUpdateContext__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x434, 0x4, "RefCounter");
    }
}
