#include "types.h"

extern "C" void typeInfo__RoFS2__PageManagerBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D61B8;

extern int D_008A0040;

extern "C" void *typeInfo__RoFS2__NullPageManager(void) {
    if (D_008A0040 == 0) {
        typeInfo__RoFS2__PageManagerBase();
        func_005BFB68(&D_008A0040, ((char *)"Q25RoFS215NullPageManager"), &D_006D61B8);
    }
    return &D_008A0040;
}
