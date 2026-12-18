#include "types.h"
#include "gt4/RaceBGMBase.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char RaceBGMBase__vtable[];
s32 RaceBGMBase__storeAddress0x67D768At0x4(struct RaceBGMBase *arg0) {
    arg0->unk4 = (s32)RaceBGMBase__vtable;
}
