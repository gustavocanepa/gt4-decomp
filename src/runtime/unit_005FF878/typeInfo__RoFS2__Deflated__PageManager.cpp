#include "types.h"

extern "C" void typeInfo__RoFS2__PageManagerBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D61B8;

extern int D_008A0060;

extern "C" void *typeInfo__RoFS2__Deflated__PageManager(void) {
    if (D_008A0060 == 0) {
        typeInfo__RoFS2__PageManagerBase();
        func_005BFB68(&D_008A0060, ((char *)"Q35RoFS28Deflated11PageManager"), &D_006D61B8);
    }
    return &D_008A0060;
}
