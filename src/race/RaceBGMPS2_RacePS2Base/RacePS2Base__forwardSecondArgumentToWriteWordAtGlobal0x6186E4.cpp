#include "types.h"

extern void startup__writeWordAtGlobal0x6186E4(s32);

void RacePS2Base__forwardSecondArgumentToWriteWordAtGlobal0x6186E4(s32 a0, s32 a1)
{
    startup__writeWordAtGlobal0x6186E4(a1);
}
