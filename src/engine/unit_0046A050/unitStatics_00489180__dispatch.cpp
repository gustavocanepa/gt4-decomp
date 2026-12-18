#include "types.h"

extern "C" char D_00624960[];

extern "C" void unitStatics_00489180__dispatch(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize == 1) {
        union { s32 i; f32 f; } zu;
        f32 one = 1.0f;
        zu.i = 0;
        f32 z = zu.f;
        f32 *p = (f32 *)D_00624960;
        p[0] = z;
        p[1] = z;
        p[3] = one;
        p[2] = z;
    }
}
