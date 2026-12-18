#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FE9A8_arg0 {
    char pad0[0x125F8];
    s32 unk125F8;
};

s32 runtime__readWordAt0x125F8(struct func_005FE9A8_arg0 *arg0) {
    return arg0->unk125F8;
}
