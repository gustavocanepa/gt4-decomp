#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void *func_00575E60(int align, unsigned size);                /* extern */

s32 func_00330860(s32 *arg0) {
    *arg0 = (s32)func_00575E60(0x40, 0x80);
}
