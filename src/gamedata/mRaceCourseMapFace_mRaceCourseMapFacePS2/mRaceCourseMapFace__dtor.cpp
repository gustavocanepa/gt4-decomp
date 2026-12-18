#include "gt4/mRaceCourseMapFace.h"
typedef int s32;

extern "C" void ui__destroyAndDeleteIfOwned(void *arg0, s32 arg1);
extern "C" void mWidget__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mRaceCourseMapFace__vtable;

extern "C" void mRaceCourseMapFace__dtor(void *self, s32 deleteFlags) {
    ((struct mRaceCourseMapFace *)self)->unk4 = &mRaceCourseMapFace__vtable;
    ui__destroyAndDeleteIfOwned((char *)self + 0xB0, 2);
    ui__destroyAndDeleteIfOwned((char *)self + 0xA0, 2);
    mWidget__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC8, 4, "RefCounter");
    }
}
