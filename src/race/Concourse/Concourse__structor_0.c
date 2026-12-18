#include "types.h"
#include "gt4/Concourse.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 race__clearWordPairAt0x4And0x0_003E73F0();                            /* extern */

extern char Concourse__vtable[];
void Concourse__structor_0(struct Concourse *arg0) {
    race__clearWordPairAt0x4And0x0_003E73F0();
    arg0->unkC = 0;
    arg0->unk8 = 0;
    arg0->unk10 = (s32)Concourse__vtable;
}
