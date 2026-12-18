#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_005C4580_temp_v0 {
    char pad0[0x488];
    s32 unk488;
};

void runtime__writeWordAt0x488ViaGlobal0x6187A8IfSet(s32 arg0, s32 arg1) {
    struct func_005C4580_temp_v0 *temp_v0;

    temp_v0 = *(void **)0x6187A8;
    if (temp_v0 != NULL) {
        temp_v0->unk488 = arg1;
    }
}
