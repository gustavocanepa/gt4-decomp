#include "types.h"

struct S {
    void *unk0;
    s32 unk4;
};

extern "C" void engine__resetVptrAndDeleteIfOwned_004574A0(S *arg0, s32 arg1);

extern S D_00845680;
extern char PitmanCallback__vtable;

extern "C" void unitStatics_003D33E8__dispatch(s32 initialize, s32 priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            D_00845680.unk4 = 0;
            D_00845680.unk0 = &PitmanCallback__vtable;
        }
        if (initialize == 0) {
            D_00845680.unk0 = &PitmanCallback__vtable;
            engine__resetVptrAndDeleteIfOwned_004574A0(&D_00845680, 0);
        }
    }
}
