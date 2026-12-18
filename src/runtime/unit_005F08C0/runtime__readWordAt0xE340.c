#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3EA8_arg0 {
    char pad0[0xE340];
    s32 unkE340;
};

s32 runtime__readWordAt0xE340(struct func_005F3EA8_arg0 *arg0) {
    return arg0->unkE340;
}
