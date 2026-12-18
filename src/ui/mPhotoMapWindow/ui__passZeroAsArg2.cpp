#include "types.h"

extern void func_00206888(s32 a0, s32 a1, s32 a2);

void ui__passZeroAsArg2(s32 a0, s32 a1)
{
    func_00206888(a0, a1, 0);
}
