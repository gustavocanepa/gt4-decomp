#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 (*network__readWordFromGlobal0x64A34C())(s32);                    /* extern */

void func_0050AFA0(s32 arg0) {
    if (network__readWordFromGlobal0x64A34C() != NULL) {
        network__readWordFromGlobal0x64A34C()(arg0);
    }
}
