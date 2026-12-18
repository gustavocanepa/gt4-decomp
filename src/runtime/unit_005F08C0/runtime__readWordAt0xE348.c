#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3E68_arg0 {
    char pad0[0xE348];
    s32 unkE348;
};

s32 runtime__readWordAt0xE348(struct func_005F3E68_arg0 *arg0) {
    return arg0->unkE348;
}
