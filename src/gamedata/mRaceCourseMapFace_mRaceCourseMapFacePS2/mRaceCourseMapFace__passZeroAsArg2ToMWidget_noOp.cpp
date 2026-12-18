#include "types.h"

extern void mWidget__noOp(s32 a0, s32 a1, s32 a2);

void mRaceCourseMapFace__passZeroAsArg2ToMWidget_noOp(s32 a0, s32 a1)
{
    mWidget__noOp(a0, a1, 0);
}
