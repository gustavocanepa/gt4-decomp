#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3EE8_arg0 {
    char pad0[0xE320];
    s32 unkE320;
};

void runtime__clearWordAt0xE320(struct func_005F3EE8_arg0 *arg0) {
    arg0->unkE320 = 0;
}
