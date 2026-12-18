#include "types.h"
#include "gt4/NormalCarGeometry.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char NormalCarGeometry__vtable[];
s32 NormalCarGeometry__initWordAt0x8AndPointerAt0x0(struct NormalCarGeometry *arg0) {
    arg0->unk8 = 0;
    arg0->unk0 = (s32)NormalCarGeometry__vtable;
}
