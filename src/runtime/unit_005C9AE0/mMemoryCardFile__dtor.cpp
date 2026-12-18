#include "gt4/mMemoryCardFile.h"
typedef int s32;

extern void *mMemoryCardFile__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
struct VEntry_vcall_0 { short delta; short index; void (*fn)(void *, s32); };
static inline void vcall_0(char *o, s32 a0) {
    VEntry_vcall_0 *e = (VEntry_vcall_0 *)(*(char **)(o + 0x4c) + 0x8);
    e->fn(o + e->delta, a0);
}

extern "C" void mMemoryCardFile__dtor(void *self, s32 deleteFlags) {
    ((struct mMemoryCardFile *)self)->unk4 = &mMemoryCardFile__vtable;
    if (((struct mMemoryCardFile *)self)->unk14 != 0) {
        if (((struct mMemoryCardFile *)self)->unk10 != 0) {
            vcall_0((char *)*(void **)((char *)self + 0x10), 0x3);
        }
    }
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x18, 0x4, "RefCounter");
    }
}
