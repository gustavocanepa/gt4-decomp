#include "types.h"

extern void mColorChipFace__noOp(s32 a0, s32 a1, s32 a2);

void mRaceCourseMapFacePS2__passZeroAsArg2ToMColorChipFace_noOp(s32 a0, s32 a1)
{
    mColorChipFace__noOp(a0, a1, 0);
}
