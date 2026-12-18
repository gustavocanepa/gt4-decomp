#include "types.h"

extern "C" void typeInfo__GT4_Motion__MotionCallBack();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6090;

extern int D_0088FC00;

extern "C" void *typeInfo__GT4_Motion__PerspectiveCheckCallBack(void) {
    if (D_0088FC00 == 0) {
        typeInfo__GT4_Motion__MotionCallBack();
        func_005BFB68(&D_0088FC00, ((char *)"Q210GT4_Motion24PerspectiveCheckCallBack"), &D_006D6090);
    }
    return &D_0088FC00;
}
