#include "gt4/mLoggerFace.h"
typedef int s32;

extern void *mLoggerFace__vtable;
extern "C" void mProgressHandle__destroy(void *, s32);
extern "C" void mLoggerControlHandle__destroy(void *, s32);
extern "C" void mWidget__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mLoggerFace__dtor(void *self, s32 deleteFlags) {
    ((struct mLoggerFace *)self)->unk4 = &mLoggerFace__vtable;
    mProgressHandle__destroy((char *)self + 0xa8, 0x2);
    mLoggerControlHandle__destroy((char *)self + 0xa4, 0x2);
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xb0, 0x4, "RefCounter");
    }
}
