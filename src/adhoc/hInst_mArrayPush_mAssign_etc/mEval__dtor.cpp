#include "types.h"

extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void *func_0031B500(s32 arg0);

extern void *hInst__vtable;
extern void *mEval__vtable;

struct mEvalDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mEval__dtor(struct mEvalDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mEval__vtable;
    func_0031B500(0);
    self->unk4 = &hInst__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 8, 4, "RefCounter");
    }
}
