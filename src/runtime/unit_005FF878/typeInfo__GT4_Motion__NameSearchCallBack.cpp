#include "types.h"

extern "C" void typeInfo__GT4_Motion__MotionCallBack();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6090;

extern int D_0088FB30;

extern "C" void *typeInfo__GT4_Motion__NameSearchCallBack(void) {
    if (D_0088FB30 == 0) {
        typeInfo__GT4_Motion__MotionCallBack();
        func_005BFB68(&D_0088FB30, ((char *)"Q210GT4_Motion18NameSearchCallBack"), &D_006D6090);
    }
    return &D_0088FB30;
}
