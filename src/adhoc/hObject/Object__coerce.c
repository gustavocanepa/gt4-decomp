#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 RefCounter__retain(s32);                         /* extern */
s32 RefCounter__release(s32);                         /* extern */

void Object__coerce(s32 *arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 temp_s0;
    s32 temp_v0;

    if (arg0 != arg3) {
        temp_s0 = *arg3;
        if (temp_s0 != 0) {
            RefCounter__retain(temp_s0);
        }
        temp_v0 = *arg0;
        if (temp_v0 != 0) {
            RefCounter__release(temp_v0);
        }
        *arg0 = temp_s0;
    }
}
