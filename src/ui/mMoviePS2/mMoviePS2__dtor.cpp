#include "gt4/mMoviePS2.h"
typedef int s32;

extern void *D_00618E40;
extern void *mMoviePS2__vtable;
extern "C" void func_001FE510(void *);
extern "C" void func_001FD5E8(void *);
extern "C" void mMovie__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mMoviePS2__dtor(struct mMoviePS2 *self, s32 deleteFlags) {
    self->unk4_pvoid = &mMoviePS2__vtable;
    func_001FE510(&D_00618E40);
    func_001FD5E8(&D_00618E40);
    mMovie__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x14, 0x4, "RefCounter");
    }
}
