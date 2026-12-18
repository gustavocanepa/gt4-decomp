#include "types.h"

extern "C" void typeInfo__PlayStation2__PDIClientRpc();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62B8;

extern int D_008A1A40;

extern "C" void *typeInfo__PlayStation2__UsbStorage(void) {
    if (D_008A1A40 == 0) {
        typeInfo__PlayStation2__PDIClientRpc();
        func_005BFB68(&D_008A1A40, ((char *)"Q212PlayStation210UsbStorage"), &D_006D62B8);
    }
    return &D_008A1A40;
}
