#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 database__resolveTypedId(s32, s32, s32);           /* extern */

extern char D_006235A8[];
s32 func_00447DA0(s32 arg0) {
    return ~database__resolveTypedId((s32)D_006235A8, arg0, 0x26) != 0;
}
