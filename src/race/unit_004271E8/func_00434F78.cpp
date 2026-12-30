#include "specdb_key.h"
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern "C" void func_00434E38(s32, long, s32, s32);          /* extern */

void func_00434F78(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_00434E38(arg0, func_00447BB8((const char *)arg1), arg2, arg3);
}
