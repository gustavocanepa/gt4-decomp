#include "types.h"

extern "C" void typeInfo__PlayStation2__PDIClientRpc();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62B8;

extern int D_008A15C0;

extern "C" void *typeInfo__PlayStation2__RPC(void) {
    if (D_008A15C0 == 0) {
        typeInfo__PlayStation2__PDIClientRpc();
        func_005BFB68(&D_008A15C0, ((char *)"Q212PlayStation23RPC"), &D_006D62B8);
    }
    return &D_008A15C0;
}
