#include "gt4/mManager.h"
typedef int s32;

extern void *mManager__vtable;
extern "C" void func_005D8B18(void *, void *);
extern "C" void func_003041B8(void *, s32);
extern "C" void func_0024E378(void *, s32);
extern "C" void *func_005D9F58(void);
extern "C" void func_00326798(void *, s32, s32, const void *);
extern "C" void hObject__dtor(void *, s32);
static inline void member_0(char *m) {
    if (*(void **)(m + 0x8) != 0) {
        func_005D8B18(m, *(void **)((char *)*(void **)(m + 0x4) + 0x4));
        *(void **)((char *)*(void **)(m + 0x4) + 0x8) = *(void **)(m + 0x4);
        *(void **)((char *)*(void **)(m + 0x4) + 0x4) = 0x0;
        *(void **)((char *)*(void **)(m + 0x4) + 0xc) = *(void **)(m + 0x4);
        *(void **)(m + 0x8) = 0x0;
    }
}
static inline void member_1(char *m) {
    if (*(void **)(m + 0x8) != 0) {
        func_005D8B18(m, *(void **)((char *)*(void **)(m + 0x4) + 0x4));
        *(void **)((char *)*(void **)(m + 0x4) + 0x8) = *(void **)(m + 0x4);
        *(void **)((char *)*(void **)(m + 0x4) + 0x4) = 0x0;
        *(void **)((char *)*(void **)(m + 0x4) + 0xc) = *(void **)(m + 0x4);
        *(void **)(m + 0x8) = 0x0;
    }
    void *p0 = *(void **)(m + 0x4);
    void *r4 = func_005D9F58();
    func_00326798(p0, 0x18, 0x4, *(void **)(r4));
}

extern "C" void mManager__dtor(void *self, s32 deleteFlags) {
    ((struct mManager *)self)->unk4 = &mManager__vtable;
    member_0((char *)self + 0x10);
    func_003041B8((char *)self + 0x24, 0x2);
    func_0024E378((char *)self + 0x20, 0x2);
    member_1((char *)self + 0x10);
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x30, 0x4, "RefCounter");
    }
}
