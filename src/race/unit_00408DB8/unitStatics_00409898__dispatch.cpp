#include "types.h"

struct S {
    void *unk0;
    s32 unk4;
};

extern "C" void engine__resetVptrAndDeleteIfOwned_004574A0(S *arg0, s32 arg1);

extern S D_00845C20;
extern char ConcourseCallback__vtable;

extern "C" void unitStatics_00409898__dispatch(s32 initialize, s32 priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            D_00845C20.unk4 = 0;
            D_00845C20.unk0 = &ConcourseCallback__vtable;
        }
        if (initialize == 0) {
            D_00845C20.unk0 = &ConcourseCallback__vtable;
            engine__resetVptrAndDeleteIfOwned_004574A0(&D_00845C20, 0);
        }
    }
}
