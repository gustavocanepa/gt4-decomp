#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 engine__forwardToFree(s32);                         /* extern */

struct func_00490148_arg0 {
    char pad0[0xC];
    s32 unkC;
};

void func_00490148(struct func_00490148_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unkC;
    if (temp_v0 != 0) {
        engine__forwardToFree(temp_v0);
    }
    arg0->unkC = 0;
}
