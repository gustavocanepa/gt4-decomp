#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3E78_arg0 {
    char pad0[0xE33C];
    s32 unkE33C;
};

void runtime__writeWordAt0xE33C(struct func_005F3E78_arg0 *arg0, s32 arg1) {
    arg0->unkE33C = arg1;
}
