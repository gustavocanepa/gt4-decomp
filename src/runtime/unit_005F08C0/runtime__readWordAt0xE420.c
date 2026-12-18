#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F6B20_arg0 {
    char pad0[0xE420];
    s32 unkE420;
};

s32 runtime__readWordAt0xE420(struct func_005F6B20_arg0 *arg0) {
    return arg0->unkE420;
}
