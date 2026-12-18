#include "gt4/mMemoryCardManager.h"
typedef int s32;

extern void *mMemoryCardManager__vtable;
extern "C" void func_001D2518(void *, s32);
extern "C" void mProgressHandle__destroy(void *, s32);
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
struct VEntry_vcall_0 { short delta; short index; void (*fn)(void *, s32); };
static inline void vcall_0(char *o, s32 a0) {
    VEntry_vcall_0 *e = (VEntry_vcall_0 *)(*(char **)(o + 0x0) + 0x8);
    e->fn(o + e->delta, a0);
}
struct VEntry_vcall_1 { short delta; short index; void (*fn)(void *, s32); };
static inline void vcall_1(char *o, s32 a0) {
    VEntry_vcall_1 *e = (VEntry_vcall_1 *)(*(char **)(o + 0x4c) + 0x8);
    e->fn(o + e->delta, a0);
}
static inline void member_0(char *m) {
    if (*(void **)(m) != 0) {
        func_001D2518(*(void **)(m), 0x3);
    }
    *(void **)(m) = 0x0;
}
static inline void member_1(char *m) {
    if (*(void **)(m) != 0) {
        vcall_0((char *)*(void **)(m), 0x3);
    }
    *(void **)(m) = 0x0;
}

extern "C" void mMemoryCardManager__dtor(void *self, s32 deleteFlags) {
    ((struct mMemoryCardManager *)self)->unk4 = &mMemoryCardManager__vtable;
    member_0((char *)self + 0x20);
    member_1((char *)self + 0x1c);
    if (((struct mMemoryCardManager *)self)->unk24 != 0) {
        vcall_1((char *)*(void **)((char *)self + 0x24), 0x3);
    }
    if (((struct mMemoryCardManager *)self)->unk20 != 0) {
        func_001D2518(((struct mMemoryCardManager *)self)->unk20, 0x3);
    }
    if (((struct mMemoryCardManager *)self)->unk1C != 0) {
        vcall_0((char *)*(void **)((char *)self + 0x1c), 0x3);
    }
    if (((struct mMemoryCardManager *)self)->unk18 != 0) {
        vcall_1((char *)*(void **)((char *)self + 0x18), 0x3);
    }
    mProgressHandle__destroy((char *)self + 0x10, 0x2);
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x34, 0x4, "RefCounter");
    }
}
