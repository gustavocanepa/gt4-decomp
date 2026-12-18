#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_005C4788_temp_v0 {
    char pad0[0x4B0];
    s32 unk4B0;
};

void runtime__writeWordAt0x4B0ViaGlobal0x6187A8IfSet(s32 arg0, s32 arg1) {
    struct func_005C4788_temp_v0 *temp_v0;

    temp_v0 = *(void **)0x6187A8;
    if (temp_v0 != NULL) {
        temp_v0->unk4B0 = arg1;
    }
}
