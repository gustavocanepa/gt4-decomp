#include "types.h"
#include "gt4/RefCounter.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char RefCounter__vtable[];
s32 RefCounter__initWordAt0x0AndPointerAt0x4_00328438(struct RefCounter *arg0) {
    arg0->unk0 = 0;
    arg0->unk4 = (s32)RefCounter__vtable;
}
