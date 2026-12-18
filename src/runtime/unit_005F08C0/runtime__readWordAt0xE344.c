#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3EC8_arg0 {
    char pad0[0xE344];
    s32 unkE344;
};

s32 runtime__readWordAt0xE344(struct func_005F3EC8_arg0 *arg0) {
    return arg0->unkE344;
}
