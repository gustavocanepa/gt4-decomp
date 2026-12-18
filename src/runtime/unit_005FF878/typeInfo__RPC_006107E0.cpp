#include "types.h"

extern "C" void typeInfo__PlayStation2__PDIClientRpc();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62B8;

extern int D_008A15E0;

extern "C" void *typeInfo__RPC_006107E0(void) {
    if (D_008A15E0 == 0) {
        typeInfo__PlayStation2__PDIClientRpc();
        func_005BFB68(&D_008A15E0, ((char *)"Q238_GLOBAL_$N$ps2_misc_pdivoice.cxxs2uXJb3RPC"), &D_006D62B8);
    }
    return &D_008A15E0;
}
