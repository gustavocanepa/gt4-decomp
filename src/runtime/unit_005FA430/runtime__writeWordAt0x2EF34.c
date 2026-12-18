#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FDAC0_arg0 {
    char pad0[0x2EF34];
    s32 unk2EF34;
};

void runtime__writeWordAt0x2EF34(struct func_005FDAC0_arg0 *arg0, s32 arg1) {
    arg0->unk2EF34 = arg1;
}
