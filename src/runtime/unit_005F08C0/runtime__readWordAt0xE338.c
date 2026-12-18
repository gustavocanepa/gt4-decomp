#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3E48_arg0 {
    char pad0[0xE338];
    s32 unkE338;
};

s32 runtime__readWordAt0xE338(struct func_005F3E48_arg0 *arg0) {
    return arg0->unkE338;
}
