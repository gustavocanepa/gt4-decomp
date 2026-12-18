#include "types.h"

struct S {
    void *unk0;
    s32 unk4;
};

extern "C" void engine__resetVptrAndDeleteIfOwned_004574A0(S *arg0, s32 arg1);

extern S D_00845370;
extern char DriverCallback__vtable;

extern "C" void unitStatics_003B1D08__dispatch(s32 initialize, s32 priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            D_00845370.unk4 = 0;
            D_00845370.unk0 = &DriverCallback__vtable;
        }
        if (initialize == 0) {
            D_00845370.unk0 = &DriverCallback__vtable;
            engine__resetVptrAndDeleteIfOwned_004574A0(&D_00845370, 0);
        }
    }
}
