#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 adhoc__passAddress0x61A148AsArg0_00305F60();                            /* extern */
s32 RefCounter__release(s32);                         /* extern */
s32 func_005C1628(s32 *);                       /* extern */

void func_003279A0(s32 *arg0, s32 arg1) {
    if (*arg0 != 0) {
        adhoc__passAddress0x61A148AsArg0_00305F60();
        RefCounter__release(*arg0);
        *arg0 = 0;
    }
    if (arg1 & 1) {
        func_005C1628(arg0);
    }
}
