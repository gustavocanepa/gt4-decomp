#include "specdb_key.h"
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

const char *func_00447E18(const char *);                                /* extern */
void func_004481B8(SpecDbKey, s32);                    /* extern */

s32 func_00448280(s32 arg0, s32 arg1) {
    const char *temp_v0;

    temp_v0 = func_00447E18((const char *)arg0);
    if (temp_v0 != 0) {
        func_004481B8(func_00447BB8(temp_v0), arg1);
    }
}
