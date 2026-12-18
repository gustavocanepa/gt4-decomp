#include "types.h"
#include "gt4/MintReader.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char MintReader__vtable[];
s32 MintReader__initWordAt0x4AndPointerAt0x0(struct MintReader *arg0, s32 arg1) {
    arg0->unk4 = arg1;
    arg0->unk0 = (s32)MintReader__vtable;
}
