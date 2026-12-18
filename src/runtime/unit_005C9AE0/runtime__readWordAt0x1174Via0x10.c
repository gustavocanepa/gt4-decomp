#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CCC78_arg0_unk10 {
    char pad0[0x1174];
    s32 unk1174;
};
struct func_005CCC78_arg0 {
    char pad0[0x10];
    struct func_005CCC78_arg0_unk10 *unk10;
};

s32 runtime__readWordAt0x1174Via0x10(struct func_005CCC78_arg0 *arg0) {
    return arg0->unk10->unk1174;
}
