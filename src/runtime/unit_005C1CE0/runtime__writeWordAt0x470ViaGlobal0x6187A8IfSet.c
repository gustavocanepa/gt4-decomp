#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_005C43A0_temp_v0 {
    char pad0[0x470];
    s32 unk470;
};

void runtime__writeWordAt0x470ViaGlobal0x6187A8IfSet(s32 arg0, s32 arg1) {
    struct func_005C43A0_temp_v0 *temp_v0;

    temp_v0 = *(void **)0x6187A8;
    if (temp_v0 != NULL) {
        temp_v0->unk470 = arg1;
    }
}
