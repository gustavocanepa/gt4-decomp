#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00621B44[];
void runtime__writeWordAtGlobal0x621B44(s32 arg0, s32 arg1) {
    *(s32 *)D_00621B44 = arg1;
}
