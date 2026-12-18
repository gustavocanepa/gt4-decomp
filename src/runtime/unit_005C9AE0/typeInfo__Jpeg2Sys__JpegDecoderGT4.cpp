#include "types.h"

extern "C" void typeInfo__Jpeg2Sys__JpegDecoder();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6138;

extern int D_0088DE50;

extern "C" void *typeInfo__Jpeg2Sys__JpegDecoderGT4(void) {
    if (D_0088DE50 == 0) {
        typeInfo__Jpeg2Sys__JpegDecoder();
        func_005BFB68(&D_0088DE50, ((char *)"Q28Jpeg2Sys14JpegDecoderGT4"), &D_006D6138);
    }
    return &D_0088DE50;
}
