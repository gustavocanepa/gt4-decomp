#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_005C4558_temp_v0 {
    char pad0[0x480];
    s32 unk480;
};

void runtime__writeWordAt0x480ViaGlobal0x6187A8IfSet(s32 arg0, s32 arg1) {
    struct func_005C4558_temp_v0 *temp_v0;

    temp_v0 = *(void **)0x6187A8;
    if (temp_v0 != NULL) {
        temp_v0->unk480 = arg1;
    }
}
