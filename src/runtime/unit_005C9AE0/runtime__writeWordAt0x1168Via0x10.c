#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CCE10_arg0_unk10 {
    char pad0[0x1168];
    s32 unk1168;
};
struct func_005CCE10_arg0 {
    char pad0[0x10];
    struct func_005CCE10_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x1168Via0x10(struct func_005CCE10_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk1168 = arg1;
}
