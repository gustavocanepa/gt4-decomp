#include "types.h"

extern "C" void network__callWithNonzeroWordAt0x0(void *arg0);

extern "C" void func_00501180(void *arg0) {
    char *p = (char *)arg0 + 0x4C;
    for (s32 i = 15; i >= 0; i--) {
        network__callWithNonzeroWordAt0x0(p);
        p += 8;
    }
}
