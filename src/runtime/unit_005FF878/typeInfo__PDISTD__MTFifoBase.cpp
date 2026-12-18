#include "types.h"

extern "C" void typeInfo__PDISTD__FifoBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62D0;

extern int D_008A1B90;

extern "C" void *typeInfo__PDISTD__MTFifoBase(void) {
    if (D_008A1B90 == 0) {
        typeInfo__PDISTD__FifoBase();
        func_005BFB68(&D_008A1B90, ((char *)"Q26PDISTD10MTFifoBase"), &D_006D62D0);
    }
    return &D_008A1B90;
}
