#include "types.h"

extern "C" s32 D_00844368;
extern "C" char StandardComputeDriverPostureCaller__vtable;

extern "C" void unitStatics_00391830__dispatch(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize == 1) {
        D_00844368 = (s32)&StandardComputeDriverPostureCaller__vtable;
    }
}
