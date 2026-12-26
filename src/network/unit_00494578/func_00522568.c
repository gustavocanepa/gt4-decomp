#include "types.h"
void *memcpy(void *, const void *, unsigned int);

u32 func_005389D8(const char *);                             /* extern */

s32 func_00522568(u32 *arg0, const char *arg1) {
    *arg0 = func_005389D8(arg1);
    return 0;
}
