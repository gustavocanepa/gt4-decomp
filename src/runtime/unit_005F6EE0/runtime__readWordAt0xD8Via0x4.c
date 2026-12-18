#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F73B8_arg0_unk4 {
    char pad0[0xD8];
    s32 unkD8;
};
struct func_005F73B8_arg0 {
    char pad0[0x4];
    struct func_005F73B8_arg0_unk4 *unk4;
};

s32 runtime__readWordAt0xD8Via0x4(struct func_005F73B8_arg0 *arg0) {
    return arg0->unk4->unkD8;
}
