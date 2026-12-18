#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F7338_arg0_unk4 {
    char pad0[0x80];
    s32 unk80;
};
struct func_005F7338_arg0 {
    char pad0[0x4];
    struct func_005F7338_arg0_unk4 *unk4;
};

s32 runtime__readWordAt0x80Via0x4_005F7338(struct func_005F7338_arg0 *arg0) {
    return arg0->unk4->unk80;
}
