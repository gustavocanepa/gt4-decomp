#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F7390_arg0_unk4 {
    char pad0[0xBC];
    s32 unkBC;
};
struct func_005F7390_arg0 {
    char pad0[0x4];
    struct func_005F7390_arg0_unk4 *unk4;
};

s32 runtime__readWordAt0xBCVia0x4(struct func_005F7390_arg0 *arg0) {
    return arg0->unk4->unkBC;
}
