#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F7408_arg0_unk4 {
    char pad0[0xC0];
    s32 unkC0;
};
struct func_005F7408_arg0 {
    char pad0[0x4];
    struct func_005F7408_arg0_unk4 *unk4;
};

s32 runtime__readWordAt0xC0Via0x4(struct func_005F7408_arg0 *arg0) {
    return arg0->unk4->unkC0;
}
