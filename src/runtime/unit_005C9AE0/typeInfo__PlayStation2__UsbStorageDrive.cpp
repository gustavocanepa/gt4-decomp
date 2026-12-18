#include "types.h"

extern "C" void typeInfo__PDISTD__FatDrive();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D5E90;

extern int D_0088DE70;

extern "C" void *typeInfo__PlayStation2__UsbStorageDrive(void) {
    if (D_0088DE70 == 0) {
        typeInfo__PDISTD__FatDrive();
        func_005BFB68(&D_0088DE70, ((char *)"Q212PlayStation215UsbStorageDrive"), &D_006D5E90);
    }
    return &D_0088DE70;
}
