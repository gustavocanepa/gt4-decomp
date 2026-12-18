#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void RefCounter__retainWeak(s32);
void RefCounter__releaseWeak(s32);
void func_002F4848(s8 *arg0, s32 arg1) {
    s32 *h = (s32 *)(arg0 + 0x20);
    if (arg1 != 0) {
        RefCounter__retainWeak(arg1);
    }
    if (*h != 0) {
        RefCounter__releaseWeak(*h);
    }
    *h = arg1;
}
