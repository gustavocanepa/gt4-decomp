#include "types.h"

struct Struct_001BF4D0 {
    char pad[0x14];
    s32 *unk14;
};

extern "C" void updatePairAndMarkDirty(s32 arg0, s32 arg1, s32 arg2);

extern "C" void mEyetoyPS2__virtual_79(Struct_001BF4D0 *arg0, s32 arg1) {
    s32 *temp_v0;

    temp_v0 = arg0->unk14;
    if (temp_v0 != 0) {
        updatePairAndMarkDirty((s32)((char *)temp_v0 + 0x23C), arg1, 0);
    }
}
