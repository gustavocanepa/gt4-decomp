#include "gt4/mRaceCourseMapFacePS2.h"
typedef int s32;

extern void *mRaceCourseMapFacePS2__vtable;
extern "C" void mRaceCourseMapFace__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mRaceCourseMapFacePS2__dtor(struct mRaceCourseMapFacePS2 *self, s32 deleteFlags) {
    self->unk4 = &mRaceCourseMapFacePS2__vtable;
    mRaceCourseMapFace__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xe8, 0x4, "RefCounter");
    }
}
