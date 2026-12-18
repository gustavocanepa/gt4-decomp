#include "types.h"

extern char D_006184D0[];
extern char D_0068CB20[];

extern "C" void pglInit(s32 arg0);
extern "C" void func_001062E8(void *arg0, s32 arg1);
extern "C" void pglDitherMatrix(void *arg0);

extern "C" void func_00107730(void) {
    pglInit(2);
    func_001062E8(D_006184D0, 1);
    pglDitherMatrix(D_0068CB20);
}
