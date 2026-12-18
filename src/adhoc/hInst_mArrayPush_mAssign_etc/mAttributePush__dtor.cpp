#include "types.h"

extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hInst__vtable;

struct mAttributePushDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mAttributePush__dtor(struct mAttributePushDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &hInst__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC, 4, "RefCounter");
    }
}
