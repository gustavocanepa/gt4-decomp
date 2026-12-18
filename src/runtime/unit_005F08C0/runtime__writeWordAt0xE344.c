#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3EB8_arg0 {
    char pad0[0xE344];
    s32 unkE344;
};

void runtime__writeWordAt0xE344(struct func_005F3EB8_arg0 *arg0, s32 arg1) {
    arg0->unkE344 = arg1;
}
