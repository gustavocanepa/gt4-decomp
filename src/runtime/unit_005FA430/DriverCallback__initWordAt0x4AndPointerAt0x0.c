#include "types.h"
#include "gt4/DriverCallback.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char DriverCallback__vtable[];
s32 DriverCallback__initWordAt0x4AndPointerAt0x0(struct DriverCallback *arg0) {
    arg0->unk4 = 0;
    arg0->unk0 = (s32)DriverCallback__vtable;
}
