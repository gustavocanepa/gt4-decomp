#include "gt4/mListItem.h"
typedef int s32;

extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mListItem__vtable;

extern "C" void mListItem__dtor(struct mListItem *self, s32 deleteFlags) {
    self->unk4 = &mListItem__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x20, 4, "RefCounter");
    }
}
