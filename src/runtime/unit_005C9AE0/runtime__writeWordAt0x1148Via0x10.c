#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CCC48_arg0_unk10 {
    char pad0[0x1148];
    s32 unk1148;
};
struct func_005CCC48_arg0 {
    char pad0[0x10];
    struct func_005CCC48_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x1148Via0x10(struct func_005CCC48_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk1148 = arg1;
}
