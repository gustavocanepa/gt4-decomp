#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_006872E0[];
struct func_00600660_arg0 {
    s32 unk0;
    s32 unk4;
};

s32 runtime__initWordAt0x0AndPointerAt0x4_00600660(struct func_00600660_arg0 *arg0) {
    arg0->unk0 = 0;
    arg0->unk4 = (s32)D_006872E0;
}
