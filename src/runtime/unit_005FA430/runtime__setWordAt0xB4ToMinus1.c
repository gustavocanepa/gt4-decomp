#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FBA28_arg0 {
    char pad0[0xB4];
    s32 unkB4;
};

void runtime__setWordAt0xB4ToMinus1(struct func_005FBA28_arg0 *arg0) {
    arg0->unkB4 = -1;
}
