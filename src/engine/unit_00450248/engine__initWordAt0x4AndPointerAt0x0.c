#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00688628[];
struct func_00453680_arg0 {
    s32 unk0;
    s32 unk4;
};

s32 engine__initWordAt0x4AndPointerAt0x0(struct func_00453680_arg0 *arg0, s32 arg1) {
    arg0->unk4 = arg1;
    arg0->unk0 = (s32)D_00688628;
}
