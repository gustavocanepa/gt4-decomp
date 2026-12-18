#include "types.h"

extern "C" void func_0021C9D8(void *arg0);
extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mModelStream__vtable;
extern void *mStream__vtable;

struct mModelStreamDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mModelStream__dtor(struct mModelStreamDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mModelStream__vtable;
    func_0021C9D8(self);
    self->unk4 = &mStream__vtable;
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x2C, 4, "RefCounter");
    }
}
