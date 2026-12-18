#include "types.h"

extern "C" void typeInfo__PDISTD__Fat();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D61C8;

extern int D_008A0090;

extern "C" void *typeInfo__PDISTD__Fat16(void) {
    if (D_008A0090 == 0) {
        typeInfo__PDISTD__Fat();
        func_005BFB68(&D_008A0090, ((char *)"Q26PDISTD5Fat16"), &D_006D61C8);
    }
    return &D_008A0090;
}
