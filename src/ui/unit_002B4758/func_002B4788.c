#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 RefCounter__retain(s32);                         /* extern */
s32 RefCounter__release(s32);                         /* extern */

struct func_002B4788_arg0 {
    char pad0[0x110];
    s32 unk110;
};

void func_002B4788(void *arg0, s32 *arg1) {
    s32 temp_s0;
    s32 temp_v0;

    if ((arg0 + 0x110) != arg1) {
        temp_s0 = *arg1;
        if (temp_s0 != 0) {
            RefCounter__retain(temp_s0);
        }
        temp_v0 = ((struct func_002B4788_arg0 *)arg0)->unk110;
        if (temp_v0 != 0) {
            RefCounter__release(temp_v0);
        }
        ((struct func_002B4788_arg0 *)arg0)->unk110 = temp_s0;
    }
}
