#include "types.h"
#include "gt4/RaceSplitDisplayBase.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char RaceSplitDisplayBase__vtable[];
s32 RaceSplitDisplayBase__initWordAt0x4AndPointerAt0x0(struct RaceSplitDisplayBase *arg0) {
    arg0->unk4 = 0;
    arg0->unk0 = (s32)RaceSplitDisplayBase__vtable;
}
