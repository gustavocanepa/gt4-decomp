#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F4F78_arg0 {
    char pad0[0xCBD8];
    s32 unkCBD8;
};

s32 runtime__readWordAt0xCBD8(struct func_005F4F78_arg0 *arg0) {
    return arg0->unkCBD8;
}
