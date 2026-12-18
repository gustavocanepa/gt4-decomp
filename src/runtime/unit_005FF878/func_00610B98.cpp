#include "types.h"

extern "C" void typeInfo__PDISTD__ListManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62D8;

extern int D_008A15F0;

extern "C" void *func_00610B98(void) {
    if (D_008A15F0 == 0) {
        typeInfo__PDISTD__ListManager();
        func_005BFB68(&D_008A15F0, ((char *)"Q26PDISTDt12ListManagerT1ZQ212PlayStation28GamePort"), &D_006D62D8);
    }
    return &D_008A15F0;
}
