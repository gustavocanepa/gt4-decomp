#include "types.h"
void libstream__resetVptrAndDeleteIfOwned_0057CA38(void *, s32);
void func_004AF0A0(void *, s32);
void func_005C1628(void *);
extern char D_00688E78[];
extern char D_00688C40[];
struct func_004AECA0_temp_a0 {
    char pad0[0x8];
    void *unk8;
};

struct func_004AECA0_arg0 {
    char pad0[0xA8];
    void *unkA8;
};

void func_004AECA0(void *arg0, s32 arg1) {
    struct func_004AECA0_temp_a0 *temp_a0;
    temp_a0 = (char *)arg0 + 0xAC;
    ((struct func_004AECA0_arg0 *)arg0)->unkA8 = D_00688E78;
    temp_a0->unk8 = D_00688C40;
    libstream__resetVptrAndDeleteIfOwned_0057CA38(temp_a0, 0);
    func_004AF0A0(arg0, 0);
    if (arg1 & 1) {
        func_005C1628(arg0);
    }
}
