#include "types.h"

extern "C" void typeInfo__PDISTD__PrintFormatTargetBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern char D_006CC940[];
extern int D_006D62E0;

extern int D_008A1BB0;

extern "C" void *typeInfo__PrintTarget_00613F88(void) {
    if (D_008A1BB0 == 0) {
        typeInfo__PDISTD__PrintFormatTargetBase();
        func_005BFB68(&D_008A1BB0, D_006CC940, &D_006D62E0);
    }
    return &D_008A1BB0;
}
