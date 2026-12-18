#include "types.h"

extern "C" void typeInfo__Jpeg2Sys__JpegEncoder();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6130;

extern int D_0088DE40;

extern "C" void *typeInfo__Jpeg2Sys__JpegEncoderGT4(void) {
    if (D_0088DE40 == 0) {
        typeInfo__Jpeg2Sys__JpegEncoder();
        func_005BFB68(&D_0088DE40, ((char *)"Q28Jpeg2Sys14JpegEncoderGT4"), &D_006D6130);
    }
    return &D_0088DE40;
}
