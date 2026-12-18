#include "types.h"

extern "C" void typeInfo__PDISTD__ControlManagerBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6268;

extern int D_008A1AB0;

extern "C" void *typeInfo__PDISTD__ControlManagerLanBase(void) {
    if (D_008A1AB0 == 0) {
        typeInfo__PDISTD__ControlManagerBase();
        func_005BFB68(&D_008A1AB0, ((char *)"Q26PDISTD21ControlManagerLanBase"), &D_006D6268);
    }
    return &D_008A1AB0;
}
