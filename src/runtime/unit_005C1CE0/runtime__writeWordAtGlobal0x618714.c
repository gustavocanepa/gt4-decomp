#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00618714[];
void runtime__writeWordAtGlobal0x618714(s32 arg0, s32 arg1) {
    *(s32 *)D_00618714 = arg1;
}
