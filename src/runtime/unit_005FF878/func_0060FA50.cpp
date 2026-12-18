#include "types.h"

extern "C" void typeInfo__PDISTD__ListManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62D8;

extern int D_008A0110;

extern "C" void *func_0060FA50(void) {
    if (D_008A0110 == 0) {
        typeInfo__PDISTD__ListManager();
        func_005BFB68(&D_008A0110, ((char *)"Q26PDISTDt12ListManagerT1ZQ27PDICOMM10rtCommSock"), &D_006D62D8);
    }
    return &D_008A0110;
}
