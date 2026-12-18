#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F6BF0_arg0 {
    char pad0[0xE414];
    s32 unkE414;
};

s32 runtime__readWordAt0xE414(struct func_005F6BF0_arg0 *arg0) {
    return arg0->unkE414;
}
