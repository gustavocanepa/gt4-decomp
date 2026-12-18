#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3DE8_arg0 {
    char pad0[0xE34C];
    s32 unkE34C;
};

void runtime__writeWordAt0xE34C(struct func_005F3DE8_arg0 *arg0, s32 arg1) {
    arg0->unkE34C = arg1;
}
