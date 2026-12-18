#include "types.h"

extern "C" void typeInfo__PDISTD__FileExpand();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FF38;

extern int D_0089FFD0;

extern "C" void *typeInfo__PDISTD__FileExpandPS2(void) {
    if (D_0089FFD0 == 0) {
        typeInfo__PDISTD__FileExpand();
        func_005BFB68(&D_0089FFD0, ((char *)"Q26PDISTD13FileExpandPS2"), &D_0088FF38);
    }
    return &D_0089FFD0;
}
