#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FE580_arg0 {
    char pad0[0xF0F8];
    s32 unkF0F8;
};

void runtime__clearWordAt0xF0F8(struct func_005FE580_arg0 *arg0) {
    arg0->unkF0F8 = 0;
}
