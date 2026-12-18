#include "types.h"

extern "C" void typeInfo__PDISTD__ListManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern char D_006B0080[];
extern int D_006D62D8;

extern int D_0088FF08;

extern "C" void *func_0060A518(void) {
    if (D_0088FF08 == 0) {
        typeInfo__PDISTD__ListManager();
        func_005BFB68(&D_0088FF08, D_006B0080, &D_006D62D8);
    }
    return &D_0088FF08;
}
