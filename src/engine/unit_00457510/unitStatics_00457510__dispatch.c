/* compiler: ee-gcc2.9-991111 */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_004543E0();                                /* extern */

extern char D_008465E0[];
void unitStatics_00457510__dispatch(s32 initialize, s32 priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            *(s32 *)D_008465E0 = func_004543E0();
        }
    }
}
