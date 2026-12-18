#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FDAB0_arg0 {
    char pad0[0x2EF30];
    s32 unk2EF30;
};

void runtime__writeWordAt0x2EF30(struct func_005FDAB0_arg0 *arg0, s32 arg1) {
    arg0->unk2EF30 = arg1;
}
