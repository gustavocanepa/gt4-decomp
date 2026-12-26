#include "spr.h"
extern "C" void func_0049BE10(void *, int, unsigned, unsigned, unsigned, unsigned, const unsigned char *) throw();
extern unsigned char D_00624C70;
extern "C" void func_0049C0D8(int n, const float *vertices, unsigned a1, unsigned a2, unsigned a3, const unsigned char *bytes) {
    void *p = (void *)spr_base();
    if (D_00624C70) return func_0049BE10(p,n,(unsigned)vertices,a1,a2,a3,bytes);
}
