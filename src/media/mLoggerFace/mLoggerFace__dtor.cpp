#include "gt4/mLoggerFace.h"
typedef int s32;

extern void *mLoggerFace__vtable;
extern "C" void func_00228480(void *, s32);
extern "C" void func_001237E0(void *, s32);
extern "C" void mWidget__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mLoggerFace__dtor(void *self, s32 deleteFlags) {
    ((struct mLoggerFace *)self)->unk4 = &mLoggerFace__vtable;
    func_00228480((char *)self + 0xa8, 0x2);
    func_001237E0((char *)self + 0xa4, 0x2);
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0xb0, 0x4, "RefCounter");
    }
}
