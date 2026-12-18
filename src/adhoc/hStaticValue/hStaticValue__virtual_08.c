#include "types.h"
#include "gt4/hStaticValue.h"
void *memcpy(void *, const void *, unsigned int);

s32 RefCounter__retain(s32);                         /* extern */
s32 RefCounter__release(s32);                         /* extern */

void hStaticValue__virtual_08(void *arg0, s32 *arg1) {
    s32 temp_s0;
    s32 temp_v0;

    if (arg1 != (arg0 + 0xC)) {
        temp_s0 = ((struct hStaticValue *)arg0)->unkC;
        if (temp_s0 != 0) {
            RefCounter__retain(temp_s0);
        }
        temp_v0 = *arg1;
        if (temp_v0 != 0) {
            RefCounter__release(temp_v0);
        }
        *arg1 = temp_s0;
    }
}
