#include "types.h"

extern "C" void typeInfo__GT4_Motion__RenderCallBackBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FB40;

extern int D_0088FB60;

extern "C" void *typeInfo__GT4_Motion__RenderCallBack(void) {
    if (D_0088FB60 == 0) {
        typeInfo__GT4_Motion__RenderCallBackBase();
        func_005BFB68(&D_0088FB60, ((char *)"Q210GT4_Motion14RenderCallBack"), &D_0088FB40);
    }
    return &D_0088FB60;
}
