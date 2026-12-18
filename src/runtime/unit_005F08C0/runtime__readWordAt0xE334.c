#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3E28_arg0 {
    char pad0[0xE334];
    s32 unkE334;
};

s32 runtime__readWordAt0xE334(struct func_005F3E28_arg0 *arg0) {
    return arg0->unkE334;
}
