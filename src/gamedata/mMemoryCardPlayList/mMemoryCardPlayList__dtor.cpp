#include "gt4/mMemoryCardPlayList.h"
typedef int s32;

extern "C" void func_005C1628(void *arg0);
extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mMemoryCardPlayList__vtable;

extern "C" void mMemoryCardPlayList__dtor(struct mMemoryCardPlayList *self, s32 deleteFlags) {
    self->unk4 = &mMemoryCardPlayList__vtable;
    if (self->unk14 != 0) {
        func_005C1628(self->unk10);
    }
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x1C, 4, "RefCounter");
    }
}
