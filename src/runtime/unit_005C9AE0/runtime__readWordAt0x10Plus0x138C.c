#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CD058_arg0 {
    char pad0[0x10];
    s32 unk10;
};

s32 runtime__readWordAt0x10Plus0x138C(struct func_005CD058_arg0 *arg0) {
    return arg0->unk10 + 0x138C;
}
