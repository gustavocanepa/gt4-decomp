#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3E88_arg0 {
    char pad0[0xE33C];
    s32 unkE33C;
};

s32 runtime__readWordAt0xE33C(struct func_005F3E88_arg0 *arg0) {
    return arg0->unkE33C;
}
