#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_005C4738_temp_v0 {
    char pad0[0x4E8];
    s32 unk4E8;
};

void runtime__writeWordAt0x4E8ViaGlobal0x6187A8IfSet(s32 arg0, s32 arg1) {
    struct func_005C4738_temp_v0 *temp_v0;

    temp_v0 = *(void **)0x6187A8;
    if (temp_v0 != NULL) {
        temp_v0->unk4E8 = arg1;
    }
}
