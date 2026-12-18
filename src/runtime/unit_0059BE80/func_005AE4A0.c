/* compiler: ee-gcc2.9-991111 */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 *runtime__readWordFromimpure_ptr();                               /* extern */

s32 func_005AE4A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    *runtime__readWordFromimpure_ptr() = 5;
    return -1;
}
