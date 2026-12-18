#include "types.h"

extern "C" void typeInfo__PDISTD__FileInternalStreamDefault();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FF78;

extern int D_0088FE00;

extern "C" void *FileInstrumentStream__tf(void) {
    if (D_0088FE00 == 0) {
        typeInfo__PDISTD__FileInternalStreamDefault();
        func_005BFB68(&D_0088FE00, ((char *)"20FileInstrumentStream"), &D_0088FF78);
    }
    return &D_0088FE00;
}
