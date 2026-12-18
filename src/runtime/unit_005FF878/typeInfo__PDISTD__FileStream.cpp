#include "types.h"

extern "C" void typeInfo__PDISTD__FileInternalStream();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D61B0;

extern int D_0088FF68;

extern "C" void *typeInfo__PDISTD__FileStream(void) {
    if (D_0088FF68 == 0) {
        typeInfo__PDISTD__FileInternalStream();
        func_005BFB68(&D_0088FF68, ((char *)"Q26PDISTD10FileStream"), &D_006D61B0);
    }
    return &D_0088FF68;
}
